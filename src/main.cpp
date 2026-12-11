#include <getopt.h>

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <optional>
#include <string>

#include "App.hpp"
#include "Utils/Application.hpp"
#include "spdlog/spdlog.h"

const Applicattion::CommandlineArgs handleArgs(int argc, char* argv[]);

int main(int argc, char* argv[]) {
  // parse command line arguments
  auto args = handleArgs(argc, argv);

  if (args.imagePath.has_value())
    std::cout << args.imagePath.value() << std::endl;
  if (args.workDir.has_value()) std::cout << args.workDir.value() << std::endl;
  if (args.outputPath.has_value())
    std::cout << args.outputPath.value() << std::endl;
  std::cout << std::filesystem::current_path() << std::endl;

  App app({.width = 800, .height = 600, .title = "Image To Low Poly Art"},
          args);
  return app.run();
}

bool checkPathIsValid(const std::filesystem::path& path) {
  return std::filesystem::exists(path);
}

const Applicattion::CommandlineArgs handleArgs(int argc, char* argv[]) {
  auto cmdArgs = Applicattion::CommandlineArgs();
  const auto callingDirectory = std::filesystem::current_path();

  for (;;) {
    int option_index = 0;
    const int c = getopt_long(argc, argv, "+i:o:d:", nullptr, &option_index);
    if (c == -1) break;

    switch (c) {
      case 'i':
        cmdArgs.imagePath = std::string(optarg);
        break;
      case 'o':
        cmdArgs.outputPath = std::string(optarg);
        break;
      case 'd':
        if (cmdArgs.workDir) {
          spdlog::error("Specify the working directory only once");
          std::exit(1);
        }
        cmdArgs.workDir = std::string(optarg);
        break;
      case '?':
        spdlog::error("Invalid command line option");
        std::exit(1);
      default:
        break;
    }
  }

  const int positionalCount = argc - optind;
  if (positionalCount > 1 || (positionalCount == 1 && cmdArgs.workDir)) {
    spdlog::error(
        "Expected at most one trailing working directory, and do not combine "
        "it with -d");
    std::exit(1);
  }
  if (positionalCount == 1) cmdArgs.workDir = std::string(argv[optind]);

  if (cmdArgs.workDir) {
    auto workDir = std::filesystem::path(*cmdArgs.workDir);
    if (workDir.is_relative()) workDir = callingDirectory / workDir;
    workDir = workDir.lexically_normal();
    if (!std::filesystem::is_directory(workDir)) {
      spdlog::error("Working directory is not a directory: {}",
                    workDir.string());
      std::exit(1);
    }
    cmdArgs.workDir = workDir.string();
  }

  if (cmdArgs.imagePath) {
    auto imagePath = std::filesystem::path(*cmdArgs.imagePath);
    if (imagePath.is_relative()) {
      const auto base = cmdArgs.workDir
                            ? std::filesystem::path(*cmdArgs.workDir)
                            : callingDirectory;
      imagePath = base / imagePath;
    }
    cmdArgs.imagePath = imagePath.lexically_normal().string();
  }

  if (cmdArgs.outputPath) {
    auto outputPath = std::filesystem::path(*cmdArgs.outputPath);
    if (outputPath.is_relative()) outputPath = callingDirectory / outputPath;
    outputPath = outputPath.lexically_normal();
    if (!checkPathIsValid(outputPath)) {
      spdlog::warn("Output path does not exist. Skipping argument");
      cmdArgs.outputPath.reset();
    } else {
      cmdArgs.outputPath = outputPath.string();
    }
  }

  return cmdArgs;
}
