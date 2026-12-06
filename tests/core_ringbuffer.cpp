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

#include <cee/core/ringbuffer.h>

#include <gtest/gtest.h>

static constexpr int BUFFER_TEST_SIZE = 0x1000;
static constexpr int TEST_DATA[] = {
	31, 976, 135, 135, 1, 35, 8, 135, 1,
	35, 135, 135, 13, 5, 135, 135, 135
};

namespace cee {
	TEST(RingBuffer, DefaultConstruct) {
		RingBuffer<int, BUFFER_TEST_SIZE> buf;
		EXPECT_EQ(buf.Size(), 0) << "Default construction should result in size zero buffer";
		EXPECT_TRUE(buf.Empty()) << "Default construction should result in empty buffer";
		EXPECT_FALSE(buf.Full()) << "Default construction should result in non-full buffer";
	}

	TEST(RingBuffer, EnqueueDequeue) {
		RingBuffer<int, BUFFER_TEST_SIZE> buf;
		int val;
		for (int i = 0; i < BUFFER_TEST_SIZE; ++i) {
			ASSERT_NO_THROW(buf.Enqueue(i)) <<
				"Expect capacity at " << i <<
				" for size " << BUFFER_TEST_SIZE;
			ASSERT_NO_THROW(val = buf.PeekAhead(i)) <<
				"Expect elemnt at " << i;
			EXPECT_EQ(val, i) << "Reading back element should return what was added";
			EXPECT_EQ(buf.Size() - 1, i) << "Size should increment after adding element";
		}
		EXPECT_FALSE(buf.Empty()) << "Should not be empty after adding elements";
		EXPECT_EQ(buf.Size(), BUFFER_TEST_SIZE) << "Size should reflect N elements added";
		EXPECT_TRUE(buf.Full()) << "N elements added should set full";

		EXPECT_THROW(buf.Enqueue(1), core::UsageError) <<
			"Ring buffer should throw if adding while full";
		EXPECT_THROW(val = buf.PeekAhead(BUFFER_TEST_SIZE), core::RangeError) <<
			"Ring buffer should throw if reading beyond available data";

		for (int i = BUFFER_TEST_SIZE - 1, j = 0; i >= 0; --i, ++j) {
			ASSERT_NO_THROW(val = buf.Dequeue()) <<
				"Elements should be present after removing " << i;
			EXPECT_EQ(val, j) << "Element removed should be the same as when added";
			EXPECT_EQ(buf.Size(), i) << "Size should decrement after removing elemen";
		}

		EXPECT_TRUE(buf.Empty());
		EXPECT_THROW(val = buf.Dequeue(), core::UsageError) <<
			"Ring buffer should throw if pulling while empty";
		EXPECT_THROW(val = buf.Peek(), core::UsageError) <<
			"Ring buffer should throw if peeking while empty";
	}

	TEST(RingBuffer, CopyAndMoveConstruct) {
		RingBuffer<int, BUFFER_TEST_SIZE> oldBuf;
		for (auto i : TEST_DATA) {
			oldBuf.Enqueue(i);
		}
		RingBuffer<int, BUFFER_TEST_SIZE> copyBufResult;
		EXPECT_NO_THROW(copyBufResult = oldBuf) << "Should not throw on copy";
		RingBuffer<int, BUFFER_TEST_SIZE> moveBufResult(std::move(oldBuf));

		for (std::size_t i = 0; i < moveBufResult.Size(); ++i) {
			int lhs, rhs;
			ASSERT_NO_THROW(lhs = copyBufResult.Dequeue()) <<
				"Result after copy should still contain elements";
			ASSERT_NO_THROW(rhs = moveBufResult.Dequeue()) <<
				"Result after move should still contain elements";
			EXPECT_EQ(lhs, rhs) << "Data should be the same after copy";
		}
	}

}


