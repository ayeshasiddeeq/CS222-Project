// Hash map with separate chaining (array of linked-list buckets).
// Used by TaskStore for O(1) average lookup of a task by id.
#pragma once

template <typename K, typename V>
class HashMap {
public:
    explicit HashMap(int bucketCount = 101) {
        this->bucketCount = bucketCount;
        buckets = new Entry*[bucketCount];

        for (int i = 0; i < bucketCount; i++) {
            buckets[i] = nullptr;
        }

        count = 0;
    }

    ~HashMap() {
        clear();
        delete[] buckets;
    }

    // We never copy the map, so copying is turned off.
    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    // Deletes every entry but keeps the bucket array.
    void clear() {
        for (int i = 0; i < bucketCount; i++) {
            Entry* current = buckets[i];

            while (current != nullptr) {
                Entry* nextEntry = current->next;
                delete current;
                current = nextEntry;
            }

            buckets[i] = nullptr;
        }

        count = 0;
    }

    // Insert or overwrite. Average O(1).
    void put(const K& key, const V& value) {
        int index = indexFor(key);

        Entry* current = buckets[index];

        while (current != nullptr) {
            if (current->key == key) {
                current->value = value;
                return;
            }

            current = current->next;
        }

        Entry* newEntry = new Entry;
        newEntry->key = key;
        newEntry->value = value;
        newEntry->next = buckets[index];
        buckets[index] = newEntry;
        count++;
    }

    // Returns pointer to stored value, or nullptr if missing.
    V* get(const K& key) {
        Entry* current = buckets[indexFor(key)];

        while (current != nullptr) {
            if (current->key == key) {
                return &current->value;
            }

            current = current->next;
        }

        return nullptr;
    }

    const V* get(const K& key) const {
        Entry* current = buckets[indexFor(key)];

        while (current != nullptr) {
            if (current->key == key) {
                return &current->value;
            }

            current = current->next;
        }

        return nullptr;
    }

    // Removes the key. Returns false if it was not in the map.
    bool remove(const K& key) {
        int index = indexFor(key);
        Entry* current = buckets[index];
        Entry* previous = nullptr;

        while (current != nullptr) {
            if (current->key == key) {
                if (previous == nullptr) {
                    buckets[index] = current->next;
                } else {
                    previous->next = current->next;
                }

                delete current;
                count--;
                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    bool contains(const K& key) const {
        return get(key) != nullptr;
    }

    int size() const {
        return count;
    }

private:
    struct Entry {
        K key;
        V value;
        Entry* next;
    };

    Entry** buckets = nullptr;
    int bucketCount = 0;
    int count = 0;

    // Keys are task IDs (integers).
    int indexFor(const K& key) const {
        int index = key % bucketCount;

        if (index < 0) {
            index = -index;
        }

        return index;
    }
};
