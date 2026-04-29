#pragma once

#include "DynArray.h"

// OwningArray<T> is a DynArray<T*> that takes ownership: clear() and the
// destructor delete each element. World holds OwningArray<Entity*> for
// enemies, projectiles, pickups, etc., so when the level ends we drop one
// container and every entity is freed.
//
// Copy is deleted because deep-cloning a polymorphic Entity* via base pointer
// is not generally safe; if you ever need to duplicate, write a virtual
// clone() on Entity. Move is allowed.
template <typename T>
class OwningArray {
public:
    OwningArray() = default;
    ~OwningArray() { clear(); }

    OwningArray(const OwningArray&)            = delete;
    OwningArray& operator=(const OwningArray&) = delete;
    OwningArray(OwningArray&&) noexcept        = default;
    OwningArray& operator=(OwningArray&&) noexcept = default;

    // Take ownership of an externally-allocated pointer. Always the way new
    // entities enter the array — never construct T* in place.
    void add(T* p)                          { items_.push(p); }

    // Release ownership of slot i without deleting. Returns the raw pointer.
    T* release(std::size_t i) {
        T* p = items_[i];
        items_.swapRemove(i);
        return p;
    }

    // Delete + remove element at i. Order not preserved.
    void destroy(std::size_t i) {
        delete items_[i];
        items_.swapRemove(i);
    }

    // Sweep pass: delete and remove every element where predicate(*ptr) is
    // true. Walks in reverse so swap-remove indices stay valid.
    template <typename Predicate>
    void destroyIf(Predicate pred) {
        for (std::size_t i = items_.size(); i > 0; --i) {
            std::size_t k = i - 1;
            if (pred(*items_[k])) {
                delete items_[k];
                items_.swapRemove(k);
            }
        }
    }

    void clear() {
        for (std::size_t i = 0; i < items_.size(); ++i) delete items_[i];
        items_.clear();
    }

    T*       operator[](std::size_t i)       { return items_[i]; }
    const T* operator[](std::size_t i) const { return items_[i]; }
    std::size_t size()  const noexcept       { return items_.size(); }
    bool        empty() const noexcept       { return items_.empty(); }

private:
    DynArray<T*> items_;
};
