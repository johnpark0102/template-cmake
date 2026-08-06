#include <spdlog/spdlog.h>

#include <cpptrace/formatting.hpp>
#include <cpptrace/from_current.hpp>
#include <cstdlib>
#include <iostream>
#include <sstream>

#include "Application.hpp"

extern int run();

int main(int argc, char* argv[]) {
  int ret = 0;

  CPPTRACE_TRY {
    auto& app = ns::App();
    app.init(argc, argv);

    bool is_query_mode = false;

    if (app.is_help_requested()) {
      std::cout << app.help() << std::endl;
      is_query_mode = true;
    } else if (app.is_version_requested()) {
      std::cout << app.version() << std::endl;
      is_query_mode = true;
    }

    ret = is_query_mode ? 0 : run();
  }
  CPPTRACE_CATCH(const std::exception& e) {
    auto& app = ns::App();
    app.logger()->critical(e.what());

    std::stringstream ss;

    cpptrace::formatter()
        .paths(cpptrace::formatter::path_mode::basename)
        .print(ss, cpptrace::from_current_exception());

    app.logger()->critical(ss.str());

    ret = 1;
  }

  return ret;
}