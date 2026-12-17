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
    fn build(
        preorder: &[i32],
        idx: &mut usize,
        bound: i32,
    ) -> Option<Rc<RefCell<TreeNode>>> {
        if *idx == preorder.len() || preorder[*idx] > bound {
            return None;
        }

        let val = preorder[*idx];
        *idx += 1;

        let mut node = TreeNode::new(val);
        node.left = Self::build(preorder, idx, val);
        node.right = Self::build(preorder, idx, bound);

        Some(Rc::new(RefCell::new(node)))
    }

    pub fn bst_from_preorder(preorder: Vec<i32>) -> Option<Rc<RefCell<TreeNode>>> {
        let mut idx = 0;
        Self::build(&preorder, &mut idx, i32::MAX)
    }
}