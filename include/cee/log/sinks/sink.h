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

#ifndef CEE_LOG_SINK_H_
#define CEE_LOG_SINK_H_

#include <cee/log/types.h>

#include <initializer_list>
#include <memory>

namespace cee::log {
	namespace sinks {
		class Sink {
		public:
			Sink() noexcept = default;
			explicit Sink(enum Level level) noexcept;
			virtual ~Sink() = default;

			virtual void Log(const MessageView &msg) = 0;
			virtual void Flush() = 0;
			virtual void SetPattern(const std::string &pattern) = 0;

			void SetLevel(enum Level level);
			void SetFlushLevel(enum Level level);
			enum Level Level() const;
			enum Level FlushLevel() const;

			bool ShouldLog(enum Level msg_level) const;
			bool ShouldFlush(enum Level msg_level) const;

		private:
			details::AtomicLevel m_Level{ details::ToAtomicLevel(Level::Info) };
			details::AtomicLevel m_FlushLevel{ details::ToAtomicLevel(Level::Trace) };
		};
	}

	using SinkRef = std::shared_ptr<sinks::Sink>;
	using SinkIList = std::initializer_list<SinkRef>;

	template<typename T, typename ...Args>
	requires std::derived_from<T, sinks::Sink>
	inline SinkRef CreateSink(Args &&...args) {
		return SinkRef(new T(std::forward<Args>(args)...));
	}
}

#endif

