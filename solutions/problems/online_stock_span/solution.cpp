class StockSpanner {
private:
    // Monotonic Decreasing Stack
    stack<pair<int, int>> stk;  // (price, consecutive)
public:
    StockSpanner() {
        
    }
    
    int next(int price) {
        int consecutive = 1;  // ตัวเองนับ 1

        // รวมช่วงจนพบเลขที่มากกว่า
        while (!stk.empty() && stk.top().first <= price) {
            consecutive += stk.top().second;
            stk.pop();
        }
        stk.push({price, consecutive});
        return consecutive;
    }
};

/**
 * Your StockSpanner object will be instantiated and called as such:
 * StockSpanner* obj = new StockSpanner();
 * int param_1 = obj->next(price);
 */