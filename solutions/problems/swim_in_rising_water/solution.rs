use std::collections::VecDeque;

impl Solution {
    pub fn swim_in_water(grid: Vec<Vec<i32>>) -> i32 {
        let n = grid.len();
        let mut low = grid[0][0].max(grid[n - 1][n - 1]);
        let mut high = (n * n - 1) as i32;

        // Binary Search for lowest max val path
        while low < high {
            let mid = low + (high - low) / 2;
            if Self::can_reach(&grid, mid) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }
        low
    }

    fn can_reach(grid: &[Vec<i32>], max_val: i32) -> bool {
        let n = grid.len();
        if grid[0][0] > max_val || grid[n - 1][n - 1] > max_val {
            return false;
        }

        let mut visited = vec![vec![false; n]; n];
        let mut q = VecDeque::new();
        visited[0][0] = true;
        q.push_back((0i32, 0i32));

        let dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)];

        // BFS
        while let Some((r, c)) = q.pop_front() {
            if r == n as i32 - 1 && c == n as i32 - 1 {
                return true;
            }
            for (dr, dc) in dirs {
                let nr = r + dr;
                let nc = c + dc;
                if nr >= 0 && nr < n as i32 && nc >= 0 && nc < n as i32 {
                    let (ur, uc) = (nr, nc);
                    if !visited[ur as usize][uc as usize] && grid[ur as usize][uc as usize] <= max_val {
                        visited[ur as usize][uc as usize] = true;
                        q.push_back((ur, uc));
                    }
                }
            }
        }
        false
    }
}