/**
 *  ᛝ
 */

#ifndef TT_WORKER_HPP
#define TT_WORKER_HPP

#include <memory>

#include "error.hpp"
#include "task.hpp"

namespace tt_program
{

class worker_t
{
public:
	worker_t();

	~worker_t();

	worker_t(worker_t & other) = delete;

	worker_t & operator=(worker_t & other) = delete;

	worker_t(worker_t && other);

	worker_t & operator=(worker_t && other);

	worker_t(std::ostream & out_stream);

public:
	error::errc process(const tt_program::task::task_t & task);

private:
	class worker_t_impl;
	std::unique_ptr<worker_t_impl> m_worker_impl;
};

} // namespace tt_program

#endif // TT_WORKER_HPP
