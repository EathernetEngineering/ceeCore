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

#ifndef CEE_LOG_SINKS_CONSOLE_H_
#define CEE_LOG_SINKS_CONSOLE_H_

#include <cee/log/sinks/baseSink.h>

#include <cee/log/formatter.h>

#include <unistd.h>

namespace cee::log::sinks {
	template<typename Mutex>
	class ConsoleSink : public details::BaseSink<Mutex> {
	public:
		ConsoleSink(FILE *file);
		ConsoleSink(FILE *file, Level level);
		ConsoleSink(FILE *file, const std::string &pattern);
		ConsoleSink(FILE *file, Level level, const std::string &pattern);
		virtual ~ConsoleSink() = default;

	protected:
		virtual void SinkMessage(const MessageView &msg) override;
		virtual void InternalFlush() override;

	private:
		FILE *m_OutputFile;
	};

	template<typename Mutex>
	class ColorConsoleSink : public details::BaseSink<Mutex> {
	public:
		ColorConsoleSink(FILE *file);
		ColorConsoleSink(FILE *file, Level level);
		ColorConsoleSink(FILE *file, const std::string &pattern);
		ColorConsoleSink(FILE *file, Level level, const std::string &pattern);
		virtual ~ColorConsoleSink() = default;

	protected:
		virtual void SinkMessage(const MessageView &msg) override;
		virtual void InternalFlush() override;

	private:
		FILE *m_OutputFile;
	};

	template<typename Mutex>
	class StdoutSink : public ColorConsoleSink<Mutex> {
	public:
		StdoutSink()
		 : ConsoleSink<Mutex>(stdout) {}
		StdoutSink(Level level)
		 : ConsoleSink<Mutex>(stdout, level) {}
		StdoutSink(const std::string &pattern)
		 : ConsoleSink<Mutex>(stdout, pattern) {}
		StdoutSink(Level level, const std::string &pattern)
		 : ConsoleSink<Mutex>(stdout, level, pattern) {}
	};

	template<typename Mutex>
	class StderrSink : public ColorConsoleSink<Mutex> {
	public:
		StderrSink()
		 : ConsoleSink<Mutex>(stderr) {}
		StderrSink(Level level)
		 : ConsoleSink<Mutex>(stderr, level) {}
		StderrSink(const std::string &pattern)
		 : ConsoleSink<Mutex>(stderr, pattern) {}
		StderrSink(Level level, const std::string &pattern)
		 : ConsoleSink<Mutex>(stderr, level, pattern) {}
	};

	template<typename Mutex>
	class ColorStdoutSink : public ColorConsoleSink<Mutex> {
	public:
		ColorStdoutSink()
		 : ColorConsoleSink<Mutex>(stdout) {}
		ColorStdoutSink(Level level)
		 : ColorConsoleSink<Mutex>(stdout, level) {}
		ColorStdoutSink(const std::string &pattern)
		 : ColorConsoleSink<Mutex>(stdout, pattern) {}
		ColorStdoutSink(Level level, const std::string &pattern)
		 : ColorConsoleSink<Mutex>(stdout, level, pattern) {}
	};

	template<typename Mutex>
	class ColorStderrSink : public ColorConsoleSink<Mutex> {
	public:
		ColorStderrSink()
		 : ColorConsoleSink<Mutex>(stderr) {}
		ColorStderrSink(Level level)
		 : ColorConsoleSink<Mutex>(stderr, level) {}
		ColorStderrSink(const std::string &pattern)
		 : ColorConsoleSink<Mutex>(stderr, pattern) {}
		ColorStderrSink(Level level, const std::string &pattern)
		 : ColorConsoleSink<Mutex>(stderr, level, pattern) {}
	};
}

#endif

