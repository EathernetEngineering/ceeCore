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

set(CEE_FMT_SOURCE_DIR "" CACHE PATH "Path to a fmt source tree")
set(CEE_GTEST_SOURCE_DIR "" CACHE PATH "Path to a GoogleTest source tree")
set(CEE_TRACY_SOURCE_DIR "" CACHE PATH "Path to a tracy source tree")

find_package(PkgConfig)

if (NOT TARGET fmt::fmt)
	if (CEE_FMT_SOURCE_DIR)
		if (NOT IS_DIRECTORY "${CEE_FMT_SOURCE_DIR}")
			message(FATAL_ERROR "CEE_FMT_SOURCE_DIR is not a directory:\n"
				"  ${CEE_FMT_SOURCE_DIR}")
		endif ()
		if (NOT EXISTS "${CEE_FMT_SOURCE_DIR}/CMakeLists.txt")
			message(FATAL_ERROR "The provided fmt directory does not look like a source tree:\n"
				"  ${CEE_FMT_SOURCE_DIR}")
		endif ()

		message(STATUS "Building fmt from: ${CEE_FMT_SOURCE_DIR}")
		add_subdirectory("${CEE_FMT_SOURCE_DIR}"
			"${CMAKE_BINARY_DIR}/_deps/fmt"
			EXCLUDE_FROM_ALL)
	else ()
		find_package(fmt CONFIG QUIET)
		if (fmt_FOUND)
			message(STATUS "Found fmt")
		else ()
			message(FATAL_ERROR "fmt was not found.\n\n"
				"Install fmt or provide source with -DCEE_FMT_SOURCE_DIR=/path/to/fmt")
		endif ()
	endif()
endif (NOT TARGET fmt::fmt)

if (NOT TARGET GTest::gtest)
	if (CEE_GTEST_SOURCE_DIR)
		if (NOT IS_DIRECTORY "${CEE_GTEST_SOURCE_DIR}")
			message(FATAL_ERROR "CEE_GTEST_SOURCE_DIR is not a directory:\n"
				"  ${CEE_GTEST_SOURCE_DIR}")
		endif ()
		if (NOT EXISTS "${CEE_GTEST_SOURCE_DIR}/CMakeLists.txt")
			message(FATAL_ERROR "The provided GoogleTest directory does not look like a source tree:\n"
				"  ${CEE_GTEST_SOURCE_DIR}")
		endif ()

		message(STATUS "Building GooogleTest from: ${CEE_GTEST_SOURCE_DIR}")
		
		set(BUILD_GMOCK OFF)
		set(GTEST_HAS_ABSL OFF)
		add_subdirectory("${CEE_GTEST_SOURCE_DIR}"
			"${CMAKE_BINARY_DIR}/_deps/GTest"
			EXCLUDE_FROM_ALL)
	else ()
		find_package(GTest CONFIG QUIET)
		if  (GTest_FOUND)
			message(STATUS "Found GoogleTest")
		else ()
			message(FATAL_ERROR "GooogleTest was not found.\n\n"
				"Install GoogleTest or provide source with -DCEE_GTEST_SOURCE_DIR=/path/to/googletest")
		endif ()
	endif ()
endif (NOT TARGET GTest::gtest)

if (CEE_USE_TRACY AND NOT TARGET Tracy::TracyClient)
	if (CEE_TRACY_SOURCE_DIR)
		if (NOT IS_DIRECTORY "${CEE_TRACY_SOURCE_DIR}")
			message(FATAL_ERROR "CEE_TRACY_SOURCE_DIR is not a directory:\n"
				"  ${CEE_TRACY_SOURCE_DIR}")
		endif ()
		if (NOT EXISTS "${CEE_TRACY_SOURCE_DIR}/CMakeLists.txt")
			message(FATAL_ERROR "The provided Tracy directory does not look like a source tree:\n"
				"  ${CEE_TRACY_SOURCE_DIR}")
		endif ()

		message(STATUS "Building Tracy from: ${CEE_TRACY_SOURCE_DIR}")

		add_subdirectory("${CEE_TRACY_SOURCE_DIR}"
			"${CMAKE_BINARY_DIR}/_deps/Tracy"
			EXCLUDE_FROM_ALL)
		if (CEE_BUILD_TRACY_PROFILER)
			add_subdirectory("${CEE_TRACY_SOURCE_DIR}/profiler"
				"${CMAKE_BINARY_DIR}/TracyProfiler")
			target_compile_options(tracy-profiler PRIVATE -include stdint.h)
		endif ()
	else ()
		find_package(Tracy CONFIG QUIET)
		if (Tracy_FOUND)
			message(STATUS "Found Tracy")
		else ()
			message(FATAL_ERROR "Tracy was not found.\n\n"
				"Install Tracy or provide source with -DCEE_TRACY_SOURCE_DIR=/path/to/Tracy")
		endif ()
	endif ()
endif (CEE_USE_TRACY AND NOT TARGET Tracy::TracyClient)

