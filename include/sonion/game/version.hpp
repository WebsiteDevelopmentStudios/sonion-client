#pragma once

#include <string_view>

namespace sonion::game {

// This build is intentionally version-locked. Any native game adapter must
// validate the running executable before installing hooks or touching memory.
inline constexpr std::string_view target_bedrock_version{"1.26.70"};

} // namespace sonion::game
