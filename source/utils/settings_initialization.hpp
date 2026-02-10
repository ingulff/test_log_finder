/* 
 * ᛝ
 */

#ifndef TT_DEFAULT_INITIALIZATION_HELPERS_HPP
#define TT_DEFAULT_INITIALIZATION_HELPERS_HPP

#include <iterator>

#include "settings/cli_options.hpp"
#include "settings/cli_options_parser.hpp"
#include "settings/options_config.hpp"
#include "settings/options_validator.hpp"

namespace tt_program::utils
{

#ifdef WORKER_BUFFER_SIZE

constexpr std::uint32_t default_buffer_size = WORKER_BUFFER_SIZE;

#else

// to make testing easier 
constexpr std::uint32_t default_buffer_size = 1024;

#endif // WORKER_BUFFER_SIZE

inline void config_default_parser(tt_program::settings::cli_options_parser & parser, tt_program::settings::options_t & options)
{
	using option_type = tt_program::settings::cli_options_parser::option_type;

	using tt_program::settings::help_option_flags;
	using tt_program::settings::encoding_option_flags;
	using tt_program::settings::logs_path_option_flags;

	parser.add_option( { std::cbegin(help_option_flags), std::cend(help_option_flags) }, &(options.need_show_help_msg), option_type::non_parametric );
	parser.add_option( { std::cbegin(logs_path_option_flags), std::cend(logs_path_option_flags) }, &(options.log_path), option_type::parametric );
	parser.add_option( { std::cbegin(encoding_option_flags), std::cend(encoding_option_flags) }, &(options.encoding), option_type::parametric);
}


inline void config_default_validator(tt_program::settings::opt_validat_uniqu_ptr & validator)
{
	using tt_program::settings::help_option_flags;
	using tt_program::settings::logs_path_option_flags;
	using tt_program::settings::encoding_option_flags;
	using tt_program::settings::encoding_values;

	for(const auto & flag : help_option_flags)
	{
		validator->add_option( std::string(flag), std::string(flag), {} );
	}

	for(const auto & flag : logs_path_option_flags)
	{
		validator->add_option( std::string(flag), std::string(flag), {} );
	}

	for(const auto & value : encoding_values)
	{
		for(const auto & flag : encoding_option_flags)
		{
			validator->add_option( std::string(value), std::string(flag), {} );
		}
	}
}

} // namespace tt_program::utils

#endif // TT_DEFAULT_INITIALIZATION_HELPERS_HPP