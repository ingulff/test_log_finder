/* 
 * ᛝ
 */

#include <iostream>
#include <filesystem>

#include "error.hpp"
#include "task.hpp"
#include "worker.hpp"
#include "settings/cli_options.hpp"
#include "settings/cli_options_parser.hpp"
#include "settings/options_validator.hpp"
#include "utils/io_helpers.hpp"
#include "utils/settings_initialization.hpp"

int main(int argc, char **argv)
{
    tt_program::settings::options_t options;
    tt_program::settings::cli_options_parser options_parser;
    auto validator = tt_program::settings::make_unique_option_validator();

    error::errc res = error::errc::ok;
    tt_program::worker_t worker{ std::cout };

    try
    {
        tt_program::utils::config_default_parser(options_parser, options);
        options_parser.parse(argc, argv);

        tt_program::utils::config_default_validator(validator);
        if( validator->is_options_valid(options) == true )
        {
            auto task = tt_program::task::make_task(options);
            res = worker.process(task);
        }
        else
        {
            tt_program::utils::print_message(std::cerr, "Invalid optional configuration\n");
            tt_program::utils::print_message(std::cout, tt_program::settings::help_message);

            res = error::errc::unknown;
        }
        
    }
    catch(std::invalid_argument ex)
    {
        tt_program::utils::print_message(std::cerr, ex.what());
        tt_program::utils::print_message(std::cout, tt_program::settings::help_message);

        res = error::errc::unknown;
    }
    catch(std::ios_base::failure ex)
    {
        tt_program::utils::print_message(std::cerr, ex.what());
        tt_program::utils::print_message(std::cout, tt_program::settings::help_message);

        res = error::errc::unknown;
    }
    catch(std::filesystem::filesystem_error ex)
    {
        tt_program::utils::print_message(std::cerr, ex.what());
        tt_program::utils::print_message(std::cout, tt_program::settings::help_message);
        
        res = error::errc::unknown;
    }
    catch(...)
    {
        tt_program::utils::print_message(std::cerr, "Unknown exception caught\n");

        res = error::errc::unknown;
    }

    return error::to_int(res);
}