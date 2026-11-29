int min_int(int a, int b) {
    return a < b ? a : b;
}

int racecar(int target) {
    // หากรถเริ่มต้นที่ pos = 0 และ speed = 1 แล้วกดคำสั่ง A ต่อเนื่อง k ครั้ง รถจะเคลื่อนที่ไปได้ระยะทาง: 2^0 + 2^1 + .. + 2^{k-1} = 2^k - 1
    // dp[t] แทนจำนวนคำสั่งน้อยที่สุดในการไปถึงระยะทาง t โดยเริ่มต้นจากความเร็ว 1 หาค่า k ที่น้อยที่สุดที่ทำให้ 2^k - 1 >= t ซึ่งแบ่งการไปถึง t ออกเป็น 3 กรณี
    int* dp = (int*)malloc((size_t)(target + 1) * sizeof(int));
    for (int i = 0; i <= target; i++) {
        dp[i] = INT_MAX;
    }
    dp[0] = 0;

    for (int t = 1; t <= target; t++) {
        // หา k ที่น้อยที่สุดที่ (1 << k) - 1 >= t
        int k = 1;
        while ((1 << k) - 1 < t) {
            k++;
        }

        // กรณีที่ 1: เร่ง k ครั้ง ถึงที่หมายพอดี
        int full_dist = (1 << k) - 1;
        if (full_dist == t) {
            dp[t] = k;
            continue;
        }

        // กรณีที่ 2: วิ่งเลยไปที่ full_dist แล้วกด R ย้อนกลับ
        // rem_{k+1} = (2^{k+1} - 1) - t = rem_k + 2^k then dp[rem_k + 2^k] >= dp[rem_k] + k
        dp[t] = k + 1 + dp[full_dist - t];

        // กรณีที่ 3: วิ่งไป k-1 ก้าว, กด R, ถอยหลัง m ก้าว, กด R แล้ววิ่งต่อ
        // rem = t - (2^{k-1} - 1) + (2^m - 1)
        int prev_dist = (1 << (k - 1)) - 1;
        for (int m = 0; m < k - 1; m++) {
            int back_dist = (1 << m) - 1;
            int rem_dist = t - prev_dist + back_dist;  
            dp[t] = min_int(dp[t], (k - 1) + 1 + m + 1 + dp[rem_dist]);
        }
    }

    int ans = dp[target];
    free(dp);
    return ans;
}