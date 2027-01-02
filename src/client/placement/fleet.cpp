#include "fleet.hpp"

#include "../../game/ships/fleet.hpp"

bool Fleet::ready() const {
  return m_index >= static_cast<int>(CLASSIC_FLEET.size());
}

int Fleet::current_size() const {
  if (ready()) {
    return 0;
  }
  return CLASSIC_FLEET[m_index];
}

std::vector<int> Fleet::remaining() const {
  std::vector<int> remaining;
  for (int i = m_index; i < static_cast<int>(CLASSIC_FLEET.size()); i++) {
    remaining.push_back(CLASSIC_FLEET[i]);
  }
  return remaining;
}

void Fleet::advance() { m_index += 1; }

void Fleet::reset() { m_index = 0; }
