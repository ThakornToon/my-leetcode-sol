class TimeMap {
private:
    // key -> (timestamp, value) ทั้งหมด
    unordered_map<string, vector<pair<int, string>>> store;
public:
    TimeMap() {
        
    }
    
    void set(string key, string value, int timestamp) {
        store[key].emplace_back(timestamp, std::move(value));
    }
    
    string get(string key, int timestamp) {
        auto it = store.find(key);
        if (it == store.end()) {
            return "";
        }

        const auto& entries = it->second;  // ประวัติ set ทั้งหมดของ key นั้น
        int left = 0;
        int right = entries.size() - 1;
        int ans_idx = -1;

        // Binary Search หา timestamp_prev สุดท้ายที่ <= timestamp
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (entries[mid].first <= timestamp) {
                ans_idx = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return (ans_idx == -1) ? "" : entries[ans_idx].second;
    }
};

/**
 * Your TimeMap object will be instantiated and called as such:
 * TimeMap* obj = new TimeMap();
 * obj->set(key,value,timestamp);
 * string param_2 = obj->get(key,timestamp);
 */