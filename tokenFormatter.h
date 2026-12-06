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

#ifndef CEE_LOG_TOKEN_FORMATTER_H_
#define CEE_LOG_TOKEN_FORMATTER_H_

#include <cee/log/formatter.h>

#include <unistd.h>

namespace cee::log {
	class AggregateFormatter final : public details::TokenFormatter {
	public:
		AggregateFormatter() = default;

		void AddChar(char ch) { m_Str += ch; }
		void Format(const MessageView &msg, FormatterBuffer &buf) override {
			(void)msg;
			auto *data = m_Str.data();
			buf.append(data, data + m_Str.size());
		}

	private:
		std::string m_Str;
	};

	class CharFormatter final : public details::TokenFormatter {
	public:
		explicit CharFormatter(char ch) : m_Ch(ch) {}

		void Format(const MessageView &msg, FormatterBuffer &buf) override {
			(void)msg;
			buf.push_back(m_Ch);
		}

	private:
		char m_Ch;
	};

	class FileFuncNameFormatter final : public details::TokenFormatter {
	public:
		FileFuncNameFormatter() = default;

		void Format(const MessageView &msg, FormatterBuffer &buf) override {
			std::string_view funcName(msg.sourceLoc.funcName);
			buf.append(funcName.data(), funcName.data() + funcName.size());
		}
	};

	class FileLineNumFormatter final : public details::TokenFormatter {
	public:
		FileLineNumFormatter() = default;

		void Format(const MessageView &msg, FormatterBuffer &buf) override {
			fmt::format_int lineNum(msg.sourceLoc.lineNo);
			buf.append(lineNum.data(), lineNum.data() + lineNum.size());
		}
	};

	class FileLocationFormatter final : public details::TokenFormatter {
	public:
		FileLocationFormatter() = default;

		void Format(const MessageView &msg, FormatterBuffer &buf) override {
			std::string_view fileName(msg.sourceLoc.fileName);
			std::string_view funcName(msg.sourceLoc.funcName);
			fmt::format_int lineNum(msg.sourceLoc.lineNo);
			std::size_t len = buf.size() + fileName.size() +
				funcName.size() + lineNum.size() + 3;
			buf.reserve(len);
			buf.append(fileName.data(), fileName.data() + fileName.size());
			buf.push_back(':');
			buf.append(lineNum.data(), lineNum.data() + lineNum.size());
			buf.push_back(':');
			buf.push_back(' ');
			buf.append(funcName.data(), funcName.data() + funcName.size());
		}
	};

	class FileNameFullFormatter final : public details::TokenFormatter {
	public:
		FileNameFullFormatter() = default;

		void Format(const MessageView &msg, FormatterBuffer &buf) override {
			std::string_view fileName(msg.sourceLoc.fileName);
			buf.append(fileName.data(), fileName.data() + fileName.size());
		}
	};

	class FileNameShortFormatter final : public details::TokenFormatter {
	public:
		FileNameShortFormatter() = default;

		void Format(const MessageView &msg, FormatterBuffer &buf) override {
			std::string_view fileName(msg.sourceLoc.fileName);
			std::string_view::iterator substrBegin, substrEnd;

			auto it = std::find(fileName.rbegin(), fileName.rend(), '/');
			if (it != fileName.rend()) {
				substrBegin = it.base();
			} else {
				substrBegin = fileName.begin();
			}
			substrEnd = fileName.end();

			buf.append(substrBegin, substrEnd);
		}
	};

	class LevelFormatter final : public details::TokenFormatter {
	public:
		LevelFormatter() = default;

		void Format(const MessageView &msg, FormatterBuffer &buf) override {
			auto level = LevelName(msg.level);
			buf.append(level.data(), level.data() + level.size());
		}
	};

	class MessageFormatter final : public details::TokenFormatter {
	public:
		MessageFormatter() = default;

		void Format(const MessageView &msg, FormatterBuffer &buf) override {
			auto *data = msg.message.data();
			buf.append(data, data + msg.message.size());
		}
	};

	class NameFormatter final : public details::TokenFormatter {
	public:
		NameFormatter() = default;

		void Format(const MessageView &msg, FormatterBuffer &buf) override {
			auto name = msg.logger;
			buf.append(name.data(), name.data() + name.size());
		}
	};

	class PIDFormatter final : public details::TokenFormatter {
	public:
		PIDFormatter() = default;

		void Format(const MessageView &msg, FormatterBuffer &buf) override {
			(void)msg;
			fmt::format_int i(::getpid());
			buf.append(i.data(), i.data() + i.size());
		}
	};

	class ThreadIDFormatter final : public details::TokenFormatter {
	public:
		ThreadIDFormatter() = default;

		void Format(const MessageView &msg, FormatterBuffer &buf) override {
			fmt::format_int i(msg.threadID);
			buf.append(i.data(), i.data() + i.size());
		}
	};
}

#endif

