class Solution {
private:
    long long minSum(vector<int>& nums) {
        int n = nums.size();
        stack<int> st;  // เก็บ idx โดยเรียงจากน้อยไปมาก
        long long total = 0;

        // พิจารณาทีละตัว
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.top()] >= nums[i])) {
                // หากค่าก่อนหน้า >= ค่าปัจจุบัน เราจะ pop แล้วนับ subarray ที่ตัวก่อนหน้าเป็น min 
                // ค่าที่อยู่ระหว่างช่วงเปิด (left, right) ที่พิจารณาจะไม่น้อยกว่าค่าที่ mid แน่นอน
                int mid = st.top();
                st.pop();
                int left = st.empty() ? (mid + 1) : (mid - st.top());  // ขยายทางซ้ายได้ไกลเท่าไร(ก่อนถึงตำแหน่งก่อนหน้า)
                int right = i - mid;  // ขยายทางขวาได้ไกลเท่าไร(น้อยกว่า i)

                total += (long long)(nums[mid]) * left * right;
            }
            st.push(i);
        }

        return total;
    }

    long long maxSum(vector<int>& nums) {
        int n = nums.size();
        stack<int> st;  // เก็บ idx โดยเรียงจากมากไปน้อย
        long long total = 0;

        // พิจารณาทีละตัว
        for (int i = 0; i <= n; ++i) {
            
            while (!st.empty() && (i == n || nums[st.top()] <= nums[i])) {
                // หากค่าก่อนหน้า <= ค่าปัจจุบัน เราจะ pop แล้วนับ subarray ที่ตัวก่อนหน้าเป็น max 
                // ค่าที่อยู่ระหว่างช่วงเปิด (left, right) ที่พิจารณาจะไม่มากกว่าค่าที่ mid แน่นอน
                int mid = st.top();
                st.pop();
                int left = st.empty() ? (mid + 1) : (mid - st.top());
                int right = i - mid;
                total += (long long)(nums[mid]) * left * right;
            }
            st.push(i);
        }

        return total;
    }

public:
    long long subArrayRanges(vector<int>& nums) {
        return maxSum(nums) - minSum(nums);
    }
};