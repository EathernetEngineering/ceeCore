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

#ifndef CEE_LOG_H_
#define CEE_LOG_H_

#include <cee/log/dispatch.h>
#include <cee/log/sinks/sink.h>

namespace cee::log {
	class Logger {
	public:
		Logger(std::string name, DispatcherRef dispatcher) noexcept;
		Logger(std::string name, SinkRef sink)
		 : Logger(std::move(name), CreateDispatcher(sink))
		{ }

		template<typename It>
		Logger(std::string name, It begin, It end)
		 : Logger(std::move(name), CreateDispatcher(begin, end))
		{ }

		Logger(std::string name, SinkIList sinks)
		 : Logger(std::move(name), CreateDispatcher(sinks))
		{ }

		Logger(Logger &&other) noexcept;
		Logger& operator=(Logger &&other) noexcept;
		~Logger() = default;

		Logger(const Logger &other) = delete;
		Logger& operator=(const Logger &other) = delete;

		void SetName(std::string newName) noexcept { m_Name = std::move(newName); }
		StringView Name() const noexcept { return m_Name; }

		void SetDispatcher(DispatcherRef dispatcher) noexcept { m_Dispatcher = dispatcher; }
		DispatcherRef GetDispatcher() const noexcept { return m_Dispatcher; }

		void SetLevel(enum Level level) noexcept {
			m_Level.store(details::ToAtomicLevel(level), std::memory_order_relaxed);
		}

		enum Level Level() const noexcept {
			return details::ToLevel(m_Level.load(std::memory_order_relaxed));
		}

		void SetFlushLevel(enum Level level) noexcept {
			m_FlushLevel.store(details::ToAtomicLevel(level), std::memory_order_relaxed);
		}

		enum Level FlushLevel() const noexcept {
			return details::ToLevel(m_FlushLevel.load(std::memory_order_relaxed));
		}

		void AddSink(SinkRef sink) { m_Dispatcher->AddSink(sink); }
		void RemoveSink(SinkRef sink) { m_Dispatcher->RemoveSink(sink); }

		template<typename T>
		requires std::is_convertible_v<const T &, StringView>
		void Log(SourceLocation loc, enum Level level, const T &msg) {
			if (details::ToAtomicLevel(level) >= m_Level) {
				LogSV(loc, level, msg);
				if (details::ToAtomicLevel(level) >= m_FlushLevel)
					m_Dispatcher->Flush();
			}
		}

		template<typename ...Args>
		void Log(SourceLocation loc, enum Level level, FormatString<Args...> fmt, Args &&...args) {
			if (details::ToAtomicLevel(level) >= m_Level) {
				LogFormat(loc, level, fmt, std::forward<Args>(args)...);
				if (details::ToAtomicLevel(level) >= m_FlushLevel)
					m_Dispatcher->Flush();
			}
		}

		template<typename T>
		void Trace(const T &msg) {
			Log({}, Level::Trace, msg);
		}

		template<typename T>
		void Debug(const T &msg) {
			Log({}, Level::Debug, msg);
		}

		template<typename T>
		void Info(const T &msg) {
			Log({}, Level::Info, msg);
		}

		template<typename T>
		void Warning(const T &msg) {
			Log({}, Level::Warning, msg);
		}

		template<typename T>
		void Error(const T &msg) {
			Log({}, Level::Error, msg);
		}

		template<typename T>
		void Critical(const T &msg) {
			Log({}, Level::Critical, msg);
		}

		template<typename T>
		void Trace(SourceLocation loc, const T &msg) {
			Log(loc, Level::Trace, msg);
		}

		template<typename T>
		void Debug(SourceLocation loc, const T &msg) {
			Log(loc, Level::Debug, msg);
		}

		template<typename T>
		void Info(SourceLocation loc, const T &msg) {
			Log(loc, Level::Info, msg);
		}

		template<typename T>
		void Warning(SourceLocation loc, const T &msg) {
			Log(loc, Level::Warning, msg);
		}

		template<typename T>
		void Error(SourceLocation loc, const T &msg) {
			Log(loc, Level::Error, msg);
		}

		template<typename T>
		void Critical(SourceLocation loc, const T &msg) {
			Log(loc, Level::Critical, msg);
		}

		template<typename ...Args>
		void Trace(FormatString<Args...> fmt, Args &&...args) {
			Log({}, Level::Trace, fmt, std::forward<Args>(args)...);
		}

		template<typename ...Args>
		void Debug(FormatString<Args...> fmt, Args &&...args) {
			Log({}, Level::Debug, fmt, std::forward<Args>(args)...);
		}

		template<typename ...Args>
		void Info(FormatString<Args...> fmt, Args &&...args) {
			Log({}, Level::Info, fmt, std::forward<Args>(args)...);
		}

		template<typename ...Args>
		void Warning(FormatString<Args...> fmt, Args &&...args) {
			Log({}, Level::Warning, fmt, std::forward<Args>(args)...);
		}

		template<typename ...Args>
		void Error(FormatString<Args...> fmt, Args &&...args) {
			Log({}, Level::Error, fmt, std::forward<Args>(args)...);
		}

		template<typename ...Args>
		void Critical(FormatString<Args...> fmt, Args &&...args) {
			Log({}, Level::Critical, fmt, std::forward<Args>(args)...);
		}

		template<typename ...Args>
		void Trace(SourceLocation loc, FormatString<Args...> fmt, Args &&...args) {
			Log(loc, Level::Trace, fmt, std::forward<Args>(args)...);
		}

		template<typename ...Args>
		void Debug(SourceLocation loc, FormatString<Args...> fmt, Args &&...args) {
			Log(loc, Level::Debug, fmt, std::forward<Args>(args)...);
		}

		template<typename ...Args>
		void Info(SourceLocation loc, FormatString<Args...> fmt, Args &&...args) {
			Log(loc, Level::Info, fmt, std::forward<Args>(args)...);
		}

		template<typename ...Args>
		void Warning(SourceLocation loc, FormatString<Args...> fmt, Args &&...args) {
			Log(loc, Level::Warning, fmt, std::forward<Args>(args)...);
		}

		template<typename ...Args>
		void Error(SourceLocation loc, FormatString<Args...> fmt, Args &&...args) {
			Log(loc, Level::Error, fmt, std::forward<Args>(args)...);
		}

		template<typename ...Args>
		void Critical(SourceLocation loc, FormatString<Args...> fmt, Args &&...args) {
			Log(loc, Level::Critical, fmt, std::forward<Args>(args)...);
		}

		void Swap(Logger &other) noexcept;

	private:
		template<typename ...Args>
		void LogFormat(SourceLocation loc, enum Level level, FormatString<Args...> fmt, Args &&...args) {
			FormatterBuffer buf;
			fmt::format_to(std::back_inserter(buf), fmt, std::forward<Args>(args)...);
			LogSV(loc, level, StringView{ buf.data(), buf.size() });
		}
		void LogSV(SourceLocation loc, enum Level level, StringView msg);

	private:
		std::string m_Name;
		DispatcherRef m_Dispatcher;

		details::AtomicLevel m_Level{ details::ToAtomicLevel(Level::Info) };
		details::AtomicLevel m_FlushLevel{ details::ToAtomicLevel(Level::Trace) };
	};

	inline void swap(Logger &lhs, Logger &rhs) noexcept {
		lhs.Swap(rhs);
	}

	using LoggerRef = std::shared_ptr<Logger>;
}

#endif

