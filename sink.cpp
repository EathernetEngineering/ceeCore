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

#include <cee/log/sinks/sink.h>

namespace cee::log::sinks {
		Sink::Sink(enum Level level) noexcept
		 : m_Level(details::ToAtomicLevel(level)) { }

		void Sink::SetLevel(enum Level level) {
			m_Level.store(details::ToAtomicLevel(level),
				std::memory_order_relaxed);
		}

		void Sink::SetFlushLevel(enum Level level) {
			m_FlushLevel.store(details::ToAtomicLevel(level),
				std::memory_order_relaxed);
		}

		Level Sink::Level() const {
			return details::ToLevel(m_Level.load(std::memory_order_relaxed));
		}

		Level Sink::FlushLevel() const {
			return details::ToLevel(m_FlushLevel.load(std::memory_order_relaxed));
		}

		bool Sink::ShouldLog(enum Level msg_level) const {
			return details::ToAtomicLevel(msg_level) >= m_Level.load(std::memory_order_relaxed);
		}

		bool Sink::ShouldFlush(enum Level msg_level) const {
			return details::ToAtomicLevel(msg_level) >= m_FlushLevel.load(std::memory_order_relaxed);
		}
}

