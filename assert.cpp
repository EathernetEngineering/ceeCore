/*
 * ceeCore
 * Copyright (C) 2025 Chloe Eather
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

#include <cee/core/assert.h>

namespace cee::core {
	static void DefaultHandler(const char *expr, const std::source_location &loc, fmt::string_view msg) {
		fmt::println(stderr, "Assertion {} failed: {}:{}", expr, loc.file_name(), loc.line());
		if (msg.size() > 0)
			fmt::println(stderr, "{}", msg);
	}

	static AssertionFailureProc g_Proc = DefaultHandler;

	void InstallAssertHandler(AssertionFailureProc proc) {
		g_Proc = proc;
	}

	void UninstallAssertHandler() {
		g_Proc = DefaultHandler;
	}

	namespace details {
		void AssertionMessage(const char *expr, const std::source_location &loc, fmt::string_view msg) {
			g_Proc(expr, loc, msg);
		}
	}
}

