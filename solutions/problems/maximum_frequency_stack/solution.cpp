class FreqStack {
private:
    unordered_map<int, int> freq;
    unordered_map<int, vector<int>> group;
    int max_freq;
public:
    FreqStack() : max_freq(0) {
        
    }
    
    void push(int val) {
        int f = ++freq[val];
        max_freq = max(max_freq, f);
        group[f].push_back(val);
    }
    
    int pop() {
        auto& stk = group[max_freq];
        int val = stk.back();
        stk.pop_back();
        freq[val]--;
        if (stk.empty()) {
            max_freq--;
        }
        return val;
    }
};

/**
 * Your FreqStack object will be instantiated and called as such:
 * FreqStack* obj = new FreqStack();
 * obj->push(val);
 * int param_2 = obj->pop();
 */