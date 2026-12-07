class TopVotedCandidate {
private:
    vector<int> times;  // เก็บเวลาที่มีคนลงคะแนน(อาจทำให้ลำดับผู้นำเปลี่ยน)
    vector<int> leaders;  // เก็บว่าที่ times[i] ใครลำดับสูงสุด
public:
    TopVotedCandidate(vector<int>& persons, vector<int>& times) {
        this->times = times;
        int n = persons.size();
        leaders.resize(n);

        unordered_map<int, int> votes;  // person->vote
        int leader = -1;
        int max_votes = 0;

        // ไล่ตามลำดับเวลา
        for (int i = 0; i < n; ++i) {
            int p = persons[i];
            int count = ++votes[p];
            if (count >= max_votes) {
                max_votes = count;
                leader = p;
            }
            leaders[i] = leader;  
        }
    }
    
    int q(int t) {
        // หา time[i] แรกที่ > t แล้วถอยมา 1 เพื่อหาลำดับสูงสุดที่เวลา t
        // times is sorted in a strictly increasing order
        auto it = std::upper_bound(times.begin(), times.end(), t);
        int idx = (int)(it - times.begin()) - 1;
        return leaders[idx];
    }
};

/**
 * Your TopVotedCandidate object will be instantiated and called as such:
 * TopVotedCandidate* obj = new TopVotedCandidate(persons, times);
 * int param_1 = obj->q(t);
 */