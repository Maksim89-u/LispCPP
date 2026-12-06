#pragma once

#include <string>

class LeftParen {};

class RightParen {};

class NewLine {};

class Symbol {
public:
  std::string _data;
  explicit Symbol(const std::string& data); 
};

