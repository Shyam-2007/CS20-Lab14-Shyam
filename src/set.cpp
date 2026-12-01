#include "project/set.h"

#include <algorithm>
#include <iterator>
#include <stdexcept>

Set::Set() = default;

bool Set::empty() const noexcept {
    return elements_.empty();
}

std::size_t Set::size() const noexcept {
    return elements_.size();
}

bool Set::contains(int value) const {
    return std::binary_search(elements_.begin(), elements_.end(), value);
}

bool Set::insert(int value) {
   
    auto pos = std::lower_bound(elements_.begin(), elements_.end(), value);
    if (pos != elements_.end() && *pos == value) {
        return false;  // duplicate
    }
    elements_.insert(pos, value);
    return true;
}

bool Set::erase(int value) {
    auto pos = std::lower_bound(elements_.begin(), elements_.end(), value);
    if (pos == elements_.end() || *pos != value) {
        return false;
    }
    elements_.erase(pos);  // removing one element keep the rest sorted
    return true;
}

// O(n) 
void Set::clear() {
    elements_.clear();
}

std::vector<int> Set::toVector() const {
    return elements_;
}

bool Set::isSubsetOf(const Set& other) const {
    if (size() > other.size()) {
        return false;  
    }
    return std::includes(other.elements_.begin(), other.elements_.end(),
                         elements_.begin(), elements_.end());
}

bool Set::equals(const Set& other) const {
    return elements_ == other.elements_;
}

Set Set::unionWith(const Set& other) const {
    Set result;
    result.elements_.reserve(size() + other.size());  
    std::set_union(elements_.begin(), elements_.end(),
                   other.elements_.begin(), other.elements_.end(),
                   std::back_inserter(result.elements_));
    return result;
}


Set Set::intersectionWith(const Set& other) const {
    Set result;
    result.elements_.reserve(std::min(size(), other.size()));
    std::set_intersection(elements_.begin(), elements_.end(),
                          other.elements_.begin(), other.elements_.end(),
                          std::back_inserter(result.elements_));
    return result;
}

Set Set::difference(const Set& other) const {
    Set result;
    result.elements_.reserve(size());
    std::set_difference(elements_.begin(), elements_.end(),
                        other.elements_.begin(), other.elements_.end(),
                        std::back_inserter(result.elements_));
    return result;
}
bool Set::containsInternal(int value) const {
    return std::find(elements_.begin(), elements_.end(), value) != elements_.end();
}
