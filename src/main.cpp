#include "server/server.hpp"

int main(int argc, char **argv) {
  
  Server server(5555);
  
  server.run();

  return 0;
}
