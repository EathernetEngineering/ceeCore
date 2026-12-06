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

#include <cee/log/formatter.h>
#include <tokenFormatter.h>

namespace cee::log {
	inline std::unique_ptr<details::TokenFormatter> HandleFlag(char ch) {
		switch (ch) {
			case 'n': // Logger name
				return std::make_unique<NameFormatter>();
			case 'l': // Message level
				return std::make_unique<LevelFormatter>();
			case 't': // Thread ID
				return std::make_unique<ThreadIDFormatter>();
			case 'p': // PID
				return std::make_unique<PIDFormatter>();
			case 'f': // short file name
				return std::make_unique<FileNameShortFormatter>();
			case 'F': // full file name
				return std::make_unique<FileNameFullFormatter>();
			case '#': // line number
				return std::make_unique<FileLineNumFormatter>();
			case '!': // function name
				return std::make_unique<FileFuncNameFormatter>();
			case '@': // full location (equivalent to %f:%#: %!)
				return std::make_unique<FileLocationFormatter>();
			case 'v': // log message
				return std::make_unique<MessageFormatter>();
			case '%': // escape
				return std::make_unique<CharFormatter>('%');
			default: {
				auto unknown = std::make_unique<AggregateFormatter>();
				unknown->AddChar(ch);
				return unknown;
			}
		}
	}

	PatternFormatter::PatternFormatter()
	 : m_Pattern("%v") {
		Compile();
	}

	PatternFormatter::PatternFormatter(std::string pattern)
	 : m_Pattern(std::move(pattern)) {
		Compile();
	}

	void PatternFormatter::Format(const MessageView &msg, FormatterBuffer &buf) {
		for (auto &formatter : m_Formatters) {
			formatter->Format(msg, buf);
		}
	}

	void PatternFormatter::SetPattern(const std::string &pattern) {
		m_Pattern = pattern;
		Compile();
	}

	void PatternFormatter::Compile() {
		std::unique_ptr<AggregateFormatter> aggregate;
		m_Formatters.clear();
		for (auto it = m_Pattern.begin(); it != m_Pattern.end(); ++it) {
			if (*it == '%') {
				if (aggregate)
					m_Formatters.push_back(std::move(aggregate));
				if ((++it) != m_Pattern.end()) {
					m_Formatters.push_back(HandleFlag(*it));
				} else {
					break;
				}
			} else {
				if (!aggregate)
					aggregate = std::make_unique<AggregateFormatter>();
				aggregate->AddChar(*it);
			}
		}
	}
}

