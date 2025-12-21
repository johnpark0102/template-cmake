#include <spdlog/spdlog.h>

#include <cpptrace/from_current.hpp>
#include <cstdlib>
#include <iostream>

#include "Application.hpp"

static void init_logger() {
#if defined(NDEBUG)
  spdlog::set_level(spdlog::level::info);
#else
  spdlog::set_level(spdlog::level::trace);
#endif

  spdlog::set_pattern("[%l][%C/%m/%d %T] %v");
}

int main(int argc, char* argv[]) {
  CPPTRACE_TRY {
    auto& app = Application::get_instance();
    app.init(argc, argv);

    init_logger();
    spdlog::info("Application start.");
    spdlog::trace("{} {} {}", app.name(), app.version(), app.path().string());
    //

    spdlog::info("Job completed.");
    std::exit(EXIT_SUCCESS);
  }
  CPPTRACE_CATCH(const std::exception& e) {
    std::cerr << e.what() << std::endl;
    cpptrace::from_current_exception().print(std::cerr, false);
    std::exit(EXIT_FAILURE);
  }
}