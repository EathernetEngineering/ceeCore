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

#include <cee/log/sinks/baseSink.h>

namespace cee::log::sinks::details {
	template<typename Mutex>
	requires std::same_as<Mutex, std::mutex> ||
		std::same_as<Mutex, NullMutex>
	BaseSink<Mutex>::BaseSink()
	 : m_Formatter("%l %n %v") {
	};

	template<typename Mutex>
	requires std::same_as<Mutex, std::mutex> ||
		std::same_as<Mutex, NullMutex>
	BaseSink<Mutex>::BaseSink(const std::string &pattern)
	 : m_Formatter(pattern) {
	};

	template<typename Mutex>
	requires std::same_as<Mutex, std::mutex> ||
		std::same_as<Mutex, NullMutex>
	BaseSink<Mutex>::BaseSink(enum Level level)
	 : Sink(level), m_Formatter("%l %n %v") {
	};

	template<typename Mutex>
	requires std::same_as<Mutex, std::mutex> ||
		std::same_as<Mutex, NullMutex>
	BaseSink<Mutex>::BaseSink(enum Level level, const std::string &pattern)
	 : Sink(level), m_Formatter(pattern) {
	};

	template<typename Mutex>
	requires std::same_as<Mutex, std::mutex> ||
		std::same_as<Mutex, NullMutex>
	void BaseSink<Mutex>::Log(const MessageView &msg) {
		auto lock = std::unique_lock(m_Mutex);
		if (ShouldLog(msg.level))
			SinkMessage(msg);
		else
			return;

		if (ShouldFlush(msg.level))
			InternalFlush();
	}

	template<typename Mutex>
	requires std::same_as<Mutex, std::mutex> ||
		std::same_as<Mutex, NullMutex>
	void BaseSink<Mutex>::Flush() {
		auto lock = std::unique_lock(m_Mutex);
		InternalFlush();
	}

	template<typename Mutex>
	requires std::same_as<Mutex, std::mutex> ||
		std::same_as<Mutex, NullMutex>
	void BaseSink<Mutex>::SetPattern(const std::string &pattern) {
		auto lock = std::unique_lock(m_Mutex);
		InternalSetPattern(pattern);
	}

	template<typename Mutex>
	requires std::same_as<Mutex, std::mutex> ||
		std::same_as<Mutex, NullMutex>
	void BaseSink<Mutex>::InternalSetPattern(const std::string &pattern) {
		m_Formatter.SetPattern(pattern);
	}

	template class BaseSink<NullMutex>;
	template class BaseSink<std::mutex>;
}

