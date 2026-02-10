/* 
 * ᛝ
 */

#ifndef TT_OPTIONS_CONFIG_HPP
#define TT_OPTIONS_CONFIG_HPP

#include <array>
#include <iterator>
#include <string_view>
#include <vector>

#include "settings/options_value.hpp"

namespace tt_program::settings
{

static constexpr std::string_view help_message = R"(Usage:

  log_finder [options]

  Example:

  log_finder -l ./custom_logs -e ansi
  log_finder -e utf16

  Options:
  
  -e <ansi or utf16>          = Specifies encoding
  -l --logs <path-to-logs>    = Specifies a path to logs files
  -h                          = Show help message)";

constexpr std::array<std::string_view, 1> help_option_flags{ "-h" };
constexpr std::array<std::string_view, 1> encoding_option_flags{ "-e" };
constexpr std::array<std::string_view, 2> logs_path_option_flags{ "-l", "--logs" };

constexpr std::array<std::string_view, 2> encoding_values{ "ansi", "utf16" };

} // namespace tt_program::settings

#endif // TT_OPTIONS_CONFIG_HPP
