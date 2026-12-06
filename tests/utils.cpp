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

#include "testUtils.h"

#include <gtest/gtest.h>

std::string ReadOutput(FILE *file) {
	EXPECT_EQ(fseek(file, 0, SEEK_SET), 0);

	std::string output;
	char buffer[256];

	while (int count = fread(buffer, 1, sizeof(buffer), file)) {
		output.append(buffer, count);
	}

	EXPECT_FALSE(ferror(file));
	return output;
}

