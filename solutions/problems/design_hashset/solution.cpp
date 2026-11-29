// Hashing with Separate Chaining

class MyHashSet {
private:
    static const int BUCKET_SIZE = 1009;
    vector<list<int>> buckets;

    // หา Bucket
    int hash(int key) const {
        return ((key % BUCKET_SIZE) + BUCKET_SIZE) % BUCKET_SIZE;
    }

public:
    MyHashSet() {
        buckets.resize(BUCKET_SIZE);
    }
    
    void add(int key) {
        int idx = hash(key);
        list<int>& bucket = buckets[idx];
        if (std::find(bucket.begin(), bucket.end(), key) == bucket.end()) {
            bucket.push_back(key);
        }
    }
    
    void remove(int key) {
        int idx = hash(key);
        list<int>& bucket = buckets[idx];
        bucket.remove(key);
    }
    
    bool contains(int key) {
        int idx = hash(key);
        list<int>& bucket = buckets[idx];
        return std::find(bucket.begin(), bucket.end(), key) != bucket.end();
    }
};

/**
 * Your MyHashSet object will be instantiated and called as such:
 * MyHashSet* obj = new MyHashSet();
 * obj->add(key);
 * obj->remove(key);
 * bool param_3 = obj->contains(key);
 */