class Solution {
public:
    long long appealSum(string s) {
        long long n = s.size();
        // เก็บตำแหน่งล่าสุดที่พบ ของตัวอักษรแต่ละตัว
        vector<long long> last_pos(26, -1);

        long long total = 0;
        for (long long i = 0; i < n; ++i) {
            // เราจะพิจารณาแค่ char ตัวปัจจุบันว่าถูกนับใน substring กี่ครั้ง(กรณีมีซ้ำเราไม่นับตัวปัจจุบัน)
            // ..c..c....c.. เราจะตรวจแค่ทางซ้ายส่วนทางขวาจะไม่มีคิดซ้ำแน่นอน
            // ปักตัวปัจจุบันแล้้วขยายซ้ายขวา
            int idx = s[i] - 'a';
            long long prev = last_pos[idx];
            total += (i - prev) * (n - i);  // left * right
            last_pos[idx] = i;
        }

        return total;
    }
};