#pragma once

#include <string>

#include "dbconnector/pool/acquire_mode.hpp"
#include "duckdb/common/exception.hpp"

namespace dbconnector {
namespace storage {

inline pool::AcquireMode ParseAcquireMode(const std::string &mode) {
	try {
		return pool::AcquireModeHelpers::FromString(mode);
	} catch (const pool::PoolException &e) {
		throw duckdb::InvalidInputException(e.what());
	}
}

} // namespace storage
} // namespace dbconnector
