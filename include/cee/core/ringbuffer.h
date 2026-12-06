/*
 * ceeCore
 * Copyright (C) 2025 2026 Chloe Eather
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

#ifndef CEE_CORE_RINGBUFFER_H_
#define CEE_CORE_RINGBUFFER_H_

#include <cee/core/except.h>
#include <cee/core/util.h>

#include <utility>
#include <memory>

namespace cee {
	template<typename T, std::size_t N>
	class RingBuffer {
		static_assert(N > 0, "Size of ring buffer must be non-zero");
	public:
		RingBuffer()
		 : m_ReadOffset(0), m_WriteOffset(0), m_Size(0) {
			m_Buffer = reinterpret_cast<T *>(calloc(N, sizeof(T)));
			if (!m_Buffer)
				throw core::SystemError("RingBuffer::RingBuffer(): Failed to allocate memory");
		}

		RingBuffer(const RingBuffer &other)
		requires std::copy_constructible<T>
		: m_ReadOffset(0), m_WriteOffset(0), m_Size(0) {
			m_Buffer = reinterpret_cast<T *>(calloc(N, sizeof(T)));
			if (!m_Buffer)
				throw core::SystemError("RingBuffer::RingBuffer(): Failed to allocate memory");

			for (size_t i = 0; i < other.Size(); ++i) {
				std::construct_at(m_Buffer + i, other.PeekAhead(i));
				++m_WriteOffset;
				++m_Size;
			}
		}

		RingBuffer(RingBuffer &&other) noexcept
		 : m_Buffer(std::exchange(other.m_Buffer, nullptr)),
			m_Size(std::exchange(other.m_Size, 0)),
			m_ReadOffset(std::exchange(other.m_ReadOffset, 0)),
			m_WriteOffset(std::exchange(other.m_WriteOffset, 0)) {
		}

		~RingBuffer() noexcept(std::is_nothrow_destructible_v<T>) {
			std::destroy_n(m_Buffer + m_ReadOffset, m_Size);
			if (m_Buffer)
				free(m_Buffer);
		}

		RingBuffer &operator=(const RingBuffer &other)
		requires std::copyable<T> {
			if (this == &other)
				return *this;

			RingBuffer{other}.Swap(*this);

			return *this;
		}

		RingBuffer &operator=(RingBuffer &&other) noexcept(std::is_nothrow_destructible_v<T>) {
			if (this == &other)
				return *this;

			std::destroy_n(m_Buffer + m_ReadOffset, m_Size);
			free(m_Buffer);

			m_Buffer = std::exchange(other.m_Buffer, nullptr);
			m_Size = std::exchange(other.m_Buffer, 0);
			m_ReadOffset = std::exchange(other.m_ReadOffset, 0);
			m_WriteOffset = std::exchange(other.m_WriteOffset, 0);

			return *this;
		}

		bool Empty() const noexcept { return m_Size == 0; }
		bool Full() const noexcept { return m_Size == N; }
		std::size_t Size() const noexcept { return m_Size; }
		std::size_t Capacity() const noexcept { return N; }

		void Clear() noexcept(std::is_nothrow_destructible_v<T>) {
			if (Empty())
				return;

			std::size_t off = m_ReadOffset;
			std::size_t n = m_Size;
			m_Size = 0;
			m_ReadOffset = 0;
			m_WriteOffset = 0;
			std::destroy_n(m_Buffer + off, n);
		}

		template<typename ...Args>
		T &EnqueueNew(Args &&...args) {
			if (Full())
				throw core::UsageError("RingBuffer::EnqueueNew(): Buffer full");

			T *result = std::construct_at(m_Buffer + m_WriteOffset, std::forward<Args>(args)...);
			m_WriteOffset = (m_WriteOffset + 1) % N;
			++m_Size;

			return *result;
		}

		T &Enqueue(const T &val)
		requires std::copy_constructible<T> {
			if (Full())
				throw core::UsageError("RingBuffer::Enqueue(): Buffer full");

			T *result = std::construct_at(m_Buffer + m_WriteOffset, val);
			m_WriteOffset = (m_WriteOffset + 1) % N;
			++m_Size;

			return *result;
		}

		T &Enqueue(T &&val)
		requires std::move_constructible<T> {
			if (Full())
				throw core::UsageError("RingBuffer::Enqueue(): Buffer full");

			T *result = std::construct_at(m_Buffer + m_WriteOffset, std::move(val));
			m_WriteOffset = (m_WriteOffset + 1) % N;
			++m_Size;

			return *result;
		}

		CEE_NODISCARD T Dequeue() {
			if (Empty())
				throw core::UsageError("RingBuffer::Dequeue(): Buffer empty");

			std::size_t offset = m_ReadOffset;
			T result(std::move_if_noexcept(m_Buffer[offset]));

			m_ReadOffset = (offset + 1) % N;
			--m_Size;

			std::destroy_at(m_Buffer + offset);

			return result;
		}

		CEE_NODISCARD const T &Peek() const {
			if (Empty())
				throw core::UsageError("RingBuffer::Peek(): Buffer empty");

			return m_Buffer[m_ReadOffset];
		}

		CEE_NODISCARD const T &PeekAhead(std::size_t n) const {
			if (Empty())
				throw core::UsageError("RingBuffer::Peek(): Buffer empty");
			if (n >= Size())
				throw core::RangeError("RingBuffer::PeekAhead(n): Buffer does not contain n elements");

			return m_Buffer[(m_ReadOffset + n) % N];
		}

		void Swap(RingBuffer &other) noexcept {
			std::swap(m_Buffer, other.m_Buffer);
			std::swap(m_ReadOffset, other.m_ReadOffset);
			std::swap(m_WriteOffset, other.m_WriteOffset);
			std::swap(m_Size, other.m_Size);
		}

	private:
		T *m_Buffer;
		std::size_t m_ReadOffset;
		std::size_t m_WriteOffset;
		std::size_t m_Size;
	};
}

#endif

