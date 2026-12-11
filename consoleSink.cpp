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

#include <cee/log/sinks/consoleSink.h>

#include <cee/core/except.h>

namespace cee::log::sinks {
	constexpr std::string_view  ANSI_COLOR_RESET = "\033[m";
	constexpr std::string_view  ANSI_COLOR_WHITE = "\033[37m";
	constexpr std::string_view  ANSI_COLOR_CYAN = "\033[36m";
	constexpr std::string_view  ANSI_COLOR_GREEN = "\033[32m";
	constexpr std::string_view  ANSI_COLOR_YELLOW = "\033[33m";
	constexpr std::string_view  ANSI_COLOR_RED = "\033[31m";
	constexpr std::string_view  ANSI_COLOR_BOLD_ON_RED = "\033[1m\033[41m";

	template<typename Mutex>
	ConsoleSink<Mutex>::ConsoleSink(FILE *file)
	 : m_OutputFile(file) {
	}

	template<typename Mutex>
	ConsoleSink<Mutex>::ConsoleSink(FILE *file, Level level)
	 : details::BaseSink<Mutex>(level), m_OutputFile(file) {
	}

	template<typename Mutex>
	ConsoleSink<Mutex>::ConsoleSink(FILE *file, const std::string &pattern)
	 : details::BaseSink<Mutex>(pattern), m_OutputFile(file) {
	}

	template<typename Mutex>
	ConsoleSink<Mutex>::ConsoleSink(FILE *file, Level level, const std::string &pattern)
	 : details::BaseSink<Mutex>(level, pattern), m_OutputFile(file) {
	}

	template<typename Mutex>
	void ConsoleSink<Mutex>::SinkMessage(const MessageView &msg) {
		using namespace std::string_view_literals;
		constexpr auto endl = "\n"sv;

		FormatterBuffer buf;
		this->m_Formatter.Format(msg, buf);
		buf.append(endl.data(), endl.data() + endl.size());

		int64_t result = core::details::SafeWrite(m_OutputFile, buf.data(), buf.size());
		if (result < 0) {
			throw SinkSystemError("Failed to write message (io error)", msg, -result);
		} else if (result != static_cast<int64_t>(buf.size())) {
			throw SinkError("Failed to write message (incomplete write)", msg);
		}
	}

	template<typename Mutex>
	void ConsoleSink<Mutex>::InternalFlush() {
		::fflush(m_OutputFile);
	}

	template<typename Mutex>
	ColorConsoleSink<Mutex>::ColorConsoleSink(FILE *file)
	 : details::BaseSink<Mutex>(), m_OutputFile(file) {
	}

	template<typename Mutex>
	ColorConsoleSink<Mutex>::ColorConsoleSink(FILE *file, Level level)
	 : details::BaseSink<Mutex>(level), m_OutputFile(file) {
	}

	template<typename Mutex>
	ColorConsoleSink<Mutex>::ColorConsoleSink(FILE *file, const std::string &pattern)
	 : details::BaseSink<Mutex>(pattern), m_OutputFile(file) {
	}

	template<typename Mutex>
	ColorConsoleSink<Mutex>::ColorConsoleSink(FILE *file, Level level, const std::string &pattern)
	 : details::BaseSink<Mutex>(level, pattern), m_OutputFile(file) {
	}

	template<typename Mutex>
	void ColorConsoleSink<Mutex>::SinkMessage(const MessageView &msg) {
		using namespace std::string_view_literals;
		constexpr auto endl = "\n"sv;

		const std::string_view *color;
		switch (msg.level) {
		case Level::Trace:
			color = &ANSI_COLOR_WHITE;
			break;

		case Level::Debug:
			color = &ANSI_COLOR_CYAN;
			break;

		case Level::Info:
			color = &ANSI_COLOR_GREEN;
			break;

		case Level::Warning:
			color = &ANSI_COLOR_YELLOW;
			break;

		case Level::Error:
			color = &ANSI_COLOR_RED;
			break;

		case Level::Critical:
			color = &ANSI_COLOR_BOLD_ON_RED;
			break;

		default:
			throw SinkError("Invalid log level", msg);
		}

		FormatterBuffer buf;
		buf.append(color->data(), color->data() + color->size());
		this->m_Formatter.Format(msg, buf);
		buf.append(ANSI_COLOR_RESET.data(), ANSI_COLOR_RESET.data() + ANSI_COLOR_RESET.size());
		buf.append(endl.data(), endl.data() + endl.size());

		int64_t result = core::details::SafeWrite(m_OutputFile, buf.data(), buf.size());
		if (result < 0) {
			throw SinkSystemError("Failed to write message (io error)", msg, -result);
		} else if (result != static_cast<int64_t>(buf.size())) {
			throw SinkError("Failed to write message (incomplete write)", msg);
		}
	}

	template<typename Mutex>
	void ColorConsoleSink<Mutex>::InternalFlush() {
		::fflush(m_OutputFile);
	}

	template class ConsoleSink<NullMutex>;
	template class ConsoleSink<std::mutex>;
	template class ColorConsoleSink<NullMutex>;
	template class ColorConsoleSink<std::mutex>;
}

