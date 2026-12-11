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

#ifndef CEE_LOG_TYPES_H_
#define CEE_LOG_TYPES_H_

#include <cee/core/config.h>
#include <cee/core/except.h>
#include <cee/core/util.h>
#include <cee/log/level.h>

#include <fmt/format.h>

#include <chrono>

#if CEE_LOG_USE_SRC_LOCATION
#include <source_location>
#define CEE_SOURCE_LOCATION { std::source_location::current() }
#else
#define CEE_SOURCE_LOCATION { }
#endif

namespace cee::log {
	template<typename ...Args>
	using FormatString = fmt::format_string<Args...>;
	using FormatterBuffer = fmt::basic_memory_buffer<char, 0x100>;
	using StringView = fmt::string_view;

	using LogClock = std::chrono::system_clock;

	struct NullMutex {
		void lock() const { }
		bool try_lock() const { return true; }
		void unlock() const { }
	};

	struct SourceLocation {
		constexpr SourceLocation()
		 : fileName("!!UnknownFile!!"), lineNo(0), funcName("!!UnknownFunc!!")
		{ }

		constexpr SourceLocation(const char *file, int line, const char *func)
		 : fileName(file), lineNo(line), funcName(func)
		{ }

#if CEE_LOG_USE_SRC_LOCATION
		constexpr SourceLocation(const std::source_location &loc)
		 : fileName(loc.file_name()), lineNo(loc.line()), funcName(loc.function_name())
		{ }
#endif

		const char *fileName;
		int lineNo;
		const char *funcName;
	};

	struct MessageView;

	struct Message {
		constexpr Message() = default;
		Message(const Message &) = default;
		Message(Message &&) = default;
		Message &operator=(const Message &) = default;
		Message &operator=(Message &&) = default;

		Message(const MessageView &view);
		Message &operator=(const MessageView &view);

		Message(const SourceLocation &loc, LogClock::time_point msgTime, Level msgLevel,
				fmt::string_view logger, fmt::string_view msg)
		 : logger(logger.data(), logger.size()), level(msgLevel), time(msgTime),
		   threadID(core::ThreadID()), sourceLoc(loc), message(msg.data(), msg.size())
		{ }

		Message(Level msgLevel, fmt::string_view logger,
				fmt::string_view msg, const SourceLocation &loc)
		 : Message(loc, LogClock::now(), msgLevel, logger, msg)
		{ }

		std::string logger;
		Level level{ Level::Disabled };
		LogClock::time_point time;
		std::size_t threadID{ 0 };
		SourceLocation sourceLoc;
		std::string message;	
	};

	struct MessageView {
		constexpr MessageView() = default;
		MessageView(const MessageView &) = default;
		MessageView(MessageView &&) = default;
		MessageView &operator=(const MessageView &) = default;
		MessageView &operator=(MessageView &&) = default;

		MessageView(const Message &view);
		MessageView &operator=(const Message &view);

		MessageView(const SourceLocation &loc, LogClock::time_point msgTime, Level msgLevel,
				fmt::string_view logger, fmt::string_view msg)
		 : logger(logger), level(msgLevel), time(msgTime),
		   threadID(core::ThreadID()), sourceLoc(loc), message(msg) {
		}

		MessageView(Level msgLevel, fmt::string_view logger,
				fmt::string_view msg, const SourceLocation &loc)
		 : MessageView(loc, LogClock::now(), msgLevel, logger, msg) {
		}

		fmt::string_view logger;
		Level level{ Level::Disabled };
		LogClock::time_point time;
		std::size_t threadID{ 0 };
		SourceLocation sourceLoc;
		fmt::string_view message;	
	};

	inline Message::Message(const MessageView &view)
	 : logger(view.logger.data(), view.logger.size()), level(view.level),
	   time(view.time), threadID(view.threadID), sourceLoc(view.sourceLoc),
	   message(view.message.data(), view.message.size()) {
	}

	inline Message &Message::operator=(const MessageView &view) {
		logger = std::string(view.logger.data(), view.logger.size());
		level = view.level;
		time = view.time;
		threadID = view.threadID;
		sourceLoc = view.sourceLoc;
		message = std::string(view.message.data(), view.message.size());

		return *this;
	}

	inline MessageView::MessageView(const Message &msg)
	 : logger(msg.logger.data(), msg.logger.size()), level(msg.level),
	   time(msg.time), threadID(msg.threadID), sourceLoc(msg.sourceLoc),
	   message(msg.message.data(), msg.message.size()) {
	}

	inline MessageView &MessageView::operator=(const Message &msg) {
		logger = fmt::string_view(msg.logger.data(), msg.logger.size());
		level = msg.level;
		time = msg.time;
		threadID = msg.threadID;
		sourceLoc = msg.sourceLoc;
		message = fmt::string_view(msg.message.data(), msg.message.size());

		return *this;
	}

	class LogError : public core::Error {
	public:
		explicit LogError(const std::string &what) : Error(what) {}
		explicit LogError(const char *what) : Error(what) {}
		LogError(const LogError &other) = default;
		LogError &operator=(const LogError &other) = default;
	};

	class SystemError : public core::SystemError {
	public:
		explicit SystemError(const std::string &what, int err = -1) : core::SystemError(what, err) {}
		explicit SystemError(const char *what, int err = -1) : core::SystemError(what, err) {}
		SystemError(const SystemError &other) = default;
		SystemError &operator=(const SystemError &other) = default;
	};

	class SinkError : public LogError {
	public:
		explicit SinkError(const std::string &what, const MessageView &msg)
		 : LogError(what), m_Message(msg)
		{ }

		explicit SinkError(const char *what, const MessageView &msg)
		 : LogError(what), m_Message(msg)
		{ }

		SinkError(const SinkError &other) = default;

		const MessageView &GetMessage() const { return m_Message; }

	protected:
		const MessageView &m_Message;
	};

	class SinkSystemError : public SystemError {
	public:
		explicit SinkSystemError(const std::string &what, const MessageView &msg, int err = -1)
		 : SystemError(what, err), m_Message(msg)
		{ }

		explicit SinkSystemError(const char *what, const MessageView &msg, int err = -1)
		 : SystemError(what, err), m_Message(msg)
		{ }

		SinkSystemError(const SinkSystemError &other) = default;

		const MessageView &GetMessage() const { return m_Message; }

	protected:
		const MessageView &m_Message;
	};
}

#endif

