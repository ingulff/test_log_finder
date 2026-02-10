/**
 *  ᛝ
 */
#include <windows.h>
#include <fstream>
#include <filesystem>
#include <ios>
#include <ostream>
#include <string>
#include <vector>

#include <cstdint>
#include <cstring>

#include "error.hpp"
#include "worker.hpp"
#include "task.hpp"
#include "settings/options_config.hpp"
#include "utils/io_helpers.hpp"
#include "utils/settings_initialization.hpp"


namespace tt_program
{

namespace constants
{

#ifdef LOGS_PATH
static constexpr std::string_view logs_path = LOGS_PATH;
#else
static constexpr std::string_view logs_path = "./logs";
#endif // LOGS_PATH

#ifdef LOGS_COUNT
static constexpr int logs_count = LOGS_COUNT;
#else
static constexpr int logs_count = 20;
#endif // LOGS_COUNT

#ifdef SEARCH_PATTERN
static constexpr std::string_view pattern = SEARCH_PATTERN;
#else
static constexpr std::string_view pattern = "Startup: MetaTrader 4 Server 4.00";
#endif // SEARCH_PATTERN

}; // namespace constants

struct file_info_t
{
    std::string path;
    std::string date; // YYYYMMDD из имени файла
};

struct result_t
{
    std::string line;
    bool found;
};

class worker_t::worker_t_impl
{
public:
	worker_t_impl()
		: m_out_stream(tt_program::utils::dummy_osteam)
		, m_log_dir()
        , m_encoding()
	{
		m_out_stream.flush(); 
	}

	worker_t_impl(worker_t_impl & other) = delete;

	worker_t_impl & operator=(worker_t_impl & other) = delete;

	worker_t_impl(worker_t_impl && other) = default;

	worker_t_impl & operator=(worker_t_impl && other) = default;

	~worker_t_impl() = default;

	worker_t_impl(std::ostream & out_stream)
		: m_out_stream(out_stream)
		, m_log_dir()
        , m_encoding()
	{
		m_out_stream.flush();
	}

public:
	
	error::errc process(const tt_program::task::task_t & task)
	{
		return process_impl(task);
	}

private:
	error::errc process_impl(const tt_program::task::task_t & task)
	{
        error::errc res = error::errc::ok;
		std::visit([&task, &res, this](const auto & command)
		{
			res = this->process_impl(command);
		}, task.m_task);

        return res;
	}

	error::errc process_impl(const tt_program::task::print_help_msg_t &)
	{
		tt_program::utils::print_message(m_out_stream, tt_program::settings::help_message);
        return error::errc::ok;
	}

	error::errc process_impl(const tt_program::task::find_pattern_t & command)
	{
        error::errc ret_code = error::errc::not_found_pattern;
        std::string_view logs_path = constants::logs_path;
        m_encoding = command.encoding;
        if(!command.logs_dir.empty())
        {
            m_out_stream << command.logs_dir << '\n';
            logs_path = command.logs_dir;
             m_out_stream << logs_path << '\n';
        }
        auto files = get_log_files(logs_path);
        for(const auto& file : files)
        {
            auto result = search_in_file(file.path);
            if(result.found)
            {
                tt_program::utils::print_message(m_out_stream, result.line);
                ret_code = error::errc::ok;
                break;
            }
        }

        return ret_code;
	}

	error::errc process_impl(std::monostate)
	{
        return error::errc::unknown;
	}

private:
    std::vector<file_info_t> get_log_files(const std::string_view log_dir)
    {
        std::vector<file_info_t> files;
        files.reserve(constants::logs_count);
        for(const auto & entry : std::filesystem::directory_iterator(log_dir))
        {
            if(entry.is_regular_file())
            {
                std::string filename = entry.path().filename().string();
                std::string date;
                if(parse_date(filename, date))
                {
                    files.emplace_back(file_info_t{entry.path().string(), date});
                }
            }
        }
        std::sort(files.begin(), files.end(),
            [](const file_info_t& lh, const file_info_t & rh){
                return lh.date > rh.date;
            });

        return files;
    }

    bool parse_date(const std::string_view filename, std::string & date)
    {
        if(filename.length() < 12 || filename.substr(filename.length() - 4) != ".log")
        {
            return false;
        }

        date = filename.substr(0,8); // YYYYMMDD
        return date.length() == 8 && std::all_of(date.begin(), date.end(), ::isdigit);
    }

    result_t search_in_file(const std::string_view filename)
    {
        HANDLE h_file = CreateFileA(filename.data(), GENERIC_READ, FILE_SHARE_READ,
            nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr
        );

        if(h_file == INVALID_HANDLE_VALUE)
        {
            throw std::ios_base::failure{std::string("No file: ") + std::string(filename)};
        }

        LARGE_INTEGER file_size;
        GetFileSizeEx(h_file, &file_size);
        if(file_size.QuadPart == 0)
        {
            CloseHandle(h_file);
            throw std::ios_base::failure{std::string("Invalid file size ") + std::string(filename)};
        }

        HANDLE h_map = CreateFileMappingA(h_file, nullptr, PAGE_READONLY, 0, 0, nullptr);
        if(h_map == nullptr)
        {
            CloseHandle(h_file);
            throw std::ios_base::failure{std::string("Error with mapping file ") + std::string(filename)};
        }

        char *p_data = (char *)MapViewOfFile(h_map, FILE_MAP_READ, 0, 0, 0);
        if(!p_data)
        {
            CloseHandle(h_map);
            CloseHandle(h_file);
            throw std::ios_base::failure{std::string("Error with mapping file ") + std::string(filename)};
        }

        char * end = p_data + file_size.QuadPart - 1;
        while(end > p_data && *end == 0x00)
        {
            --end;
        }

        result_t result;
        if(m_encoding == "ansi")
        {
            result = search_with_ansi(p_data, end);
        }
        else
        {
            result = search_with_utf16((uint8_t*)p_data, end);
        }

        return result;
    }

    result_t search_with_ansi(char * data, char * end)
    {
        const char * pattern = constants::pattern.data();
        size_t pattern_len = constants::pattern.length();

        char *found = nullptr;
        char * pos = end;

        while(pos >= data + pattern_len -1)
        {
            while( (pos >= data + pattern_len -1) && ( *pos != 'S' ))
            {
                --pos;
            } 
            
            if(pos < data + pattern_len -1)
            {
                break;
            }

            if(memcmp(pos, pattern, pattern_len) == 0)
            {
                found = pos;
                break;
            }
            --pos;
        }

        if(!found)
        {
            return {
                "",
                false
            };
        }

        char* line_start = found;
        while (line_start > data && line_start[-1] != '\r' && line_start[-1] != '\n') 
            line_start--;
        
        char* line_end = found + constants::pattern.length();
        while (line_end < end && *line_end != '\r' && *line_end != '\n') 
            line_end++;
        
        return { std::string(line_start, line_end - line_start), true };
    }

    result_t search_with_utf16(uint8_t * data, char * end)
    {
        size_t total_size = end - (char*)data + 1;
        if(total_size >= 2)
        {
            if(data[0] == 0xFF && data[1] == 0xFE)
            {
                data += 2;
                total_size -= 2; // LE
            }
            else if(data[0] == 0xFE && data[1] == 0xFF)
            {
                // BE не поддерживаем
                throw std::ios_base::failure{"invalid encoding"};                
            }
        }

        int utf8_size = WideCharToMultiByte(CP_UTF8, 0, (WCHAR*)data, total_size/2, nullptr, 0, nullptr, nullptr);
        if(utf8_size <= 0)
        {
            return {
                "",
                false
            };
        }

        std::vector<char> utf8_buffer;
        utf8_buffer.reserve(utf8_size);
        WideCharToMultiByte(CP_UTF8, 0, (WCHAR*)data, total_size / 2, utf8_buffer.data(), utf8_size, nullptr, nullptr);
        return search_with_ansi(utf8_buffer.data(), utf8_buffer.data() + utf8_size - 1);
    }

private:
    std::ostream & m_out_stream;
	std::string m_log_dir;
    std::string m_encoding;
};


worker_t::worker_t()
	: m_worker_impl()
{
	m_worker_impl = std::make_unique<worker_t_impl>();
}

worker_t::~worker_t() = default;

worker_t::worker_t(worker_t && other) = default;

worker_t & worker_t::operator=(worker_t && other) = default;

worker_t::worker_t(std::ostream & out_stream)
	: m_worker_impl()
{
	m_worker_impl = std::make_unique<worker_t_impl>(out_stream);
}


error::errc worker_t::process(const tt_program::task::task_t & task)
{
	return m_worker_impl->process(task);
}

} // namespace tt_program
