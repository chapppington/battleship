#pragma once

#include <vector>

class Fleet {
  int m_index = 0;

public:
  bool ready() const;
  int current_size() const;
  std::vector<int> remaining() const;
  void advance();
  void reset();
};
