#include <cassert>
#include <format>
#include <iostream>
#include <optional>
#include <string>
#include <sstream>
#include <print>

#include "error.hpp"



std::string Error::getCodeSubstr(int desired_line) {
	assert(m_code);
	
  std::istringstream stream(*m_code);
  std::string line;
  int current_line = 1;

  while (std::getline(stream, line)) {
    if (current_line == desired_line) {
			return line;
      break;
		}
    current_line++;
	}

  if (current_line < desired_line && stream.eof()) {
    std::println(stderr, "ERROR: The line the error was said to be on does not exist");
		return "";
  }
	else if (stream.bad()) {
		std::abort();
	}
	else if (stream.fail()) {
		std::abort();
  }
  else {
		std::abort();
	}
}


Error::Error(ErrorType type, const int line_num, std::string error_str) : m_type(type), m_line_num(line_num), m_error_str(error_str) {};


std::string Error::get() {
  std::string buffer;

  buffer += '\n';
	buffer += std::format("line {}\n", std::to_string(m_line_num));
  buffer += getCodeSubstr(m_line_num);
  buffer += '\n';
  buffer += std::format("{}: {}", STRINGIFY(m_type), m_error_str);

	return buffer;
}

ErrorType Error::type() {
  return m_type;
}

void Error::addCode(const std::string& code) {
	m_code = code;
}
