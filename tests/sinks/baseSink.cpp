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

#include <functional>

#include <gtest/gtest.h>

class TestSink : public cee::log::sinks::details::BaseSink<cee::log::NullMutex> {
public:
	TestSink() = default;
	TestSink(enum cee::log::Level level) : BaseSink<cee::log::NullMutex>(level) {}

protected:
	void SinkMessage(const cee::log::MessageView &msg) override { EXPECT_TRUE(TestLog()); }
	void InternalFlush() override { EXPECT_TRUE(TestFlush()); }

public:
	std::function<bool(void)> TestLog;
	std::function<bool(void)> TestFlush;
};

TEST(BaseSinkTest, DefaultLevels) {
	using namespace cee::log;
	TestSink defSink;
	TestSink traceSink(Level::Trace);
	TestSink infoSink(Level::Info);
	
	EXPECT_EQ(defSink.Level(), Level::Info);
	EXPECT_EQ(defSink.FlushLevel(), Level::Trace);
	EXPECT_EQ(traceSink.Level(), Level::Trace);
	EXPECT_EQ(traceSink.FlushLevel(), Level::Trace);
	EXPECT_EQ(infoSink.Level(), Level::Info);
	EXPECT_EQ(infoSink.FlushLevel(), Level::Trace);
}

TEST(BaseSinkTest, FilterLevels) {
	using namespace cee::log;

	std::function<bool(void)> returnTrue = [](){ return true; };
	std::function<bool(void)> returnFalse = [](){ return false; };
	
	TestSink sink;

	MessageView msg(Level::Trace, "", "", {});

	sink.SetLevel(Level::Trace);
	sink.SetFlushLevel(Level::Trace);
	EXPECT_TRUE(
			sink.ShouldLog(Level::Trace) &&
			sink.ShouldLog(Level::Debug) &&
			sink.ShouldLog(Level::Info) &&
			sink.ShouldLog(Level::Warning) &&
			sink.ShouldLog(Level::Error) &&
			sink.ShouldLog(Level::Critical)
			);
	sink.TestLog = returnTrue;
	sink.TestFlush = returnTrue;
	msg.level = Level::Trace;
	sink.Log(msg);
	msg.level = Level::Debug;
	sink.Log(msg);
	msg.level = Level::Info;
	sink.Log(msg);
	msg.level = Level::Warning;
	sink.Log(msg);
	msg.level = Level::Error;
	sink.Log(msg);
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetLevel(Level::Debug);
	EXPECT_TRUE(
			!sink.ShouldLog(Level::Trace) &&
			sink.ShouldLog(Level::Debug) &&
			sink.ShouldLog(Level::Info) &&
			sink.ShouldLog(Level::Warning) &&
			sink.ShouldLog(Level::Error) &&
			sink.ShouldLog(Level::Critical)
			);
	sink.TestLog = returnFalse;
	sink.TestFlush = returnFalse;
	msg.level = Level::Trace;
	sink.Log(msg);
	sink.TestLog = returnTrue;
	sink.TestFlush = returnTrue;
	msg.level = Level::Debug;
	sink.Log(msg);
	msg.level = Level::Info;
	sink.Log(msg);
	msg.level = Level::Warning;
	sink.Log(msg);
	msg.level = Level::Error;
	sink.Log(msg);
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetLevel(Level::Info);
	EXPECT_TRUE(
			!sink.ShouldLog(Level::Trace) &&
			!sink.ShouldLog(Level::Debug) &&
			sink.ShouldLog(Level::Info) &&
			sink.ShouldLog(Level::Warning) &&
			sink.ShouldLog(Level::Error) &&
			sink.ShouldLog(Level::Critical)
			);
	sink.TestLog = returnFalse;
	sink.TestFlush = returnFalse;
	msg.level = Level::Trace;
	sink.Log(msg);
	msg.level = Level::Debug;
	sink.Log(msg);
	sink.TestLog = returnTrue;
	sink.TestFlush = returnTrue;
	msg.level = Level::Info;
	sink.Log(msg);
	msg.level = Level::Warning;
	sink.Log(msg);
	msg.level = Level::Error;
	sink.Log(msg);
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetLevel(Level::Warning);
	EXPECT_TRUE(
			!sink.ShouldLog(Level::Trace) &&
			!sink.ShouldLog(Level::Debug) &&
			!sink.ShouldLog(Level::Info) &&
			sink.ShouldLog(Level::Warning) &&
			sink.ShouldLog(Level::Error) &&
			sink.ShouldLog(Level::Critical)
			);
	sink.TestLog = returnFalse;
	sink.TestFlush = returnFalse;
	msg.level = Level::Trace;
	sink.Log(msg);
	msg.level = Level::Debug;
	sink.Log(msg);
	msg.level = Level::Info;
	sink.Log(msg);
	sink.TestLog = returnTrue;
	sink.TestFlush = returnTrue;
	msg.level = Level::Warning;
	sink.Log(msg);
	msg.level = Level::Error;
	sink.Log(msg);
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetLevel(Level::Error);
	EXPECT_TRUE(
			!sink.ShouldLog(Level::Trace) &&
			!sink.ShouldLog(Level::Debug) &&
			!sink.ShouldLog(Level::Info) &&
			!sink.ShouldLog(Level::Warning) &&
			sink.ShouldLog(Level::Error) &&
			sink.ShouldLog(Level::Critical)
			);
	sink.TestLog = returnFalse;
	sink.TestFlush = returnFalse;
	msg.level = Level::Trace;
	sink.Log(msg);
	msg.level = Level::Debug;
	sink.Log(msg);
	msg.level = Level::Info;
	sink.Log(msg);
	msg.level = Level::Warning;
	sink.Log(msg);
	sink.TestLog = returnTrue;
	sink.TestFlush = returnTrue;
	msg.level = Level::Error;
	sink.Log(msg);
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetLevel(Level::Critical);
	EXPECT_TRUE(
			!sink.ShouldLog(Level::Trace) &&
			!sink.ShouldLog(Level::Debug) &&
			!sink.ShouldLog(Level::Info) &&
			!sink.ShouldLog(Level::Warning) &&
			!sink.ShouldLog(Level::Error) &&
			sink.ShouldLog(Level::Critical)
			);
	sink.TestLog = returnFalse;
	sink.TestFlush = returnFalse;
	msg.level = Level::Trace;
	sink.Log(msg);
	msg.level = Level::Debug;
	sink.Log(msg);
	msg.level = Level::Info;
	sink.Log(msg);
	msg.level = Level::Warning;
	sink.Log(msg);
	msg.level = Level::Error;
	sink.Log(msg);
	sink.TestLog = returnTrue;
	sink.TestFlush = returnTrue;
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetLevel(Level::Disabled);
	EXPECT_TRUE(
			!sink.ShouldLog(Level::Trace) &&
			!sink.ShouldLog(Level::Debug) &&
			!sink.ShouldLog(Level::Info) &&
			!sink.ShouldLog(Level::Warning) &&
			!sink.ShouldLog(Level::Error) &&
			!sink.ShouldLog(Level::Critical)
			);
	sink.TestLog = returnFalse;
	sink.TestFlush = returnFalse;
	msg.level = Level::Trace;
	sink.Log(msg);
	msg.level = Level::Debug;
	sink.Log(msg);
	msg.level = Level::Info;
	sink.Log(msg);
	msg.level = Level::Warning;
	sink.Log(msg);
	msg.level = Level::Error;
	sink.Log(msg);
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetLevel(Level::Trace);
	sink.SetFlushLevel(Level::Trace);
	EXPECT_TRUE(
			sink.ShouldFlush(Level::Trace) &&
			sink.ShouldFlush(Level::Debug) &&
			sink.ShouldFlush(Level::Info) &&
			sink.ShouldFlush(Level::Warning) &&
			sink.ShouldFlush(Level::Error) &&
			sink.ShouldFlush(Level::Critical)
			);
	sink.TestLog = returnTrue;
	sink.TestFlush = returnTrue;
	msg.level = Level::Trace;
	sink.Log(msg);
	msg.level = Level::Debug;
	sink.Log(msg);
	msg.level = Level::Info;
	sink.Log(msg);
	msg.level = Level::Warning;
	sink.Log(msg);
	msg.level = Level::Error;
	sink.Log(msg);
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetFlushLevel(Level::Debug);
	EXPECT_TRUE(
			!sink.ShouldFlush(Level::Trace) &&
			sink.ShouldFlush(Level::Debug) &&
			sink.ShouldFlush(Level::Info) &&
			sink.ShouldFlush(Level::Warning) &&
			sink.ShouldFlush(Level::Error) &&
			sink.ShouldFlush(Level::Critical)
			);
	sink.TestFlush = returnFalse;
	msg.level = Level::Trace;
	sink.Log(msg);
	sink.TestFlush = returnTrue;
	msg.level = Level::Debug;
	sink.Log(msg);
	msg.level = Level::Info;
	sink.Log(msg);
	msg.level = Level::Warning;
	sink.Log(msg);
	msg.level = Level::Error;
	sink.Log(msg);
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetFlushLevel(Level::Info);
	EXPECT_TRUE(
			!sink.ShouldFlush(Level::Trace) &&
			!sink.ShouldFlush(Level::Debug) &&
			sink.ShouldFlush(Level::Info) &&
			sink.ShouldFlush(Level::Warning) &&
			sink.ShouldFlush(Level::Error) &&
			sink.ShouldFlush(Level::Critical)
			);
	sink.TestFlush = returnFalse;
	msg.level = Level::Trace;
	sink.Log(msg);
	msg.level = Level::Debug;
	sink.Log(msg);
	sink.TestFlush = returnTrue;
	msg.level = Level::Info;
	sink.Log(msg);
	msg.level = Level::Warning;
	sink.Log(msg);
	msg.level = Level::Error;
	sink.Log(msg);
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetFlushLevel(Level::Warning);
	EXPECT_TRUE(
			!sink.ShouldFlush(Level::Trace) &&
			!sink.ShouldFlush(Level::Debug) &&
			!sink.ShouldFlush(Level::Info) &&
			sink.ShouldFlush(Level::Warning) &&
			sink.ShouldFlush(Level::Error) &&
			sink.ShouldFlush(Level::Critical)
			);
	sink.TestFlush = returnFalse;
	msg.level = Level::Trace;
	sink.Log(msg);
	msg.level = Level::Debug;
	sink.Log(msg);
	msg.level = Level::Info;
	sink.Log(msg);
	sink.TestFlush = returnTrue;
	msg.level = Level::Warning;
	sink.Log(msg);
	msg.level = Level::Error;
	sink.Log(msg);
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetFlushLevel(Level::Error);
	EXPECT_TRUE(
			!sink.ShouldFlush(Level::Trace) &&
			!sink.ShouldFlush(Level::Debug) &&
			!sink.ShouldFlush(Level::Info) &&
			!sink.ShouldFlush(Level::Warning) &&
			sink.ShouldFlush(Level::Error) &&
			sink.ShouldFlush(Level::Critical)
			);
	sink.TestFlush = returnFalse;
	msg.level = Level::Trace;
	sink.Log(msg);
	msg.level = Level::Debug;
	sink.Log(msg);
	msg.level = Level::Info;
	sink.Log(msg);
	msg.level = Level::Warning;
	sink.Log(msg);
	sink.TestFlush = returnTrue;
	msg.level = Level::Error;
	sink.Log(msg);
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetFlushLevel(Level::Critical);
	EXPECT_TRUE(
			!sink.ShouldFlush(Level::Trace) &&
			!sink.ShouldFlush(Level::Debug) &&
			!sink.ShouldFlush(Level::Info) &&
			!sink.ShouldFlush(Level::Warning) &&
			!sink.ShouldFlush(Level::Error) &&
			sink.ShouldFlush(Level::Critical)
			);
	sink.TestFlush = returnFalse;
	msg.level = Level::Trace;
	sink.Log(msg);
	msg.level = Level::Debug;
	sink.Log(msg);
	msg.level = Level::Info;
	sink.Log(msg);
	msg.level = Level::Warning;
	sink.Log(msg);
	msg.level = Level::Error;
	sink.Log(msg);
	sink.TestFlush = returnTrue;
	msg.level = Level::Critical;
	sink.Log(msg);

	sink.SetFlushLevel(Level::Disabled);
	EXPECT_TRUE(
			!sink.ShouldFlush(Level::Trace) &&
			!sink.ShouldFlush(Level::Debug) &&
			!sink.ShouldFlush(Level::Info) &&
			!sink.ShouldFlush(Level::Warning) &&
			!sink.ShouldFlush(Level::Error) &&
			!sink.ShouldFlush(Level::Critical)
			);
	sink.TestFlush = returnFalse;
	msg.level = Level::Trace;
	sink.Log(msg);
	msg.level = Level::Debug;
	sink.Log(msg);
	msg.level = Level::Info;
	sink.Log(msg);
	msg.level = Level::Warning;
	sink.Log(msg);
	msg.level = Level::Error;
	sink.Log(msg);
	msg.level = Level::Critical;
	sink.Log(msg);
}

