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

#ifndef CEE_LOG_SINKS_CALLBACK_H_
#define CEE_LOG_SINKS_CALLBACK_H_

#include <cee/log/sinks/baseSink.h>

#include <cee/log/formatter.h>

#include <functional>

namespace cee::log::sinks {
	using SinkCallbackFn = std::function<void(const MessageView &)>;

	template<typename Mutex>
	class CallbackSink : public details::BaseSink<Mutex> {
	public:
		CallbackSink(SinkCallbackFn callback)
		 : m_Callback(callback)
		{ }

		CallbackSink(SinkCallbackFn callback, Level level)
		 : details::BaseSink<Mutex>(level), m_Callback(callback)
		{ }

		virtual ~CallbackSink() = default;

	protected:
		virtual void SinkMessage(const MessageView &msg) override { m_Callback(msg); }
		virtual void InternalFlush() override {}

	private:
		SinkCallbackFn m_Callback;
	};
}

#endif

