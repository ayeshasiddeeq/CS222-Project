// OWNER: Member A
// Hash map with separate chaining (array of linked-list buckets).
// Used by TaskStore for O(1) average lookup of a task by id.
#pragma once

template <typename K, typename V>
class HashMap {
public:
    explicit HashMap(int bucketCount = 101) {
        // TODO(A): allocate bucket array of size bucketCount, all nullptr
        (void)bucketCount;
    }
    ~HashMap() { /* TODO(A): free every node in every bucket, then the array */ }

    // Insert or overwrite. Average O(1).
    void put(const K& key, const V& value) { (void)key; (void)value; /* TODO(A) */ }

    // Returns pointer to stored value, or nullptr if missing. Average O(1).
    V* get(const K& key) { (void)key; return nullptr; /* TODO(A) */ }
    const V* get(const K& key) const { (void)key; return nullptr; /* TODO(A) */ }

    bool remove(const K& key) { (void)key; return false; /* TODO(A) */ }
    bool contains(const K& key) const { return get(key) != nullptr; }
    int size() const { return count; }

    // Optional (A): rehash() when count / buckets > 0.75 -> good point for complexity analysis.

private:
    struct Entry {
        K key;
        V value;
        Entry* next;
    };
    Entry** buckets = nullptr;
    int bucketCount = 0;
    int count = 0;

    int indexFor(const K& key) const { (void)key; return 0; /* TODO(A): hash(key) % bucketCount */ }
};
