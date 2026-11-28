class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int rem_budget = budget;  // เงินที่เหลือ
        int min_price = INT_MAX;  // ใช้ตอนท้ายสุดเพื่อซื้อแบบไม่มีของแถม
        int max_factor = 0;  // กำหนดขนาดให้ตารางเก็บความถี่ factor

        for (const auto& it : items) {
            min_price = min(min_price, it[1]);
            max_factor = max(max_factor, it[0]);
        }

        vector<int> freq(max_factor + 1, 0);  // เก็บความที่ factor ต่างๆ
        for (const auto& it : items) {
            freq[it[0]]++;
        }

        // คำนวณว่า factor_i จะจับคู่ได้กี่แบบ
        vector<int> mult_cnt(max_factor + 1, 0);
        for (int factor_i = 1; factor_i <= max_factor; ++factor_i) {
            if (freq[factor_i] == 0) continue;
            for (int m = factor_i; m <= max_factor; m += factor_i) {
                mult_cnt[factor_i] += freq[m];
            }
        }

        // Min-Heap เก็บคู่ {price, gain} เรียงจาก price น้อยไปมากซื้อหนึ่งครั้งได้สองชิ้น
        using Node = pair<int, int>;
        priority_queue<Node, vector<Node>, greater<Node>> pq;

        for (const auto& it : items) {
            int factor_i = it[0];
            int price_i = it[1];
            int gain = mult_cnt[factor_i] - 1;  // ไม่นับตัวเอง
            if (gain > 0) {
                pq.push({price_i, gain});
            }
        }

        int total_items = 0;
        int limit_price = 2LL * min_price;  // ราคากรณีที่ซื้อแบบไม่มีของแถมที่ดีี่สุด (ซื้อสองครั้ง)

        while (!pq.empty()) {
            auto [price_i, gain] = pq.top();
            pq.pop();

            // ถ้าการซื้อแบบมีของแถมแย่กว่าแบบไม่มีของแถมหรือ budget ไม่พอ
            if (price_i > limit_price || rem_budget < price_i) {
                break;
            }

            int take = min(gain, rem_budget / price_i);  // ดูว่าซื้อชิ้นทีี่ i แบบมีของแถมได้มากสุดกี่ครั้ง
            total_items += take * 2;
            rem_budget -= take * price_i;
        }

        total_items += rem_budget / min_price;  // ซื้อชิ้น๔ุกสุดแบบไม่มีของแถม
        return total_items;
    }
};