#pragma once

#include <cstddef>
#include <new>
#include <utility>

// Dynamic array template — our hand-rolled std::vector replacement. The course
// project bans the STL containers, so DynArray<T> is the primary collection
// used everywhere a runtime-sized list is needed (enemies, projectiles, level
// records, leaderboard, etc.).
//
// Design notes:
//   - Doubling growth policy.
//   - Rule-of-five implemented; copies are deep, moves leave the source empty.
//   - swapRemove(i) is the cheap O(1) erase used for unordered owning lists.
//   - shiftRemove(i) is the order-preserving O(n) erase used by the leaderboard.
//   - Storage is raw bytes + placement-new so non-trivial T types behave
//     correctly without requiring T to be default-constructible.
template <typename T>
class DynArray {
public:
    DynArray() noexcept = default;

    explicit DynArray(std::size_t initialCapacity) {
        if (initialCapacity > 0) reserve(initialCapacity);
    }

    ~DynArray() {
        clear();
        deallocate(data_);
    }

    DynArray(const DynArray& other) {
        reserve(other.size_);
        for (std::size_t i = 0; i < other.size_; ++i) {
            new (data_ + i) T(other.data_[i]);
        }
        size_ = other.size_;
    }

    DynArray& operator=(const DynArray& other) {
        if (this != &other) {
            DynArray tmp(other);
            swap(tmp);
        }
        return *this;
    }

    DynArray(DynArray&& other) noexcept
        : data_(other.data_), size_(other.size_), cap_(other.cap_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.cap_  = 0;
    }

    DynArray& operator=(DynArray&& other) noexcept {
        if (this != &other) {
            clear();
            deallocate(data_);
            data_ = other.data_;
            size_ = other.size_;
            cap_  = other.cap_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.cap_  = 0;
        }
        return *this;
    }

    void push(const T& value)         { ensureRoom(); new (data_ + size_) T(value);            ++size_; }
    void push(T&& value)              { ensureRoom(); new (data_ + size_) T(std::move(value)); ++size_; }
    template <typename... Args>
    T&   emplace(Args&&... args)      { ensureRoom(); T* p = new (data_ + size_) T(std::forward<Args>(args)...); ++size_; return *p; }

    void pop() {
        if (size_ == 0) return;
        data_[size_ - 1].~T();
        --size_;
    }

    // O(1) erase: swap the last element into position i, then pop. Order is
    // not preserved. This is the right choice for entity managers where a
    // dead enemy's slot just needs to be reclaimed.
    void swapRemove(std::size_t i) {
        if (i >= size_) return;
        if (i != size_ - 1) {
            data_[i].~T();
            new (data_ + i) T(std::move(data_[size_ - 1]));
        }
        data_[size_ - 1].~T();
        --size_;
    }

    // O(n) erase: shift everything after i left by one. Used when relative
    // order matters (sorted leaderboard).
    void shiftRemove(std::size_t i) {
        if (i >= size_) return;
        for (std::size_t k = i; k + 1 < size_; ++k) {
            data_[k].~T();
            new (data_ + k) T(std::move(data_[k + 1]));
        }
        data_[size_ - 1].~T();
        --size_;
    }

    void insertAt(std::size_t i, const T& value) {
        if (i > size_) i = size_;
        ensureRoom();
        for (std::size_t k = size_; k > i; --k) {
            new (data_ + k) T(std::move(data_[k - 1]));
            data_[k - 1].~T();
        }
        new (data_ + i) T(value);
        ++size_;
    }

    void clear() {
        for (std::size_t i = 0; i < size_; ++i) data_[i].~T();
        size_ = 0;
    }

    void reserve(std::size_t newCap) {
        if (newCap <= cap_) return;
        T* newData = allocate(newCap);
        for (std::size_t i = 0; i < size_; ++i) {
            new (newData + i) T(std::move(data_[i]));
            data_[i].~T();
        }
        deallocate(data_);
        data_ = newData;
        cap_  = newCap;
    }

    T&       operator[](std::size_t i)       { return data_[i]; }
    const T& operator[](std::size_t i) const { return data_[i]; }
    T&       back()                          { return data_[size_ - 1]; }
    const T& back()                    const { return data_[size_ - 1]; }
    T*       begin()                         { return data_; }
    T*       end()                           { return data_ + size_; }
    const T* begin()                   const { return data_; }
    const T* end()                     const { return data_ + size_; }

    std::size_t size()     const noexcept { return size_; }
    std::size_t capacity() const noexcept { return cap_; }
    bool        empty()    const noexcept { return size_ == 0; }

private:
    T*          data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t cap_  = 0;

    static T* allocate(std::size_t n) {
        return n == 0 ? nullptr
                      : static_cast<T*>(::operator new(n * sizeof(T)));
    }
    static void deallocate(T* p) noexcept { ::operator delete(p); }

    void ensureRoom() {
        if (size_ == cap_) {
            std::size_t next = cap_ == 0 ? 8 : cap_ * 2;
            reserve(next);
        }
    }

    void swap(DynArray& other) noexcept {
        T* d = data_; data_ = other.data_; other.data_ = d;
        std::size_t s = size_; size_ = other.size_; other.size_ = s;
        std::size_t c = cap_;  cap_  = other.cap_;  other.cap_  = c;
    }
};
