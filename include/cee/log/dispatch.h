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

#ifndef CEE_LOG_DISPATCH_H_
#define CEE_LOG_DISPATCH_H_

#include <cee/log/sinks/baseSink.h>

#include <algorithm>
#include <mutex>

namespace cee::log {
	class Dispatcher {
	public:
		Dispatcher() = default;
		~Dispatcher() = default;

		template<typename It>
		Dispatcher(It begin, It end)
		 : m_Sinks(begin, end)
		{ }

		Dispatcher(SinkIList sinks)
		 : m_Sinks(sinks.begin(), sinks.end())
		{ }

		Dispatcher(SinkRef sink)
		 : Dispatcher({ std::move(sink) })
		{ }

		Dispatcher(const Dispatcher &other) = delete;
		Dispatcher &operator=(const Dispatcher &other) = delete;
		Dispatcher(Dispatcher &&other) = delete;
		Dispatcher &operator=(Dispatcher &&other) = delete;

		void AddSink(SinkRef sink) {
			std::lock_guard lock(m_Mutex);
			m_Sinks.emplace_back(sink);
		}

		void RemoveSink(SinkRef sink) {
			std::lock_guard lock(m_Mutex);
			auto it = std::find(m_Sinks.begin(), m_Sinks.end(), sink);
			if (it != m_Sinks.end())
				m_Sinks.erase(it);
		}

		void Log(const MessageView &msg) {
			std::lock_guard lock(m_Mutex);
			for (auto &sink : m_Sinks) {
				sink->Log(msg);
			}
		}

		void Flush() {
			std::lock_guard lock(m_Mutex);
			for (auto &sink : m_Sinks) {
				sink->Flush();
			}
		}

	private:
		std::mutex m_Mutex;
		std::vector<SinkRef> m_Sinks;
	};

	using DispatcherRef = std::shared_ptr<Dispatcher>;

	template<typename ...Args>
	inline DispatcherRef CreateDispatcher(Args &&...args) {
		return DispatcherRef(new Dispatcher(std::forward<Args>(args)...));
	}
}

#endif

