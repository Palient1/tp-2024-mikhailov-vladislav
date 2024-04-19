//
// Created by akhtyamovpavel on 5/1/20.
//


#pragma once

#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include <sstream>
#include <fstream>

namespace fs = std::filesystem;

class TreeTestCase : public ::testing::Test {
 protected:
  void SetUp() override;

 public:
  fs::path path;
};

