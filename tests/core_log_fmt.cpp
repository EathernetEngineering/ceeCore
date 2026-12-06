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

#include <tokenFormatter.h>

#include <gtest/gtest.h>

#include <filesystem>

using namespace cee::log;

TEST(PatternFormatter, Aggregate) {
	FormatterBuffer buf;
	AggregateFormatter fmt{};
	fmt.AddChar('a');
	fmt.AddChar('s');
	fmt.AddChar('d');
	fmt.AddChar('f');

	const MessageView msg{ Level::Disabled, "", "", { } };

	fmt.Format(msg, buf);

	EXPECT_EQ(fmt::to_string(buf), "asdf");
}

TEST(PatternFormatter, Char) {
	FormatterBuffer buf;
	CharFormatter fmt{ 'c' };

	const MessageView msg{ Level::Disabled, "", "", { } };

	fmt.Format(msg, buf);

	EXPECT_EQ(fmt::to_string(buf), "c");
}

TEST(PatternFormatter, FileFuncName) {
	FormatterBuffer buf;
	FileFuncNameFormatter fmt{};
	const auto loc = std::source_location::current();

	const MessageView msg{ Level::Disabled, "", "", { loc } };

	fmt.Format(msg, buf);

	EXPECT_EQ(fmt::to_string(buf), loc.function_name());
}

TEST(PatternFormatter, FileLineNum) {
	FormatterBuffer buf;
	FileLineNumFormatter fmt{};
	const auto loc = std::source_location::current();

	const MessageView msg{ Level::Disabled, "", "", { loc } };

	fmt.Format(msg, buf);

	EXPECT_EQ(fmt::to_string(buf), fmt::format("{}", loc.line()));
}

TEST(PatternFormatter, FileLocation) {
	FormatterBuffer buf;
	FileLocationFormatter fmt{};
	const auto loc = std::source_location::current();

	const MessageView msg{ Level::Disabled, "", "", { loc } };

	fmt.Format(msg, buf);

	const auto locationStr = fmt::format("{}:{}: {}",
			loc.file_name(), loc.line(), loc.function_name());
	EXPECT_EQ(fmt::to_string(buf), locationStr);
}

TEST(PatternFormatter, FileNameFull) {
	FormatterBuffer buf;
	FileNameFullFormatter fmt{};
	const auto loc = std::source_location::current();

	const MessageView msg{ Level::Disabled, "", "", { loc } };

	fmt.Format(msg, buf);

	EXPECT_EQ(fmt::to_string(buf), loc.file_name());
}

TEST(PatternFormatter, FileNameShort) {
	FormatterBuffer buf;
	FileNameShortFormatter fmt{};
	const auto loc = std::source_location::current();

	const MessageView msg{ Level::Disabled, "", "", { loc } };

	fmt.Format(msg, buf);

	const std::string shortFileName =
		std::filesystem::path(loc.file_name()).filename();
	EXPECT_EQ(fmt::to_string(buf), shortFileName);
}

TEST(PatternFormatter, Level) {
	FormatterBuffer buf;
	LevelFormatter fmt{};
	{
		const MessageView msg{ Level::Trace, "", "", { } };
		fmt.Format(msg, buf);

		EXPECT_EQ(fmt::to_string(buf), "trace");
	}
	buf.clear();
	{
		const MessageView msg{ Level::Debug, "", "", { } };
		fmt.Format(msg, buf);

		EXPECT_EQ(fmt::to_string(buf), "debug");
	}
	buf.clear();
	{
		const MessageView msg{ Level::Info, "", "", { } };
		fmt.Format(msg, buf);

		EXPECT_EQ(fmt::to_string(buf), "info");
	}
	buf.clear();
	{
		const MessageView msg{ Level::Warning, "", "", { } };
		fmt.Format(msg, buf);

		EXPECT_EQ(fmt::to_string(buf), "warning");
	}
	buf.clear();
	{
		const MessageView msg{ Level::Error, "", "", { } };
		fmt.Format(msg, buf);

		EXPECT_EQ(fmt::to_string(buf), "error");
	}
	buf.clear();
	{
		const MessageView msg{ Level::Critical, "", "", { } };
		fmt.Format(msg, buf);

		EXPECT_EQ(fmt::to_string(buf), "critical");
	}
	buf.clear();
	{
		const MessageView msg{ Level::Disabled, "", "", { } };
		fmt.Format(msg, buf);

		EXPECT_TRUE(fmt::to_string(buf).empty()) <<
			"Disabled level shouldn't output to format string";
	}
}

TEST(PatternFormatter, Message) {
	FormatterBuffer buf;
	MessageFormatter fmt{};

	const MessageView msg{ Level::Disabled,
		"",
		"Message string to be formatted",
		{ }
	};

	fmt.Format(msg, buf);

	EXPECT_EQ(fmt::to_string(buf), msg.message);
}

TEST(PatternFormatter, Name) {
	FormatterBuffer buf;
	NameFormatter fmt{};

	const MessageView msg{ Level::Disabled, "NamedLogger", "", { } };

	fmt.Format(msg, buf);

	EXPECT_EQ(fmt::to_string(buf), msg.logger);
}

TEST(PatternFormatter, PID) {
	FormatterBuffer buf;
	PIDFormatter fmt{};

	const MessageView msg{ Level::Disabled, "", "", { } };

	fmt.Format(msg, buf);

	EXPECT_EQ(fmt::to_string(buf), fmt::format("{}", ::getpid()));
}

TEST(PatternFormatter, ThreadID) {
	FormatterBuffer buf;
	ThreadIDFormatter fmt{};

	const MessageView msg{ Level::Disabled, "", "", { } };

	fmt.Format(msg, buf);

	EXPECT_EQ(fmt::to_string(buf), fmt::format("{}", ::gettid()));
}

TEST(PatternFormatter, Full) {
	FormatterBuffer buf;
	PatternFormatter fmt{ "%@ %F %f %# %! %t %p %n %l %% %v" };

	const auto loc = std::source_location::current();
	const MessageView msg{
		Level::Trace,
		"Named Logger",
		"Message sent",
		{ loc }
	};

	fmt.Format(msg, buf);

	const auto expected = fmt::format("{}:{}: {} {} {} {} {} {} {} {} {} % {}",
			loc.file_name(), loc.line(), loc.function_name(),
			loc.file_name(),
			std::filesystem::path(loc.file_name()).filename().string(),
			loc.line(),
			loc.function_name(),
			::gettid(),
			::getpid(),
			msg.logger,
			LevelName(msg.level),
			msg.message);
	EXPECT_EQ(fmt::to_string(buf), expected);
}

