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

#include <cee/log/log.h>

namespace cee::log {
	Logger::Logger(std::string name, DispatcherRef dispatcher) noexcept
	 : m_Name(std::move(name)),
	   m_Dispatcher(dispatcher)
	{ }

	Logger::Logger(Logger &&other) noexcept
	 : m_Name(std::move(other.m_Name)),
	   m_Dispatcher(std::move(other.m_Dispatcher)),
	   m_Level(other.m_Level.load(std::memory_order_relaxed)),
	   m_FlushLevel(other.m_FlushLevel.load(std::memory_order_relaxed))
	{ }

	Logger &Logger::operator=(Logger &&other) noexcept {
		Logger{ std::move(other) }.Swap(*this);
		return *this;
	}

	void Logger::Swap(Logger &other) noexcept {
		m_Name.swap(other.m_Name);
		m_Dispatcher.swap(other.m_Dispatcher);
		details::AtomicLevel::value_type tmp;
		tmp = m_Level.exchange(other.m_Level, std::memory_order_relaxed);
		other.m_Level.store(tmp, std::memory_order_relaxed);
		tmp = m_FlushLevel.exchange(other.m_FlushLevel, std::memory_order_relaxed);
		other.m_FlushLevel.store(tmp, std::memory_order_relaxed);
	}

	void Logger::LogSV(SourceLocation loc, enum Level level, StringView msg) {
		MessageView msgInfo{ level, m_Name, msg, loc };
		m_Dispatcher->Log(msgInfo);
	}
}

