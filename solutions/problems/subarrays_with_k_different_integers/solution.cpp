class Solution {
private:
    // นับจำนวน subarry ที่มีอย่างมาก K diff
    int atMostK(const vector<int>& nums, int k) {
        if (k < 0) return 0;

        // two pointer sliding window with K diif
        unordered_map<int, int> freq;
        int left = 0;
        int distinct = 0;  // จำนวนตัวเลขที่ต่างกัน
        int count = 0;

        for (int right = 0; right < nums.size(); ++right) {
            if (freq[nums[right]]++ == 0) {
                ++distinct;
            }

            while (distinct > k) {
                if (--freq[nums[left]] == 0) {
                    --distinct;
                }
                ++left;
            }
            // ..left...right...
            // จำนวน subarray ในช่วง [left, right] ที่ลงทางด้วย right ซึ่ง diff <= k
            count += right - left + 1;
        }

        return count;
    }

public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        return atMostK(nums, k) - atMostK(nums, k - 1);
    }
};