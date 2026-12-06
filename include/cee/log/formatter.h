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

#ifndef CEE_LOG_FORMATTER_H_
#define CEE_LOG_FORMATTER_H_

#include <cee/log/types.h>

namespace cee::log {
namespace details {
	class TokenFormatter {
	public:
		virtual ~TokenFormatter() = default;
		virtual void Format(const MessageView &msg, FormatterBuffer &buf) = 0;
	};
}
	class Formatter {
	public:
		virtual ~Formatter() = default;
		virtual void Format(const MessageView &msg, FormatterBuffer &buf) = 0;
	};

	class PatternFormatter final : public Formatter {
	public:
		explicit PatternFormatter();
		explicit PatternFormatter(std::string pattern);
		void Format(const MessageView &msg, FormatterBuffer &buf) override;

		void SetPattern(const std::string &pattern);

	private:
		void Compile();

	private:
		std::string m_Pattern;
		std::vector<std::unique_ptr<details::TokenFormatter>> m_Formatters;
	};
}

#endif

