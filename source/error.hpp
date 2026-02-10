/* 
 * ᛝ
 */

#ifndef TT_ERROR_HPP
#define TT_ERROR_HPP

namespace error
{

enum class errc
{
    not_found_pattern    = -1,
	ok                   = 0,
	unknown              = -2,
};

int to_int(errc error_code) noexcept;

} //namespace error

#endif // TT_ERROR_HPP