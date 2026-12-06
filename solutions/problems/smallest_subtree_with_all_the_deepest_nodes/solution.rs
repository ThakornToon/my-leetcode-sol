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
    pub fn subtree_with_all_deepest(root: Option<Rc<RefCell<TreeNode>>>) -> Option<Rc<RefCell<TreeNode>>> {
        fn dfs(
            node: Option<Rc<RefCell<TreeNode>>>,
        ) -> (i32, Option<Rc<RefCell<TreeNode>>>) {
            match node {
                None => (0, None),
                Some(n) => {
                    let (left, right) = {
                        let b = n.borrow();
                        (b.left.clone(), b.right.clone())
                    };
                    let (l_depth, l_lca) = dfs(left);
                    let (r_depth, r_lca) = dfs(right);

                    if l_depth > r_depth {
                        (l_depth + 1, l_lca)
                    } else if r_depth > l_depth {
                        (r_depth + 1, r_lca)
                    } else {
                        (l_depth + 1, Some(n))
                    }
                }
            }
        }

        dfs(root).1
    }
}