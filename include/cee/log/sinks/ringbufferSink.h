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

#ifndef CEE_LOG_SINKS_RINGBUFFER_H_
#define CEE_LOG_SINKS_RINGBUFFER_H_

#include <cee/log/sinks/baseSink.h>

#include <cee/core/ringbuffer.h>
#include <cee/log/formatter.h>

#include <unistd.h>

namespace cee::log::sinks {
	template<typename Mutex, std::size_t N>
	class RingBufferSink : public details::BaseSink<Mutex> {
	public:
		RingBufferSink()
		{ }

		RingBufferSink(Level level)
		 : details::BaseSink<Mutex>(level)
		{ }

		RingBufferSink(const std::string &pattern)
		 : details::BaseSink<Mutex>(pattern)
		{ }

		RingBufferSink(Level level, const std::string &pattern)
		 : details::BaseSink<Mutex>(level, pattern)
		{ }

		virtual ~RingBufferSink()
		{ }

		const Message& Peek(std::size_t n = 0) const { return m_Output.PeekAhead(n); }
		Message Pop() { return m_Output.Dequeue(); }

		bool Empty() const noexcept { return m_Output.Empty(); }
		bool Full() const noexcept { return m_Output.Full(); }
		std::size_t Size() const noexcept { return m_Output.Size(); }
		std::size_t Capacity() const noexcept { return m_Output.Capacity(); }

	protected:
		virtual void SinkMessage(const MessageView &msg) override {
			if (m_Output.Full())
				throw SinkError("Failed to enqueue message (queue full)", msg);
			m_Output.EnqueueNew(msg);
		}

		virtual void InternalFlush() override {
		}

	private:
		RingBuffer<Message, N> m_Output;
	};
}

#endif

