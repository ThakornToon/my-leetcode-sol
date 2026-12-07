class RLEIterator {
private:
    vector<int> enc;
    size_t idx;

public:
    RLEIterator(vector<int>& encoding) : enc(encoding), idx(0) {
        
    }
    
    int next(int n) {
        long long rem = n;
        while (idx < enc.size()) {
            if (rem <= enc[idx]) {
                enc[idx] -= rem;
                return enc[idx + 1];
            }
            rem -= enc[idx];
            idx += 2;
        }
        return -1;
    }
};

/**
 * Your RLEIterator object will be instantiated and called as such:
 * RLEIterator* obj = new RLEIterator(encoding);
 * int param_1 = obj->next(n);
 */