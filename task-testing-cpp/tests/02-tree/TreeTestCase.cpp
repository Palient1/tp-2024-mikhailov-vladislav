#include "TreeTestCase.h"
#include "Tree.h"
#include <iostream>

void TreeTestCase::SetUp() {
  std::string path_name = std::tmpnam(nullptr);
  fs::create_directories(path_name);
  path = fs::u8path(path_name);
}

TEST_F(TreeTestCase, Filter_Non_Dir) {
  std::ofstream file(path / "file");
  file.close();
  ASSERT_NO_THROW(FilterEmptyNodes(GetTree(path, false),"."));
}

TEST_F(TreeTestCase, Filter_No_Children_Throw) {
  ASSERT_THROW(FilterEmptyNodes(GetTree(path, true),"."),
               std::runtime_error);
}

TEST_F(TreeTestCase, Filter_With_Children_Throw) {
  fs::create_directories(path / "dir");
  ASSERT_NO_THROW(FilterEmptyNodes(GetTree(path, true),"."));
}

TEST_F(TreeTestCase, Invalid_Path) {
  ASSERT_THROW(GetTree("This_Dir_Does_Not_Exist", true),
               std::invalid_argument);
}

TEST_F(TreeTestCase, GetTree_From_File) {
  std::ofstream file(path / "file");
  file.close();
  path = path / "file";
  ASSERT_THROW(GetTree(path, true),
               std::invalid_argument);
}

TEST_F(TreeTestCase, GetTree_Dirs_Only) {
  fs::create_directories(path / "dir");
  std::ofstream file(path / "file");
  file.close();
  ASSERT_NO_THROW(GetTree(path, true));
}

TEST_F(TreeTestCase, Operator_EQ) {
  FileNode node = GetTree(path, false);
  ASSERT_TRUE(node == node);
}
