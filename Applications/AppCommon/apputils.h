#pragma once

#include <optional>
#include <string_view>

namespace Utilities::App
{
// convenience function used by an application to load a kernel module
// only works if the applications are consistent regarding directory structure relative to the project root
std::optional<std::string> loadKernelModule(const std::string_view moduleName);
} // namespace Utilities::App
