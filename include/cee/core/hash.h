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

#ifndef CEE_CORE_HASH_H_
#define CEE_CORE_HASH_H_

#include <string>
#include <cstring>

namespace cee {
namespace core {
	template<typename T>
	concept IdentityHashable = 
		std::same_as<std::remove_cv_t<T>, signed char> ||
		std::same_as<std::remove_cv_t<T>, unsigned char> ||
		std::same_as<std::remove_cv_t<T>, short> ||
		std::same_as<std::remove_cv_t<T>, unsigned short> ||
		std::same_as<std::remove_cv_t<T>, int> ||
		std::same_as<std::remove_cv_t<T>, unsigned int> ||
		std::same_as<std::remove_cv_t<T>, long> ||
		std::same_as<std::remove_cv_t<T>, unsigned long> ||
		std::same_as<std::remove_cv_t<T>, long long> ||
		std::same_as<std::remove_cv_t<T>, unsigned long long>;

	template<typename T>
	struct Hash {
		constexpr std::size_t operator()(T v) const = 0;
	};

	template<IdentityHashable T>
	struct Hash<T> {
		constexpr std::size_t operator()(T v) const noexcept {
			return static_cast<std::size_t>(v);
		}
	};

	template<>
	struct Hash<const char *> {
		constexpr std::size_t operator()(const char *s, std::size_t l) const noexcept {
			std::size_t h = 5381;
			
			for (std::size_t i = 0; i < l; i++)
				h = ((h << 5) + h) + s[i]; /* h * 33 + s[i] */
			
			return h;
		}

		constexpr std::size_t operator()(const char *s) const noexcept {
			return (*this)(s, std::strlen(s));
		}
	};

	template<>
	struct Hash<std::string> {
		constexpr std::size_t operator()(const std::string &s) const noexcept {
			::cee::core::Hash<const char *> h;
			return h(s.data(), s.size());
		}
	};

	template<>
	struct Hash<std::string_view> {
		constexpr std::size_t operator()(const std::string_view &sv) const noexcept {
			::cee::core::Hash<const char *> h;
			return h(sv.data(), sv.size());
		}
	};

	template<typename T>
	inline constexpr void HashCombine(std::size_t &s, const T &v) noexcept {
		::cee::core::Hash<T> h;
		s ^= h(v) + 0x9e3779b9 + (s << 6) + (s >> 2);
	}
}
}

#endif

