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

#include <cstdio>
#include <mutex>

#include <gtest/gtest.h>

#include "../testUtils.h"

static constexpr std::string_view TEST_MESSAGE = "Test Message";
static constexpr std::string_view TEST_MESSAGE_OUTPUT = "Test Message\n";

TEST(FileSinkTest, WritesOutput) {
	using namespace cee::log;
	using namespace std::string_view_literals;

	constexpr std::string_view TEST_FILE_LOCATION = "/tmp/FileSinkTest.log"sv;
	{
		sinks::FileSink<std::mutex> sink(std::string(TEST_FILE_LOCATION.data(), TEST_FILE_LOCATION.size()),
				Level::Trace, "%v");

		MessageView msg(Level::Trace, "", TEST_MESSAGE, {});

		sink.Log(msg);
		sink.Flush();

		FILE *file = fopen(TEST_FILE_LOCATION.data(), "r");
		ASSERT_NE(file, nullptr);

		EXPECT_EQ(ReadOutput(file), TEST_MESSAGE_OUTPUT);
	}
	EXPECT_EQ(remove(TEST_FILE_LOCATION.data()), 0);
}

