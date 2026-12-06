class ExamRoom {
private:
    int n;
    set<int> occupied;  // เก็บตำแหน่งคนที่นั่งอยู่

public:
    ExamRoom(int n) : n(n) {
        
    }
    
    int seat() {
        if (occupied.empty()) {
            occupied.insert(0);
            return 0;
        }

        int best_seat = 0;
        int max_dist = *occupied.begin();  // ระยะจากที่นั่ง 0 ถึงคนแรก

        auto it = occupied.begin();
        int prev = *it;
        ++it;

        // ตรวจระยะห่างระหว่างสองคนที่อยู่ติดกัน หาตำแหน่งดีสุดในการแทรกกลาง
        for (; it != occupied.end(); ++it) {
            int curr = *it;
            int dist = (curr - prev) / 2;
            if (dist > max_dist) {
                max_dist = dist;
                best_seat = prev + dist;
            }
            prev = curr;
        }

        // ตรวจขอบขวา(ช่องว่างขวาสุด)
        int end_dist = (n - 1) - *occupied.rbegin();
        if (end_dist > max_dist) {
            max_dist = end_dist;
            best_seat = n - 1;
        }

        occupied.insert(best_seat);
        return best_seat;
    }
    
    void leave(int p) {
        occupied.erase(p);
    }
};

/**
 * Your ExamRoom object will be instantiated and called as such:
 * ExamRoom* obj = new ExamRoom(n);
 * int param_1 = obj->seat();
 * obj->leave(p);
 */