#include <cpptrace/from_current.hpp>
#include <cstdlib>
#include <iostream>

int main(int argc, char* argv[]) {
  CPPTRACE_TRY {
    //
    std::exit(EXIT_SUCCESS);
  }
  CPPTRACE_CATCH(const std::exception& e) {
    std::cerr << e.what() << std::endl;
    cpptrace::from_current_exception().print(std::cerr, false);
    std::exit(EXIT_FAILURE);
  }
}