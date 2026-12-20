# ceeCore
# Copyright (C) 2026 Chloe Eather
# 
# This program is free software: you can redistribute it and/or modify it under
# the terms of the GNU General Public License as published by the Free Software
# Foundation, either version 3 of the License, or (at your option) any later
# version.
# 
# This program is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
# more details.
# 
# You should have received a copy of the GNU General Public License along with
# this program. If not, see <https://www.gnu.org/licenses/>.

cmake_minimum_required(VERSION 4.0)

add_executable(test_core
	core_hash.cpp
	core_log_fmt.cpp
	core_ringbuffer.cpp
	core_static_string.cpp
	sinks/baseSink.cpp
	sinks/callbackSink.cpp
	sinks/consoleSink.cpp
	sinks/fileSink.cpp
	sinks/ringbufferSink.cpp
	utils.cpp)

target_include_directories(test_core PRIVATE ${PROJECT_SOURCE_DIR})
target_link_libraries(test_core PRIVATE ceeCore GTest::gtest_main)
set_target_properties(test_core PROPERTIES
	CXX_STANDARD 20
	CXX_STANDARD_REQUIRED ON)

if (CEE_USE_ADDRESS_SANITIZER)
	target_compile_options(test_core PRIVATE -fsanitize=address,leak)
	target_link_options(test_core PRIVATE -fsanitize=address,leak)
endif ()

add_test(NAME cee_core COMMAND test_core)

