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

#include <cee/log/sinks/ringbufferSink.h>

#include <mutex>

#include <gtest/gtest.h>

TEST(RingBufferSinkTest, PushesAndPopsMessages) {
	using namespace cee::log;
	sinks::RingBufferSink<std::mutex, 256> sink(Level::Info);

	MessageView msg(Level::Info, "", "", {});
	while (sink.Size() < sink.Capacity())
		EXPECT_NO_THROW(sink.Log(msg));
	while (sink.Size() > 0)
		EXPECT_NO_THROW(sink.Pop());
}

TEST(RingBufferSinkTest, UnderfillThrows) {
	using namespace cee::log;
	sinks::RingBufferSink<std::mutex, 256> sink(Level::Info);

	MessageView msg(Level::Info, "", "", {});
	while (sink.Size() < sink.Capacity())
		EXPECT_NO_THROW(sink.Log(msg));
	while (sink.Size() > 0)
		EXPECT_NO_THROW(sink.Pop());
	EXPECT_THROW(sink.Pop(), cee::core::UsageError);
}

TEST(RingBufferSinkTest, OverfillThrows) {
	using namespace cee::log;
	sinks::RingBufferSink<std::mutex, 256> sink(Level::Info);

	MessageView msg(Level::Info, "", "", {});
	while (sink.Size() < sink.Capacity())
		EXPECT_NO_THROW(sink.Log(msg));
	EXPECT_THROW(sink.Log(msg), SinkError);
}

