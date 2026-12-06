use std::collections::{BTreeSet, BinaryHeap};

struct ExamRoom {
    n: i32,
    occupied: BTreeSet<i32>,  // ที่นั่งที่มีคนนั่ง
    // (dist, -seat, left, right)
    pq: BinaryHeap<(i32, i32, i32, i32)>,  // ช่องว่าง [left, right] ด้วยเลขที่นั่งจริงที่เราจะเลือกให้นักเรียนนั่ง seat (ได้ max dist) จากช่องว่างนี้
}


/** 
 * `&self` means the method takes an immutable reference.
 * If you need a mutable reference, change it to `&mut self` instead.
 */
impl ExamRoom {
    fn make_interval(n: i32, left: i32, right: i32) -> (i32, i32, i32, i32) {
        let (dist, seat) = if left == 0 && right == n - 1 {  // ยังไม่มีคนมานั่ง
            (n - 1, 0)  
        } else if left == 0 {  // ช่องว่างซ้ายสุด นั่งให้ไกลสุดที่ 0
            (right, 0)
        } else if right == n - 1 {  // ช่องว่างทางขวา นั่งให้ไกล
            ((n - 1) - left, n - 1)
        } else {  // นั่งตรงกลาง
            let d = (right - left) / 2;
            (d, left + d)
        };
        (dist, -seat, left, right)
    }

    // ตรวจว่าช่วง [left, right] ถูกต้องหรือไม่
    fn is_valid(&self, left: i32, right: i32) -> bool {
        if left > right {
            return false;
        }
        // left > 0 แปลว่าช่วงนี้ไม่ได้เริ่มจากขอบห้องซ้ายสุด แต่มีเก้าอี้ left - 1 คั่นอยู่ทางซ้าย 
        //ตามกฎของช่วงว่าง [left, right] ควรเป็นช่วงว่างที่ถูกคั่นด้วย คนที่นั่งอยู่ ที่ left - 1
        if left > 0 && !self.occupied.contains(&(left - 1)) {
            return false;
        }
        // ถ้า right < self.n - 1 แปลว่าช่วงนี้ไม่ได้จบที่ขอบห้องขวาสุด แต่มีเก้าอี้ right + 1 อยู่ถัดไปทางขวา
        // ถ้าเก้าอี้ right + 1 ดันไม่มีคนนั่งอยู่แล้ว แปลว่าขอบเขตขวาของช่วงนี้ล้าสมัยไปแล้ว จึงโยนช่วงนี้ทิ้ง
        if right < self.n - 1 && !self.occupied.contains(&(right + 1)) {
            return false;
        }

        // ตรวจว่ามีคนนั่งใน [left, right] รึยัง
        self.occupied.range(left..=right).next().is_none()
    }

    fn new(n: i32) -> Self {
        let mut pq = BinaryHeap::new();
        if n > 0 {
            pq.push(Self::make_interval(n, 0, n - 1));
        }

        ExamRoom {
            n,
            occupied: BTreeSet::new(),
            pq,
        }
    }
    
    fn seat(&mut self) -> i32 {
        // หาช่องว่างที่มีขนาดใหญ่สุดแล้วใส่คนไปนั่งในตำแหน่งที่ดีที่สุด
        while let Some((_dist, neg_seat, left, right)) = self.pq.pop() {
            if !self.is_valid(left, right) {
                continue;
            }
            let s = -neg_seat;
            self.occupied.insert(s);
            
            // ใส่ช่วงใหม่ลงไป
            if left <= s - 1 {
                self.pq.push(Self::make_interval(self.n, left, s - 1));
            }
            if s + 1 <= right {
                self.pq.push(Self::make_interval(self.n, s + 1, right));
            }
            return s;
        }
        -1
    }
    
    fn leave(&mut self, p: i32) {
        if !self.occupied.remove(&p) {
            return;
        }
        // _^__^__*__^__^_ เมื่อนำ "*" ออกจะเกิดช่วงใหม่(ไม่มีการลบช่วงเก่าในตอนนี้)
        let left = self.occupied.range(..p).next_back().map_or(0, |&x| x + 1);
        let right = self.occupied.range((p + 1)..).next().map_or(self.n - 1, |&x| x - 1);

        if left <= right {
            self.pq.push(Self::make_interval(self.n, left, right));
        }
    }
}

/**
 * Your ExamRoom object will be instantiated and called as such:
 * let obj = ExamRoom::new(n);
 * let ret_1: i32 = obj.seat();
 * obj.leave(p);
 */