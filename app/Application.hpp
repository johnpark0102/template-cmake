#pragma once

#include <spdlog/sinks/stdout_sinks.h>
#include <spdlog/spdlog.h>

#include <algorithm>
#include <cxxopts.hpp>
#include <filesystem>
#include <stdexcept>
#include <string>

namespace ns {

class Application {
 public:
  static Application& get_instance() {
    static Application instance{};
    return instance;
  }

  Application(const Application&) = delete;
  Application(Application&&) = delete;

  void init(int argc, const char* const argv[]) {
    if (argc <= 0 || !argv ||
        std::any_of(argv, (argv + argc), [](const char* cstr) -> bool {
          return !cstr || (*cstr == 0);
        })) {
      throw std::invalid_argument("missing argcv.");
    }

    opts_.add_options(
        "Helper",
        {cxxopts::Option{"v,version", "Show version.",
                         cxxopts::value<bool>()->default_value("false")},
         cxxopts::Option{"h,help", "Show help.",
                         cxxopts::value<bool>()->default_value("false")}});

    res_ = opts_.parse(argc, argv);
    path_ = std::filesystem::canonical(argv[0]);

    init_logger();
  }

  bool is_help_requested() const { return res_["help"].as<bool>(); }

  bool is_version_requested() const { return res_["version"].as<bool>(); }

  std::string help() const { return opts_.help(); }

  std::string version() const { return "YY.MM.DD"; }

  std::string name() const { return "Your Application Name."; }

  std::filesystem::path path() const { return path_; }

  std::shared_ptr<spdlog::logger> logger() const { return logger_; }

  Application& operator=(const Application&) = delete;
  Application& operator=(Application&&) = delete;

 protected:
  Application() : opts_(""), logger_(spdlog::stdout_logger_mt("stdout")) {}

  void init_logger() {
    spdlog::set_default_logger(logger_);

#if defined(NDEBUG)
    spdlog::set_level(spdlog::level::info);
#else
    spdlog::set_level(spdlog::level::trace);
#endif

    spdlog::set_pattern("[%l][%C/%m/%d %T] %v");
  }

  cxxopts::Options opts_;
  cxxopts::ParseResult res_;
  std::filesystem::path path_;
  std::shared_ptr<spdlog::logger> logger_;
};

inline Application& App() { return Application::get_instance(); }

}  // namespace ns
