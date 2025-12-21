#pragma once

#include <algorithm>
#include <cxxopts.hpp>
#include <filesystem>
#include <stdexcept>
#include <string>

class Application {
 private:
  inline static const std::string VERSION = "25.12.21";  // YY.MM.DD
  inline static const std::string NAME = "ApplicationName";

 public:
  static Application& get_instance() {
    static Application instance;
    return instance;
  }

  Application(const Application&) = delete;
  Application(Application&&) = delete;

  void init(int argc, const char* const argv[]) {
    if (argc < 1 || !argv ||
        std::any_of(
            argv, (argv + argc),
            [](const char* cstr) -> bool {
              return (cstr == nullptr) || (*cstr == 0);
            })) {
      throw std::invalid_argument("missing argcv.");
    }

    opts_.add_options(
        "Basic",
        {cxxopts::Option{"v,version", "Show version.",
                         cxxopts::value<bool>()->default_value("false")},
         cxxopts::Option{"h,help", "Show help.",
                         cxxopts::value<bool>()->default_value("false")}});

    res_ = opts_.parse(argc, argv);
    path_ = std::filesystem::canonical(argv[0]);
  }

  bool is_help_requested() const { return res_["help"].as<bool>(); }

  bool is_version_requested() const { return res_["version"].as<bool>(); }

  std::string help() const { return opts_.help(); }

  std::string version() const { return Application::VERSION; }

  std::string name() const { return Application::NAME; }

  std::filesystem::path path() const { return path_; }

  Application& operator=(const Application&) = delete;
  Application& operator=(Application&&) = delete;

 private:
  Application() : opts_("") {}

  cxxopts::Options opts_;
  cxxopts::ParseResult res_;
  std::filesystem::path path_;
};