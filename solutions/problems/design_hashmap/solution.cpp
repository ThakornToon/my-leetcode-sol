// Hashing with Separate Chaining
class MyHashMap {
private:
    static const int BUCKET_SIZE = 1009;
    vector<list<pair<int, int>>> buckets;

    int hash(int key) const {
        return ((key % BUCKET_SIZE) + BUCKET_SIZE) % BUCKET_SIZE;
    }
public:
    MyHashMap() {
        buckets.resize(BUCKET_SIZE);
    }
    
    void put(int key, int value) {
        int idx = hash(key);
        for (auto& kv : buckets[idx]) {
            // ดูว่าเคยใส่ key นี้รึยัง
            if (kv.first == key) {
                kv.second = value;
                return;
            }
        }
        buckets[idx].emplace_back(key, value);
    }
    
    int get(int key) {
        int idx = hash(key);
        for (auto& kv : buckets[idx]) {
            if (kv.first == key) {
                return kv.second;
            }
        }
        return -1;
    }
    
    void remove(int key) {
        int idx = hash(key);
        list<pair<int, int>>& bucket = buckets[idx];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                bucket.erase(it);
                return;
            }
        }
    }
};

/**
 * Your MyHashMap object will be instantiated and called as such:
 * MyHashMap* obj = new MyHashMap();
 * obj->put(key,value);
 * int param_2 = obj->get(key);
 * obj->remove(key);
 */