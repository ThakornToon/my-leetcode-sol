// Definition for a binary tree node.
// #[derive(Debug, PartialEq, Eq)]
// pub struct TreeNode {
//   pub val: i32,
//   pub left: Option<Rc<RefCell<TreeNode>>>,
//   pub right: Option<Rc<RefCell<TreeNode>>>,
// }
// 
// impl TreeNode {
//   #[inline]
//   pub fn new(val: i32) -> Self {
//     TreeNode {
//       val,
//       left: None,
//       right: None
//     }
//   }
// }
use std::rc::Rc;
use std::cell::RefCell;
impl Solution {
    pub fn prune_tree(root: Option<Rc<RefCell<TreeNode>>>) -> Option<Rc<RefCell<TreeNode>>> {
        let node_rc: Rc<RefCell<TreeNode>> = root?;
        {
            // Post Order
            let mut node = node_rc.borrow_mut();  // เสมือนได้ &mut TreeNode
            let pruned_left = Self::prune_tree(node.left.take());
            let pruned_right = Self::prune_tree(node.right.take());
            node.left = pruned_left;
            node.right = pruned_right;

            if node.val == 0 && node.left.is_none() && node.right.is_none() {
                return None;
            }
        }  // ปล่อย borrow node_rc เพื่อ return ได้ในตอนท้าย

        Some(node_rc)
    }
}