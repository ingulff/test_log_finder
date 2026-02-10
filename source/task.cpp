/**
 *  ᛝ
 */

#include "task.hpp"
#include "utils/validation.hpp"

namespace tt_program::task
{

task_t::task_t()
	: m_task()
{}

task_t make_task(tt_program::settings::options_t & options)
{
	namespace utils = tt_program::utils;

	if( options.need_show_help_msg == true )
	{
		return task_t{ { print_help_msg_t{} } };
	}

	if( utils::is_encoding_option(options.encoding) )
	{
		find_pattern_t task;
		task.logs_dir = options.log_path;
        task.encoding = options.encoding;

		return task_t { task };
	}

	return {};
}

} // namespace tt_program::task
