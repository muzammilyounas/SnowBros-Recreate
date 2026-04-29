#include "LevelLoader.h"

#include "../util/FileIO.h"
#include "../util/StringHelp.h"

namespace {

ColorVariant parseVariant(const std::string& s) {
    std::string t = strhelp::toLower(s);
    if (t == "green")  return ColorVariant::Green;
    if (t == "blue")   return ColorVariant::Blue;
    if (t == "purple") return ColorVariant::Purple;
    return ColorVariant::Red;
}

} // namespace

bool LevelLoader::loadFromFile(const std::string& path, LevelConfig& out) {
    DynArray<std::string> lines = fileio::readAllLines(path);
    if (lines.size() == 0) return false;

    std::size_t i = 0;
    int platformsLeft = 0;
    int enemiesLeft   = 0;
    enum class Section { Header, Platforms, Enemies } section = Section::Header;

    while (i < lines.size()) {
        std::string line = lines[i++];
        strhelp::trim(line);
        if (line.empty() || line[0] == '#') continue;

        if (section == Section::Platforms && platformsLeft > 0) {
            DynArray<std::string> tok = strhelp::split(line, ' ');
            if (tok.size() >= 4) {
                LevelConfig::PlatformDef p;
                float x=0,y=0,w=0,h=0;
                strhelp::tryParseFloat(tok[0], x);
                strhelp::tryParseFloat(tok[1], y);
                strhelp::tryParseFloat(tok[2], w);
                strhelp::tryParseFloat(tok[3], h);
                p.x = x; p.y = y; p.w = w; p.h = h;
                out.platforms.push(p);
            }
            --platformsLeft;
            if (platformsLeft == 0) section = Section::Header;
            continue;
        }
        if (section == Section::Enemies && enemiesLeft > 0) {
            DynArray<std::string> tok = strhelp::split(line, ' ');
            if (tok.size() >= 4) {
                LevelConfig::EnemyDef e;
                e.type    = tok[0];
                e.variant = parseVariant(tok[1]);
                float x=0,y=0;
                strhelp::tryParseFloat(tok[2], x);
                strhelp::tryParseFloat(tok[3], y);
                e.pos = { x, y };
                out.enemies.push(e);
            }
            --enemiesLeft;
            if (enemiesLeft == 0) section = Section::Header;
            continue;
        }

        // Header: key=value
        std::size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);
        strhelp::trim(key); strhelp::trim(val);
        if (key == "theme")      out.theme = val;
        else if (key == "background") out.background = val;
        else if (key == "music")      out.music = val;
        else if (key == "boss")       out.boss  = val;
        else if (key == "gravity")    strhelp::tryParseFloat(val, out.gravity);
        else if (key == "platforms") { strhelp::tryParseInt(val, platformsLeft); section = (platformsLeft > 0 ? Section::Platforms : Section::Header); }
        else if (key == "enemies")   { strhelp::tryParseInt(val, enemiesLeft);   section = (enemiesLeft > 0 ? Section::Enemies   : Section::Header); }
    }
    return true;
}
