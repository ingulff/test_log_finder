/* 
 * ᛝ
*/

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.hpp>

#include <string_view>

namespace tt_tests
{

#ifdef RESOURCE_DIR
constexpr std::string_view resource_dir = RESOURCE_DIR;
#endif // RESOURCE_DIR

} // namespace tt_tests
