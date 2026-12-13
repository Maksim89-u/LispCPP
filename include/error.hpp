#pragma once

#include <expected>
#include <optional>
#include <string>

#define STRINGIFY(x) #x

enum ErrorType {
  SyntaxError,
  TypeError,
  ArgumentError,
  ZeroDivisionError,
  UndefinedReference,
};


class Error {
private:
  
	inline static std::optional<std::string> m_code;
	ErrorType m_type;
  const std::string m_error_str;
  const int m_line_num;
  std::string getCodeSubstr(int desired_line);

public:
  Error(ErrorType type, const int line_num, std::string error_str);

  static void addCode(const std::string& code);
 
	std::string get();

	ErrorType type();
};
