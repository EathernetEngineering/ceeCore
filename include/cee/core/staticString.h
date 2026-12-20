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

#ifndef CEE_CORE_STATIC_STRING_H_
#define CEE_CORE_STATIC_STRING_H_

#include <cee/core/except.h>

#include <string_view>

#include <fmt/format.h>

namespace cee::core {
	template<std::size_t Sz, typename CharT = char, typename Traits = std::char_traits<CharT>>
	class StaticString {
	public:
		using value_type = CharT;
		using size_type = std::size_t;
		using reference = value_type&;
		using const_reference = const value_type&;
		using pointer = value_type*;
		using const_pointer = const value_type*;
		using iterator = pointer;
		using const_iterator = const_pointer;
		using reverse_iterator = std::reverse_iterator<iterator>;
		using const_reverse_iterator = std::reverse_iterator<const_iterator>;

		static constexpr size_type npos = static_cast<size_type>(-1);

	private:
		using sv_type = std::basic_string_view<CharT, Traits>;

	public:
		constexpr StaticString() noexcept {
			Traits::assign(m_Buf, s_Capacity + 1, 0);
		}

		constexpr StaticString(size_type count, CharT ch) {
			if (count > s_Capacity)
				throw RangeError("StaticString: count > capacity");
			Traits::assign(m_Buf, count, ch);
			m_Length = count;
			Traits::assign(m_Buf + count, s_Capacity - count + 1, 0);
		}

		template<std::input_iterator InputIt>
		constexpr StaticString(InputIt first, InputIt last) {
			while (first != last) {
				if (m_Length >= s_Capacity)
					throw RangeError(
							"StaticString: range [ first, last ] exceeds capacity");

				Traits::assign(m_Buf[m_Length++], *first);
				++first;
			}
			Traits::assign(m_Buf + m_Length, s_Capacity - m_Length + 1, 0);
		}

		constexpr StaticString(const CharT *s, size_type count)
		 : m_Length(count) {
			if (count >= s_Capacity)
				throw RangeError(
						"StaticString: input sring exceeds capacity");
			Traits::copy(m_Buf, s, count);
			Traits::assign(m_Buf + count, s_Capacity - count + 1, 0);
		}


		constexpr StaticString(const CharT *s)
		 : StaticString(s, Traits::length(s)) { }

		constexpr StaticString(std::nullptr_t) = delete;

		template<typename SV>
		requires std::is_convertible_v<const SV &, sv_type> &&
			(!std::is_convertible_v<const SV *, const StaticString *>) &&
			(!std::is_convertible_v<const SV &, const CharT *>)
		constexpr StaticString(const SV &t)
		 : StaticString(sv_wrapper(t)) { }

		template<typename SV>
		requires std::is_convertible_v<const SV &, sv_type>
		constexpr StaticString(const SV &t, size_type pos, size_type count)
		 : StaticString(toSV(t).substr(pos, count)) {
		}

		constexpr StaticString(const StaticString &other) noexcept
		 : m_Length(other.m_Length) {
			Traits::copy(m_Buf, other.m_Buf, m_Length);
			Traits::assign(m_Buf + m_Length, s_Capacity - m_Length + 1, 0);
		}

		constexpr StaticString(const StaticString &other,
				size_type pos) noexcept
		 : m_Length(other.m_Length - pos) {
			Traits::copy(m_Buf, other.m_Buf + pos, m_Length);
			Traits::assign(m_Buf + m_Length, s_Capacity - m_Length + 1, 0);
		}

		constexpr StaticString(const StaticString &other,
				size_type pos, size_type count)
		 : m_Length(count) {
			if (count > (other.m_Length - pos))
				throw RangeError("StaticString copy construct: count > size");
			Traits::copy(m_Buf, other.m_Buf + pos, count);
			Traits::assign(m_Buf + m_Length, s_Capacity - m_Length + 1, 0);
		}

		constexpr StaticString(std::initializer_list<CharT> ilist)
		 : StaticString(ilist.begin(), ilist.end()) { }

		constexpr StaticString &operator=(const StaticString &other) noexcept {
			return assign(other);
		}

		constexpr StaticString &operator=(const CharT *s) {
			return assign(s);
		}

		constexpr StaticString &operator=(CharT ch) noexcept {
			return assign(1, ch);
		}

		template<typename SV>
		requires std::is_convertible_v<const SV &, sv_type> &&
			(!std::is_convertible_v<const SV *, const StaticString *>) &&
			(!std::is_convertible_v<const SV &, const CharT *>)
		constexpr StaticString &operator=(const SV &t) {
			return assign(t);
		}

		constexpr StaticString &operator=(std::initializer_list<CharT> ilist) {
			return assign(ilist.begin(), ilist.end());
		}


		constexpr StaticString(StaticString &&) = delete;
		constexpr StaticString &operator=(StaticString &&) = delete;
		constexpr StaticString &operator=(std::nullptr_t) = delete;
		constexpr ~StaticString() = default;

		constexpr StaticString &assign(const StaticString &str) noexcept {
			Traits::copy(m_Buf, str.m_Buf, str.m_Length);
			m_Length = str.m_Length;
			Traits::assign(m_Buf + m_Length, s_Capacity - m_Length + 1, 0);

			return *this;
		}

		constexpr StaticString &assign(size_type count, CharT ch) {
			if (count > s_Capacity)
				throw RangeError("StaticString: count > capacity");

			Traits::assign(m_Buf, count, ch);
			m_Length = count;
			Traits::assign(m_Buf + m_Length, s_Capacity - m_Length + 1, 0);

			return *this;
		}

		constexpr StaticString &assign(const CharT *s, size_type count) {
			if (count > s_Capacity)
				throw RangeError("StaticString: count > capacity");

			Traits::copy(m_Buf, s, count);
			m_Length = count;
			Traits::assign(m_Buf + m_Length, s_Capacity - m_Length + 1, 0);

			return *this;
		}

		constexpr StaticString &assign(const CharT *s) {
			return assign(s, Traits::length(s));
		}

		template<typename SV>
		requires std::is_convertible_v<const SV &, sv_type> &&
			(!std::is_convertible_v<const SV *, const StaticString *>) &&
			(!std::is_convertible_v<const SV &, const CharT *>)
		constexpr StaticString &assign(const SV &t) {
			sv_type sv = toSV(t);
			return assign(sv.data(), sv.size());
		}

		template<typename SV>
		requires std::is_convertible_v<const SV &, sv_type> &&
			(!std::is_convertible_v<const SV *, const StaticString *>) &&
			(!std::is_convertible_v<const SV &, const CharT *>)
		constexpr StaticString &assign(const SV &t,
				size_type pos, size_type count = npos) {
			sv_type sv(t);
			return assign(sv.substr(pos, count == npos ? sv.size() : count));
		}

		constexpr StaticString &assign(const StaticString &str,
				size_type pos, size_type count = npos) {
			if (count > (str.m_Length - pos))
				throw RangeError("StaticString copy construct: count > size");

			Traits::copy(m_Buf, str.m_Buf + pos, count);
			Traits::assign(m_Buf + m_Length, s_Capacity - m_Length + 1, 0);
			m_Length = count;

			return *this;
		}

		template<std::input_iterator InputIt>
		constexpr StaticString &assign(InputIt first, InputIt last) {
			m_Length = 0;
			while (first != last) {
				if (m_Length >= s_Capacity)
					throw RangeError("StaticString: range [ first, last ] exceeds capacity");
				Traits::assign(m_Buf[m_Length++], *first);
				++first;
			}

			return *this;
		}

		constexpr StaticString &assign(std::initializer_list<CharT> ilist) {
			return assign(ilist.begin(), ilist.end());
		}

		constexpr CharT &at(size_type pos) {
			if (pos >= m_Length)
				throw RangeError("StaticString::at() pos exceeds size");

			return m_Buf[pos];
		}

		constexpr const CharT &at(size_type pos) const {
			if (pos >= m_Length)
				throw RangeError("StaticString::at() pos exceeds size");

			return m_Buf[pos];
		}

		constexpr CharT &operator[](size_type pos) { return m_Buf[pos]; }
		constexpr const CharT &operator[](size_type pos) const { return m_Buf[pos]; }

		constexpr CharT &font() noexcept { return m_Buf[0]; }
		constexpr const CharT &font() const noexcept { return m_Buf[0]; }
		constexpr CharT &back() noexcept { return m_Buf[m_Length - 1]; }
		constexpr const CharT &back() const noexcept { return m_Buf[m_Length - 1]; }
		constexpr CharT *data() noexcept { return m_Buf; }
		constexpr const CharT *data() const noexcept { return m_Buf; }

		constexpr const CharT *c_str() const noexcept { return m_Buf; }

		constexpr operator std::basic_string_view<CharT>() const noexcept {
			return sv_type{ m_Buf, m_Length };
		}

		constexpr iterator begin() noexcept { return m_Buf; }
		constexpr const_iterator begin() const noexcept { return m_Buf; }
		constexpr const_iterator cbegin() const noexcept { return m_Buf; }

		constexpr iterator end() noexcept { return m_Buf + m_Length; }
		constexpr const_iterator end() const noexcept { return m_Buf + m_Length; }
		constexpr const_iterator cend() const noexcept { return m_Buf + m_Length; }

		constexpr reverse_iterator rbegin() noexcept {
			return reverse_iterator(m_Buf + m_Length);
		}

		constexpr const_reverse_iterator rbegin() const noexcept {
			return const_reverse_iterator(m_Buf + m_Length);
		}

		constexpr const_reverse_iterator crbegin() const noexcept {
			return const_reverse_iterator(m_Buf + m_Length);
		}

		constexpr reverse_iterator rend() noexcept {
			return reverse_iterator(m_Buf);
		}

		constexpr const_reverse_iterator rend() const noexcept {
			return const_reverse_iterator(m_Buf);
		}

		constexpr const_reverse_iterator crend() const noexcept {
			return const_reverse_iterator(m_Buf);
		}

		constexpr bool empty() const noexcept { return m_Length == 0; }
		constexpr size_type size() const noexcept { return m_Length; }
		constexpr size_type length() const noexcept { return m_Length; }
		constexpr size_type capacity() const noexcept { return s_Capacity; }


		constexpr void clear() {
			Traits::assign(m_Buf, 0, m_Length);
			m_Length = 0;
		}

		constexpr StaticString &insert(size_type index, size_type count, CharT ch) {
			if (index > m_Length)
				throw RangeError("StaticString: Cannot insert past end of string");

			if (count == 0)
				return *this;

			if (count > s_Capacity - m_Length)
				throw RangeError("StaticString: Cannot insert, count exceeds capacity");

			if (index < m_Length)
				Traits::move(m_Buf + index + count, m_Buf + index, m_Length - index);

			Traits::assign(m_Buf + index, count, ch);
			m_Length += count;

			return *this;
		}

		constexpr StaticString &insert(size_type index, const CharT *s) {
			return insert(index, s, Traits::length(s));
		}

		constexpr StaticString &insert(size_type index, const CharT *s, size_type count) {
			if (index > m_Length)
				throw RangeError("StaticString: Cannot insert past end of string");

			if (count == 0)
				return *this;

			if (count > s_Capacity - m_Length)
				throw RangeError("StaticString: Cannot insert, count exceeds capacity");

			if (index < m_Length)
				Traits::move(m_Buf + index + count, m_Buf + index, m_Length - index);

			Traits::copy(m_Buf + index, s, count);
			m_Length += count;

			return *this;
		}

		constexpr StaticString &insert(size_type index, const StaticString &str) {
			return insert(index, str, 0);
		}

		constexpr StaticString &insert(size_type index, const StaticString &str,
				size_type s_index, size_type count = npos) {
			if (index > m_Length || s_index > str.m_Length)
				throw RangeError("StaticString: Cannot insert past end of string");

			if (count == 0)
				return *this;

			if (count == npos)
				count = str.m_Length;

			if (count > str.m_Length - s_index)
				count = str.m_Length - s_index;

			if (count > s_Capacity - m_Length)
				throw RangeError("StaticString: Cannot insert, count exceeds capacity");

			Traits::move(m_Buf + index + count, m_Buf + index, m_Length - index);
			Traits::copy(m_Buf + index, str.m_Buf + s_index, count);
			m_Length += count;

			return *this;
		}

		template<typename It>
		requires std::same_as<It, iterator> ||
			std::same_as<It, const_iterator>
		constexpr iterator insert(It pos, CharT ch) {
			if (m_Length >= s_Capacity)
				throw RangeError("StaticString: Cannot insert past end of string");

			size_type index = pos - m_Buf;
			if (index < m_Length)
				Traits::move(m_Buf + index + 1, m_Buf + index, m_Length - index);
			Traits::assign(m_Buf[index], ch);
			m_Length += 1;

			return m_Buf + index + 1;
		}

		template<typename It>
		requires std::same_as<It, iterator> ||
			std::same_as<It, const_iterator>
		constexpr iterator insert(It pos, size_type count, CharT ch) {
			if (count == 0)
				return pos;

			if (count > s_Capacity - m_Length)
				throw RangeError("StaticString: Cannot insert, count exceeds capacity");

			size_type index = pos - m_Buf;
			if (index < m_Length)
				Traits::move(m_Buf + index + count, m_Buf + index, m_Length - index);
			Traits::assign(m_Buf + index, count, ch);
			m_Length += count;

			return m_Buf + index + count;
		}

		template<std::input_iterator InputIt, typename It>
		requires std::same_as<It, iterator> ||
			std::same_as<It, const_iterator>
		constexpr iterator insert(It pos, InputIt first, InputIt last) {
			CharT scratch[Sz + 1];
			size_type inputLength = 0;

			while (first != last) {
				if (inputLength >= s_Capacity - m_Length)
					throw RangeError("StaticString: Cannot insert, count exceeds capacity");

				Traits::assign(scratch[inputLength], *first);
				++inputLength;
				++first;
			}
			if (inputLength == 0)
				return pos;

			size_type index = pos - m_Buf;
			Traits::move(m_Buf + index + inputLength, m_Buf + index, m_Length - index);
			Traits::copy(m_Buf + index, scratch, inputLength);
			m_Length += inputLength;

			return m_Buf + index + inputLength;
		}

		template<typename It>
		requires std::same_as<It, iterator> ||
			std::same_as<It, const_iterator>
		constexpr iterator insert(It pos, std::initializer_list<CharT> ilist) {
			return insert(pos, ilist.begin(), ilist.end());
		}

		template<typename SV>
		requires std::is_convertible_v<const SV &, sv_type> &&
			(!std::is_convertible_v<const SV *, const StaticString *>) &&
			(!std::is_convertible_v<const SV &, const CharT *>)
		constexpr StaticString &insert(size_type index, const SV &t) {
			sv_type sv(t);
			return insert(index, sv.data(), sv.size());
		}

		template<typename SV>
		requires std::is_convertible_v<const SV &, sv_type> &&
			(!std::is_convertible_v<const SV *, const StaticString *>) &&
			(!std::is_convertible_v<const SV &, const CharT *>)
		constexpr StaticString &insert(size_type index, const SV &t,
				size_type t_index, size_type count = npos) {
			sv_type sv = toSV(t);
			return insert(index, sv.substr(t_index, count == npos ? sv.size() : count));
		}

		constexpr StaticString &erase(size_type index = 0, size_type count = npos) {
			if (index > m_Length)
				throw RangeError("StaticString: Cannot insert past end of string");

			if (count == npos)
				count = m_Length;
			count = std::min(count, m_Length - index);

			if (count == 0)
				return *this;

			if (index > 0)
				Traits::move(m_Buf + index, m_Buf + index + count, count);

			m_Length -= count;
			Traits::assign(m_Buf + m_Length, count, 0);

			return *this;
		}

		template<typename It>
		requires std::same_as<It, iterator> ||
			std::same_as<It, const_iterator>
		constexpr iterator erase(It pos) {
			size_type index = pos - m_Buf;
			if (index == m_Length) {
				Traits::assign(m_Buf[--m_Length], 0);
				return m_Buf + m_Length;
			}

			Traits::move(m_Buf + index, m_Buf + index + 1, m_Length - index);
			Traits::assign(m_Buf[--m_Length], 0);

			return m_Buf + index;
		}

		template<typename It>
		requires std::same_as<It, iterator> ||
			std::same_as<It, const_iterator>
		constexpr iterator erase(It first, It last) {
			size_type indexBegin = first - m_Buf, indexEnd = last - m_Buf;
			size_type inputLength = indexEnd - indexBegin;

			Traits::move(m_Buf + first, m_Buf + last, inputLength);
			Traits::assign(m_Buf + m_Length, inputLength, 0);

			return m_Buf + indexBegin;
		}

		constexpr void push_back(CharT ch) {
			if (m_Length >= s_Capacity)
				throw RangeError("StaticString: Cannot append, already at capacity");

			Traits::assign(m_Buf[m_Length++], ch);
		}

		constexpr void pop_back() {
			if (m_Length == 0)
				throw RangeError("StaticString: Cannot pop empty string");

			Traits::assign(m_Buf[--m_Length], 0);
		}

		constexpr StaticString &append(size_type count, CharT ch) {
			if (count > s_Capacity - m_Length)
				throw RangeError("StaticString: Cannot append, already at capacity");

			Traits::assign(m_Buf + m_Length, count, ch);
			m_Length += count;

			return *this;
		}

		constexpr StaticString &append(const CharT *s, size_type count) {
			if (count > s_Capacity - m_Length)
				throw RangeError("StaticString: Cannot append, already at capacity");

			Traits::copy(m_Buf + m_Length, s, count);
			m_Length += count;

			return *this;
		}

		constexpr StaticString &append(const CharT *s) {
			return append(s, Traits::length(s));
		}

		template<typename SV>
		requires std::is_convertible_v<const SV &, sv_type> &&
			(!std::is_convertible_v<const SV *, const StaticString *>) &&
			(!std::is_convertible_v<const SV &, const CharT *>)
		constexpr StaticString &append(const SV &t) {
			sv_type sv = toSV(t);
			return append(sv.data(), sv.size());
		}

		template<typename SV>
		requires std::is_convertible_v<const SV &, sv_type> &&
			(!std::is_convertible_v<const SV *, const StaticString *>) &&
			(!std::is_convertible_v<const SV &, const CharT *>)
		constexpr StaticString &append(const SV &t,
				size_type pos, size_type count = npos) {
			sv_type sv = toSV(t);
			return append(sv.substr(pos, count == npos ? sv.size() : count));
		}

		constexpr StaticString &append(const StaticString &str) {
			if (str.m_Length > s_Capacity - m_Length)
				throw RangeError("StaticString: Cannot append, already at capacity");

			Traits::copy(m_Buf + m_Length, str.m_Buf, str.m_Length);
			m_Length += str.m_Length;

			return *this;
		}

		constexpr StaticString &append(const StaticString &str,
				size_type pos, size_type count = npos) {
			if (pos > str.m_Length)
				throw RangeError("StaticString: Cannot append from past end of string");

			if (count == npos)
				count = str.m_Length;

			count = std::min(str.m_Length - pos, count);

			if (count > s_Capacity - m_Length)
				throw RangeError("StaticString: Cannot append, already at capacity");

			Traits::copy(m_Buf + m_Length, str.m_Buf + pos, count);
			m_Length += count;

			return *this;
		}

		template<std::input_iterator InputIt>
		constexpr StaticString &append(InputIt first, InputIt last) {
			while (first != last) {
				if (m_Length >= s_Capacity)
					throw RangeError("StaticString: Cannot append from past end of string");

				Traits::assign(m_Buf[m_Length++], *first);
				++first;
			}

			return *this;
		}

		constexpr StaticString &append(std::initializer_list<CharT> ilist) {
			return append(ilist.begin(), ilist.end());
		}

		constexpr StaticString &operator+=(const StaticString &str) {
			return append(str);
		}

		constexpr StaticString &operator+=(CharT ch) {
			push_back(ch);
			return *this;
		}

		constexpr StaticString &operator+=(const CharT *s) {
			return append(s);
		}

		constexpr StaticString &operator+=(std::initializer_list<CharT> ilist) {
			return append(ilist.begin(), ilist.end());
		}

		template<typename SV>
		requires std::is_convertible_v<const SV &, sv_type> &&
			(!std::is_convertible_v<const SV *, const StaticString *>) &&
			(!std::is_convertible_v<const SV &, const CharT *>)
		constexpr StaticString &operator+=(const SV &t) {
			return append(t);
		}

		// TODO:
		// constexpr StaticString &replace(size_type pos, size_type count,
		// 		const StaticString &str) {}
		//
		// constexpr StaticString &replace(const_iterator first, const_iterator last,
		// 		const StaticString &str) {}
		//
		// constexpr StaticString &replace(size_type pos, size_type count,
		// 		const StaticString &str,
		// 		size_type pos2, size_type count2 = npos) {}
		//
		// constexpr StaticString &replace(size_type pos, size_type count,
		// 		const CharT *s, size_type count2) {}
		//
		// constexpr StaticString &replace(size_type pos, size_type count,
		// 		const CharT *s) {}
		//
		// constexpr StaticString &replace(const_iterator first, const_iterator last,
		// 		const CharT *s) {}
		//
		// constexpr StaticString &replace(size_type pos, size_type count,
		// 		size_type count2, CharT ch) {}
		//
		// constexpr StaticString &replace(const_iterator first, const_iterator last,
		// 		size_type count2, CharT ch) {}
		//
		// template<typename InputIt>
		// constexpr StaticString &replace(const_iterator first, const_iterator last,
		// 		const_iterator first2, const_iterator last2) {}
		//
		// constexpr StaticString &replace(const_iterator first, const_iterator last,
		// 		std::initializer_list<CharT> ilist) {}
		//
		// template<typename SV>
		// requires std::is_convertible_v<const SV &, sv_type> &&
		// 	(!std::is_convertible_v<const SV *, const StaticString *>) &&
		// 	(!std::is_convertible_v<const SV &, const CharT *>)
		// constexpr StaticString &replace(size_type pos, size_type count,
		// 		const SV &t) {}
		//
		// template<typename SV>
		// requires std::is_convertible_v<const SV &, sv_type> &&
		// 	(!std::is_convertible_v<const SV *, const StaticString *>) &&
		// 	(!std::is_convertible_v<const SV &, const CharT *>)
		// constexpr StaticString &replace(const_iterator first, const_iterator last,
		// 		const SV &t) {}
		//
		// template<typename SV>
		// requires std::is_convertible_v<const SV &, sv_type>
		// constexpr StaticString &replace(size_type pos, size_type count,
		// 		const SV &t,
		// 		size_type pos2, size_type count2 = npos) {}

		constexpr size_type copy(CharT *dst, size_type count, size_type pos = 0) const {
			if (pos > m_Length)
				throw RangeError("StaticString: pos > size");
			if (count == npos)
				count = m_Length;
			count = std::min(m_Length - pos, count);

			Traits::copy(dst, m_Buf + pos, count + 1);

			return count;
		}

		constexpr void swap(StaticString &str) noexcept {
			CharT tmp[Sz + 1];
			size_type thisLength = m_Length;

			Traits::copy(tmp, m_Buf, m_Length);
			Traits::copy(m_Buf, str.m_Buf, str.m_Length);
			Traits::copy(str.m_Buf, tmp, m_Length);

			m_Length = str.length();
			str.m_Length = thisLength;
		}

		constexpr std::basic_string<CharT> string() const {
			return std::string(m_Buf, m_Length);
		}

		constexpr sv_type view() const noexcept {
			return sv_type(m_Buf, m_Length);
		}

	private:
		struct sv_wrapper {
			constexpr explicit sv_wrapper(sv_type sv) : sv(sv) {}
			sv_type sv;
		};

		constexpr explicit StaticString(sv_wrapper svw)
		 : StaticString(svw.sv.data(), svw.sv.size()) {}

		static constexpr sv_type toSV(sv_type s) { return s; }

	private:
		CharT m_Buf[Sz + 1];
		size_type m_Length = 0;

		static constexpr size_type s_Capacity = Sz;
	};

	template<std::size_t Sz, typename CharT, typename Traits>
	constexpr auto format_as(const StaticString<Sz, CharT, Traits> &str) noexcept {
		return str.view();
	}
}

#endif

