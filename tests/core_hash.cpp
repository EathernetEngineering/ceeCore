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

#include <cee/core/hash.h>

#include <gtest/gtest.h>

TEST(Hash, Identity) {
	using cee::core::Hash;
	for (int i = -128; i < 128; i++) {
		EXPECT_EQ(static_cast<std::size_t>(static_cast<int8_t>(i)), Hash<int8_t>{}(i));
		EXPECT_EQ(static_cast<std::size_t>(static_cast<uint8_t>(i)), Hash<uint8_t>{}(i));
		EXPECT_EQ(static_cast<std::size_t>(static_cast<int16_t>(i)), Hash<int16_t>{}(i));
		EXPECT_EQ(static_cast<std::size_t>(static_cast<uint16_t>(i)), Hash<uint16_t>{}(i));
		EXPECT_EQ(static_cast<std::size_t>(static_cast<int32_t>(i)), Hash<int32_t>{}(i));
		EXPECT_EQ(static_cast<std::size_t>(static_cast<uint32_t>(i)), Hash<uint32_t>{}(i));
		EXPECT_EQ(static_cast<std::size_t>(static_cast<int64_t>(i)), Hash<int64_t>{}(i));
		EXPECT_EQ(static_cast<std::size_t>(static_cast<uint64_t>(i)), Hash<uint64_t>{}(i));
	}
}

TEST(Hash, Strings) {
	using cee::core::Hash;
	constexpr const char *TEST_STR = "Test String!";
	constexpr std::string_view HashMessageView(TEST_STR);
	std::string HashMessage(TEST_STR);

	EXPECT_EQ(Hash<const char *>{}(TEST_STR), Hash<std::string>{}(HashMessage));
	EXPECT_EQ(Hash<const char *>{}(TEST_STR), Hash<std::string_view>{}(HashMessageView));
}

