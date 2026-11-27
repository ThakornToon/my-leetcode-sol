class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        // ซื้อ i อย่างน้อย 1 ชิ้นจะได้ j แถมโดย factor i หาร factor j ลงตัว
        int n = items.size();
        // dp[b] = จำนวนของทั้งหมดที่ได้มากที่สุดจากการใช้เงิน b
        vector<int> dp(budget + 1, 0);
        int min_price = INT_MAX;  // ราคา item ที่น้อยสุด (greedy ตอนท้ายสุด)

        // พิจารณาการซื้อ item ชิ้นที่ i
        for (int i = 0; i < n; ++i) {
            int factor_i = items[i][0];
            int price_i = items[i][1];
            min_price = min(min_price, price_i);

            // พิจารณาจำนวนของแถม
            int cnt = 0;
            for (int j = 0; j < n; ++j) {
                if (items[j][0] % factor_i == 0) {
                    cnt++;
                }
            }

            // ลองดูว่าถ้าซื้อสินค้าชิ้นที่ i ทั้งหมด 1 ชิ้นดีกว่าเดิมไหม
            for (int b = budget; b >= price_i; --b) {
                dp[b] = max(dp[b], dp[b - price_i] + cnt);
            }
        }

        // พิจารณาว่าถ้าซื้อแต่ละประเภทอย่างมาก 1 ชิ้น + เอาเงินที่เหลือไปซื้อชิ้นที่ถูกสุดให้หมด
        // ในกลุ่ม dp[used] เรายังไม่เคยซื้อไอเทม i เลยสักชิ้น
        // สมมติว่าเงินที่เหลือ (budget - used) มีพอซื้อ i อย่างน้อย 1 ชิ้น (และ i ให้ของแถมรวมตัวมันเอง = cnt_i ชิ้น)
        // กรณีที่ซื้อ i เพิ่มเป็นชิ้นแรกถูกคำนวณไปแล้วในสถานะ dp[used + price_i] ซึ่งในสถานะนั้น dp[used + price_i] จะบวก cnt_i (รวมของแถมทั้งหมดของ i) เข้าไปให้แล้ว
        // ดังนั้น การที่เราจะมาพิจารณา dp[used] แล้วซื้อ i เพิ่มโดยไม่เอาของแถม ก็จะให้ผลลัพธ์น้อยกว่าหรือเท่ากับ dp[used + price_i] อยู่ดี (ไม่ทำให้คำตอบสูงสุดผิดเพี้ยน)
        int ans = 0;
        for (int used = 0; used <= budget; ++used) {
            int extra = (budget - used) / min_price;
            ans = max(ans, dp[used] + extra);
        }

        return ans;
    }
};