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

#ifndef CEE_CORE_UTIL_H_
#define CEE_CORE_UTIL_H_

#include <cerrno>
#include <cstdint>
#include <stdio.h>
#include <unistd.h>

#if defined(__GNUC__)
#define CEE_NODISCARD [[__nodiscard__]]
#else
#define CEE_NODICARD [[nodiscard]]
#endif

namespace cee::core {
	namespace details {
		constexpr int MAX_WRITE_ATTEMPTS = 3;

		inline size_t GetThreadID() {
			return static_cast<size_t>(gettid());
		}

		inline int64_t SafeWrite(FILE *dst, const void *src, std::size_t size) {
			const char *ptr = static_cast<const char *>(src);
			std::size_t written = 0;
			int attempts = 0;

			while (written < size) {
				errno = 0;

				const std::size_t result = ::fwrite(ptr + written, 1, size - written, dst);
				const int error = errno;

				written += result;
				if (written == size)
					break;

				if (::ferror(dst)) {
					if (error != EAGAIN && error != EINTR)
						return -error;
					::clearerr(dst);
				}

				if (result > 0)
					attempts = 0;
				else if (++attempts >= MAX_WRITE_ATTEMPTS)
					break;
			}

			return written;
		}
	}

	inline size_t ThreadID() noexcept {
		static thread_local size_t id = details::GetThreadID();
		return id;
		// return details::GetThreadID();
	}
}

#endif

