#include "BinarySearchTree.hpp"
#include "unit_test_framework.hpp"

TEST(test_empty) {
  BinarySearchTree<int> tree;

  ASSERT_TRUE(tree.empty());
  ASSERT_EQUAL(tree.height(), 0);
  ASSERT_EQUAL(tree.size(), 0);
  std::ostringstream os;
  tree.traverse_inorder(os);
  ASSERT_EQUAL(os.str(), "");
  tree.traverse_preorder(os);
  ASSERT_EQUAL(os.str(), "");

  ASSERT_TRUE(tree.check_sorting_invariant());

  ASSERT_EQUAL(tree.begin(), tree.end());
  ASSERT_EQUAL(tree.min_element(), tree.begin());
  ASSERT_EQUAL(tree.max_element(), tree.begin());
  ASSERT_EQUAL(tree.min_greater_than(0), tree.begin());
  ASSERT_EQUAL(tree.find(0), tree.begin());

  // copy
  BinarySearchTree<int> tree2 = tree;
  ASSERT_EQUAL(tree2.size(), 0);
  ASSERT_EQUAL(tree2.begin(), tree2.end());

  // asignment
  tree2.insert(1);
  tree2.insert(3);
  tree2.insert(2);
  tree2 = tree;

  ASSERT_EQUAL(tree2.size(), 0);
  ASSERT_EQUAL(tree2.begin(), tree2.end());
}

TEST(test_general) {
  BinarySearchTree<int> tree;
  tree.insert(5);
  tree.insert(3);
  tree.insert(7);
  tree.insert(6);
  tree.insert(9);
  tree.insert(8);
  //         5
  //   3           7
  //           6       9
  //                 8

  ASSERT_EQUAL(tree.size(), 6);
  ASSERT_EQUAL(tree.height(), 4);
  ASSERT_FALSE(tree.empty());

  std::ostringstream os;
  tree.traverse_inorder(os);
  ASSERT_EQUAL(os.str(), "3 5 6 7 8 9 ");

  os.str("");
  tree.traverse_preorder(os);
  ASSERT_EQUAL(os.str(), "5 3 7 6 9 8 ");

  int answers[] = {3, 5, 6, 7, 8, 9};
  auto it = tree.begin();
  for (int i = 0; i < 6; ++i) {
    *it = answers[i];
    ++it;
  }
  ASSERT_EQUAL(tree.find(10), tree.end());

  ASSERT_EQUAL(tree.find(5), ++tree.begin());
  ASSERT_EQUAL(tree.find(6), ++ ++tree.begin());

  ASSERT_EQUAL(tree.min_greater_than(10), tree.end());
  ASSERT_EQUAL(tree.min_greater_than(9), tree.end());
  ASSERT_EQUAL(tree.min_greater_than(8), tree.max_element());
  ASSERT_EQUAL(tree.min_element(), tree.begin());
}

TEST_MAIN()
