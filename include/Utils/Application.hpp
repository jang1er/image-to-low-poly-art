#pragma once

#include <optional>
#include <string>
namespace Applicattion {

struct CommandlineArgs {
  std::optional<std::string> imagePath;
  std::optional<std::string> workDir;
  std::optional<std::string> outputPath;
};
};  // namespace Applicattion
