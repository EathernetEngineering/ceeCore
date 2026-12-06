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

#ifndef CEE_LOG_SINKS_FILE_H_
#define CEE_LOG_SINKS_FILE_H_

#include <cee/log/sinks/baseSink.h>

#include <cee/log/formatter.h>

#include <unistd.h>

namespace cee::log::sinks {
	template<typename Mutex>
	class FileSink : public details::BaseSink<Mutex> {
	public:
		FileSink(const std::string &filename);
		FileSink(const std::string &filename, Level level);
		FileSink(const std::string &filename, const std::string &pattern);
		FileSink(const std::string &filename, Level level, const std::string &pattern);
		virtual ~FileSink();

	protected:
		virtual void SinkMessage(const MessageView &msg) override;
		virtual void InternalFlush() override;

		void OpenFile(const std::string &filename);

	private:
		FILE *m_OutputFile;
	};
}

#endif

