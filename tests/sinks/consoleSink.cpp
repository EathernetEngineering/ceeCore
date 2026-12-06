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

#include <mutex>

#include <gtest/gtest.h>

#include "../testUtils.h"

static constexpr std::string_view TEST_MESSAGE = "Test Message";
static constexpr std::string_view TEST_MESSAGE_OUTPUT = "Test Message\n";

class ConsoleSinkTest : public ::testing::Test {
protected:
	void SetUp() override {
		using namespace cee::log;

		m_TmpFile = tmpfile();
		ASSERT_NE(m_TmpFile, nullptr);
	}

	void TearDown() override {
		if (m_TmpFile)
			fclose(m_TmpFile);
	}

protected:
	FILE *m_TmpFile { nullptr };
};

TEST_F(ConsoleSinkTest, WritesOutput) {
	using namespace cee::log;
	sinks::ConsoleSink<std::mutex> sink(m_TmpFile, Level::Trace, "%v");

	MessageView msg(Level::Trace, "", TEST_MESSAGE, {});

	sink.Log(msg);
	sink.Flush();

	EXPECT_EQ(ReadOutput(m_TmpFile), TEST_MESSAGE_OUTPUT);
}

