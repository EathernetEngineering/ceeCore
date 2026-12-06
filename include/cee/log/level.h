/*
 * ceeCore
 * Copyright (C) 2026 Chloe Eather
 *
 * This program is free software: you can redistribute it and/or modify it under the
 * terms of the GNU General Public License as published by the Free Software
 * Foundation, either version 3 of the License, or (at your option) any later
 * version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT ANY
 * WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU General Public License for more
 * details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef CEE_LOG_LEVEL_H_
#define CEE_LOG_LEVEL_H_

#include <cee/core/except.h>

#include <atomic>
#include <string_view>

namespace cee::log {
	enum class Level : int {
		Trace = 0,
		Debug = 1,
		Info = 2,
		Warning = 3,
		Error = 4,
		Critical = 5,
		Disabled = 6
	};

	constexpr std::string_view LevelName(Level level) {
		using namespace std::string_view_literals;

		switch (level) {
			case Level::Trace:
				return "trace"sv;
			case Level::Debug:
				return "debug"sv;
			case Level::Info:
				return "info"sv;
			case Level::Warning:
				return "warning"sv;
			case Level::Error:
				return "error"sv;
			case Level::Critical:
				return "critical"sv;
			case Level::Disabled:
				return ""sv;
		}
		throw core::InvalidParameter("level not a valid value");
	}

	namespace details {
		using AtomicLevel = std::atomic<int>;
		constexpr auto ToAtomicLevel(Level level) { return static_cast<AtomicLevel::value_type>(level); }
		constexpr auto ToLevel(AtomicLevel::value_type level) { return static_cast<Level>(level); }
	}
}

#endif

