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

#ifndef CEE_CORE_ASSERT_H_
#define CEE_CORE_ASSERT_H_

#include <cee/core/config.h>
#include <source_location>

#if CEE_ENABLE_ASSERTIONS
	#include <cstdio>
	#include <filesystem>
	#include <fmt/format.h>
#endif
#if CEE_ENABLE_ASSERTIONS_RAISE
#endif

/*
 **************************************************
 ****************** Assertions <3 *****************
 **************************************************
 */
#if CEE_ENABLE_ASSERTIONS_RAISE
	#if defined(__has_builtin) && __has_builtin(__builtin_debugtrap)
		#define CEE_DEBUG_BREAK() __builtin_debugtrap()
	#else
		#include <csignal>
		#define CEE_DEBUG_BREAK() std::raise(SIGTRAP)
	#endif
#else // CEE_ENABLE_ASSERTIONS_RAISE
	#define CEE_DEBUG_BREAK() ((void)0)
#endif // CEE_ENABLE_ASSERTIONS_RAISE

using AssertionFailureProc =  void(*)(const char *expr, const std::source_location &loc, fmt::string_view msg);

namespace cee::core {
	void InstallAssertHandler(AssertionFailureProc proc);
	void UninstallAssertHandler();

	namespace details {
		void AssertionMessage(const char *expr, const std::source_location &loc, fmt::string_view msg);

		template<typename ...Args>
		constexpr void AssertionFailure(const char *expr, const std::source_location &loc, fmt::format_string<Args...> msg, Args &&...args) {
			AssertionMessage(expr, loc, fmt::format(msg, std::forward<Args>(args)...));
		}
	}
}


#define CEE_HAS_ARGS_IMPL(x, ...) x
#define CEE_HAS_ARGS(...) CEE_HAS_ARGS_IMPL(__VA_OPT__(1, ) 0)

#define CEE_COMPOSE_MACRO_IMPL(lhs, rhs) lhs##rhs
#define CEE_COMPOSE_MACRO(lhs, rhs) CEE_COMPOSE_MACRO_IMPL(lhs, rhs)

#if CEE_ENABLE_ASSERTIONS
	#define CEE_ASSERT_IMPL_0(cond) do {                                  \
		if (!(cond)) {                                                    \
			::cee::core::details::AssertionFailure(                       \
					#cond,                                                \
					std::source_location::current());                     \
			CEE_DEBUG_BREAK();                                            \
		}                                                                 \
	} while (0)

	#define CEE_ASSERT_IMPL_1(cond, ...) do {                             \
		if (!(cond)) {                                                    \
			::cee::core::details::AssertionFailure(                       \
					#cond,                                                \
					std::source_location::current(),                      \
					__VA_ARGS__);                                         \
			CEE_DEBUG_BREAK();                                            \
		}                                                                 \
	} while (0)
#else // CEE_ENABLE_ASSERTIONS
	#define CEE_ASSERT_IMPL_0(...) ((void)(0))
	#define CEE_ASSERT_IMPL_1(...) ((void)(0))
#endif // CEE_ENABLE_ASSERTIONS

#define CEE_VERIFY_IMPL_0(cond) do {                                      \
	if (!(cond)) {                                                        \
		::cee::core::details::AssertionFailure(                           \
				#cond,                                                    \
				std::source_location::current());                         \
		CEE_DEBUG_BREAK();                                                \
	}                                                                     \
} while (0)

#define CEE_VERIFY_IMPL_1(cond, ...) do {                                 \
	if (!(cond)) {                                                        \
		::cee::core::details::AssertionFailure(                           \
				#cond,                                                    \
				std::source_location::current(),                          \
				__VA_ARGS__);                                             \
		CEE_DEBUG_BREAK();                                                \
	}                                                                     \
} while (0)

#define CEE_ASSERT(cond, ...) \
	CEE_COMPOSE_MACRO(CEE_ASSERT_IMPL_, CEE_HAS_ARGS(__VA_ARGS__))((cond) __VA_OPT__(, ) __VA_ARGS__)

#define CEE_VERIFY(cond, ...) \
	CEE_COMPOSE_MACRO(CEE_VERIFY_IMPL_, CEE_HAS_ARGS(__VA_ARGS__))((cond) __VA_OPT__(, ) __VA_ARGS__)

#endif

