#pragma once

#include <chrono>
#include <condition_variable>
#include <mutex>

#include "dbconnector/pool.hpp"
#include "duckdb/parallel/task_scheduler.hpp"

namespace dbconnector {
namespace storage {

template <typename ConnectionT>
class ConnectionPool : public pool::ConnectionPool<ConnectionT> {
public:
	using pool::ConnectionPool<ConnectionT>::ConnectionPool;

protected:
	std::cv_status WaitForConnection(std::unique_lock<std::mutex> &lock,
	                                 std::chrono::steady_clock::time_point deadline) override {
		duckdb::TaskScheduler::BlockingScope blocking;
		return pool::ConnectionPool<ConnectionT>::WaitForConnection(lock, deadline);
	}
};

} // namespace storage
} // namespace dbconnector
