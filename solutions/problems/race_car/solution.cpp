class Solution {
public:
    int racecar(int target) {
        using State = tuple<int, int, int>;  // (pos, speed, steps)
        using PosSpeed = pair<int, int>;  // (pos, speed)

        queue<State> q;
        set<PosSpeed> visited;

        q.push({0, 1, 0});
        visited.insert({0, 1});

        int limit = target * 2;
        
        // BFS DP
        while (!q.empty()) {
            auto [pos, speed, steps] = q.front();
            q.pop();

            if (pos == target) {
                return steps;
            }

            // คำสั่ง A
            int next_pos = pos + speed;
            int next_speed_a = speed * 2;
            if (next_pos >= 0 && next_pos <= limit) {
                PosSpeed next_state = {next_pos, next_speed_a};
                if (visited.insert(next_state).second) {
                    q.push({next_pos, next_speed_a, steps + 1});
                }
            }

            // คำสั่ง R
            int next_speed_r = (speed > 0) ? -1 : 1;
            PosSpeed rev_state = {pos, next_speed_r};
            if (visited.insert(rev_state).second) {
                q.push({pos, next_speed_r, steps + 1});
            }
        }

        return -1;
    }
};