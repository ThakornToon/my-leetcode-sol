class Solution {
public:
    int minSwap(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int keep = 0;  // ไม่สลับที่ index 0ื (จำนวนครั้ง=0)
        int swap = 1;  // สลับที่ index 0 (จำนวนครั้ง=1)

        // พิจารณาทีละตัวโดยจาก i-1 ไป i
        for (int i = 1; i < n; ++i) {
            int next_keep = n + 1;
            int next_swap = n + 1;

            // swap + swap / keep + keep 
            if (nums1[i] > nums1[i - 1] && nums2[i] > nums2[i - 1]) {
                next_keep = min(next_keep, keep);  // ไม่สลับตัวปัจจุบัน ไม่สลับตัวก่อนหน้า
                next_swap = min(next_swap, swap + 1);  // สลับตัวปัจจุบัน สลับตัวก่อนหน้า
            }

            // swap + keep / keep + swap
            if (nums1[i] > nums2[i - 1] && nums2[i] > nums1[i - 1]) {
                next_keep = min(next_keep, swap);  // ไม่สลับตัวปัจจุบัน สลับตัวก่อนหน้า
                next_swap = min(next_swap, keep + 1);  // // สลับตัวปัจจุบัน ไม่สลับตัวก่อนหน้า
            }

            keep = next_keep;
            swap = next_swap;
        }

        return std::min(keep, swap);
    }
};