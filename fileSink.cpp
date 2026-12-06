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

#include <cee/log/sinks/fileSink.h>

#include <filesystem>

namespace cee::log::sinks {
	template<typename Mutex>
	FileSink<Mutex>::FileSink(const std::string &filename) {
		OpenFile(filename);
	}

	template<typename Mutex>
	FileSink<Mutex>::FileSink(const std::string &filename, Level level)
	 : details::BaseSink<Mutex>(level) {
		OpenFile(filename);
	}

	template<typename Mutex>
	FileSink<Mutex>::FileSink(const std::string &filename, const std::string &pattern)
	 : details::BaseSink<Mutex>(pattern) {
		OpenFile(filename);
	}

	template<typename Mutex>
	FileSink<Mutex>::FileSink(const std::string &filename, Level level, const std::string &pattern)
	 : details::BaseSink<Mutex>(level, pattern) {
		OpenFile(filename);
	}

	template<typename Mutex>
	FileSink<Mutex>::~FileSink() {
		if (m_OutputFile)
			fclose(m_OutputFile);
	}

	template<typename Mutex>
	void FileSink<Mutex>::SinkMessage(const MessageView &msg) {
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
	void FileSink<Mutex>::InternalFlush() {
		if(::fflush(m_OutputFile) == EOF) {
			throw SystemError("Failed to flush", errno);
		}
	}

	template<typename Mutex>
	void FileSink<Mutex>::OpenFile(const std::string &filename) {
		std::filesystem::path path(filename);

		if (!std::filesystem::exists(path.parent_path())) {
			std::error_code ec;
			std::filesystem::create_directories(path.parent_path(), ec);
			if (ec.value())
				throw SystemError(
						fmt::format("Failed to create log file directory \'{}\'",
							path.parent_path().string()),
						ec.value());
		}

		m_OutputFile = ::fopen(filename.data(), "w+");
		if (!m_OutputFile)
			throw SystemError(fmt::format("Failed to open file \'{}\'", filename), errno);
	}

	template class FileSink<NullMutex>;
	template class FileSink<std::mutex>;
}

