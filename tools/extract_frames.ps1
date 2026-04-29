# Snow Bros — sprite bounding-box extractor.
#
# Scans every PNG under assets/images/ (except Nick.png), detects
# transparent gaps between sprites, and writes one .frames file per sheet
# into data/sprites/. Each line is "x y w h" — the rectangle of one frame.
# Also emits a .boxed.png visualization with each accepted box outlined and
# numbered for verification.

param(
    [string]$AssetsDir = "assets\images",
    [string]$OutDir    = "data\sprites",
    [int]$AlphaThreshold = 16,
    [int]$RowGap       = 3,
    [int]$ColGap       = 3,
    [int]$MinSize      = 16,
    [double]$LabelAspect = 4.5
)

$ErrorActionPreference = "Stop"
Add-Type -AssemblyName System.Drawing

$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$Root      = Split-Path -Parent $ScriptDir
Set-Location $Root

if (-not (Test-Path $AssetsDir)) { Write-Error "Missing assets dir: $AssetsDir" }
[void](New-Item -ItemType Directory -Force -Path $OutDir)

$Skip = @("Nick.png")

function Get-AlphaMatrix {
    param([System.Drawing.Bitmap]$bmp)

    $w = $bmp.Width
    $h = $bmp.Height
    $rect = New-Object System.Drawing.Rectangle 0,0,$w,$h
    $data = $bmp.LockBits($rect, [System.Drawing.Imaging.ImageLockMode]::ReadOnly,
                          [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
    try {
        $stride = $data.Stride
        $bytes  = New-Object byte[] ($stride * $h)
        [System.Runtime.InteropServices.Marshal]::Copy($data.Scan0, $bytes, 0, $bytes.Length)
    } finally {
        $bmp.UnlockBits($data)
    }
    return @{ Bytes = $bytes; Stride = $stride; W = $w; H = $h }
}

# Returns an ArrayList of @{ Start = ..; End = .. } hashtables.
function Find-Bands {
    param([bool[]]$flags, [int]$gapTol)
    $bands = New-Object System.Collections.ArrayList
    $start = -1
    $emptyRun = 0
    for ($i = 0; $i -lt $flags.Length; $i++) {
        if ($flags[$i]) {
            if ($start -lt 0) { $start = $i }
            $emptyRun = 0
        } else {
            if ($start -ge 0) {
                $emptyRun++
                if ($emptyRun -ge $gapTol) {
                    $end = $i - $emptyRun
                    [void]$bands.Add(@{ Start = $start; End = $end })
                    $start = -1
                    $emptyRun = 0
                }
            }
        }
    }
    if ($start -ge 0) {
        [void]$bands.Add(@{ Start = $start; End = $flags.Length - 1 })
    }
    return $bands
}

$summary = New-Object System.Collections.ArrayList

$pngs = Get-ChildItem -Path $AssetsDir -Filter *.png
foreach ($file in $pngs) {
    $sheetName = $file.Name
    if ($Skip -contains $sheetName) { Write-Output "Skipping $sheetName (master atlas)"; continue }

    $path = $file.FullName
    Write-Output ""
    Write-Output ("Processing {0}" -f $sheetName)

    $bmp = [System.Drawing.Bitmap]::FromFile($path)
    try {
        $info  = Get-AlphaMatrix -bmp $bmp
        $bytes = $info.Bytes
        $stride = $info.Stride
        $w = $info.W
        $h = $info.H

        # Row mask
        $rowFlags = New-Object bool[] $h
        for ($y = 0; $y -lt $h; $y++) {
            $rowOff = $y * $stride
            $any = $false
            for ($x = 0; $x -lt $w; $x++) {
                $a = $bytes[$rowOff + $x * 4 + 3]
                if ($a -gt $AlphaThreshold) { $any = $true; break }
            }
            $rowFlags[$y] = $any
        }
        $rowBands = Find-Bands -flags $rowFlags -gapTol $RowGap

        $accepted = New-Object System.Collections.ArrayList
        foreach ($band in $rowBands) {
            $y0 = [int]$band.Start
            $y1 = [int]$band.End
            $bandH = $y1 - $y0 + 1

            # Column mask within this band
            $colFlags = New-Object bool[] $w
            for ($x = 0; $x -lt $w; $x++) {
                $any = $false
                for ($y = $y0; $y -le $y1; $y++) {
                    $a = $bytes[$y * $stride + $x * 4 + 3]
                    if ($a -gt $AlphaThreshold) { $any = $true; break }
                }
                $colFlags[$x] = $any
            }
            $colBands = Find-Bands -flags $colFlags -gapTol $ColGap

            foreach ($cb in $colBands) {
                $x0 = [int]$cb.Start
                $x1 = [int]$cb.End
                $bw = $x1 - $x0 + 1

                # Tighten y-range to actual content within this column window.
                $tightTop = -1; $tightBot = -1
                for ($y = $y0; $y -le $y1; $y++) {
                    $rowOff = $y * $stride
                    $any = $false
                    for ($x = $x0; $x -le $x1; $x++) {
                        $a = $bytes[$rowOff + $x * 4 + 3]
                        if ($a -gt $AlphaThreshold) { $any = $true; break }
                    }
                    if ($any) {
                        if ($tightTop -lt 0) { $tightTop = $y }
                        $tightBot = $y
                    }
                }
                if ($tightTop -lt 0) { continue }
                $tw = $bw
                $th = $tightBot - $tightTop + 1

                if ($tw -lt $MinSize -or $th -lt $MinSize) { continue }

                # Drop ultra-wide-and-flat boxes (credit text rows).
                if (($tw / [double]$th) -gt $LabelAspect -and $th -lt 30) { continue }

                [void]$accepted.Add(@{ X = $x0; Y = $tightTop; W = $tw; H = $th })
            }
        }

        # Sort top→bottom, then left→right.
        $sorted = $accepted | Sort-Object @{e={$_.Y}}, @{e={$_.X}}

        # Write .frames file
        $base = [System.IO.Path]::GetFileNameWithoutExtension($sheetName)
        $framesPath = Join-Path $OutDir ($base + ".frames")
        $sb = [System.Text.StringBuilder]::new()
        foreach ($r in $sorted) {
            [void]$sb.AppendLine(("{0} {1} {2} {3}" -f $r.X, $r.Y, $r.W, $r.H))
        }
        Set-Content -Path $framesPath -Value $sb.ToString().TrimEnd() -Encoding ASCII

        # Visualization
        $vis = $bmp.Clone()
        $g   = [System.Drawing.Graphics]::FromImage($vis)
        $pen = New-Object System.Drawing.Pen ([System.Drawing.Color]::Red), 2
        $font= New-Object System.Drawing.Font "Consolas", 11, ([System.Drawing.FontStyle]::Bold)
        $brush = [System.Drawing.Brushes]::Yellow
        $shadow= [System.Drawing.Brushes]::Black
        $i = 0
        foreach ($r in $sorted) {
            $g.DrawRectangle($pen, [int]$r.X, [int]$r.Y, [int]$r.W, [int]$r.H)
            $label = $i.ToString()
            $g.DrawString($label, $font, $shadow, [single]($r.X + 3), [single]($r.Y + 1))
            $g.DrawString($label, $font, $brush,  [single]($r.X + 2), [single]($r.Y))
            $i++
        }
        $g.Dispose()
        $pen.Dispose()
        $boxedPath = Join-Path $OutDir ($base + ".boxed.png")
        $vis.Save($boxedPath, [System.Drawing.Imaging.ImageFormat]::Png)
        $vis.Dispose()

        $count = ($sorted | Measure-Object).Count
        Write-Output ("  -> {0,3} frames -> {1}" -f $count, $framesPath)
        [void]$summary.Add([PSCustomObject]@{ Sheet = $sheetName; Frames = $count })
    } finally {
        $bmp.Dispose()
    }
}

Write-Output ""
Write-Output "Summary:"
$summary | Format-Table -AutoSize
