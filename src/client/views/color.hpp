#pragma once

#include <string>

inline std::string color(const char *code, const std::string &text) {
  return std::string("\033[") + code + "m" + text + "\033[0m";
}
