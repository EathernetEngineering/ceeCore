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

project(ceeCore LANGUAGES CXX VERSION 1.0.0)

include(CMakeDependentOption)
include(GNUInstallDirs)

option(CEE_ENABLE_ASSERTIONS "Allow assertions at runtime" OFF)
cmake_dependent_option(CEE_ENABLE_ASSERTIONS_RAISE "Raise signal on assertion failure" ON CEE_ENABLE_ASSERTIONS OFF)
option(CEE_LOG_USE_SRC_LOCATION "Enable capturing of source location for messages by default" ON)
option(CEE_USE_TRACY "Bulild with profiling" OFF)
option(CEE_BUILD_TRACY_PROFILER "Bulild Tracy profiler" OFF)
option(CEE_USE_ADDRESS_SANITIZER "Build with address sanitizer" OFF)

option(CEE_BUILD_TESTS "Build tests" OFF)
option(CEE_BUILD_EXAMPLES "Build examples" OFF)

option(CEE_CORE_INSTALL "Install ceeCore" OFF)

include(cmake/deps.cmake)

list(APPEND CEE_CORE_DEFINES)

if (CEE_USE_TRACY)
	list(APPEND CEE_CORE_DEFINES CEE_PROFILER_ENABLE=1)
	set(TRACY_ENABLE ON)
	list(APPEND CEE_CORE_LIBRARIES Tracy::TracyClient)
endif ()

find_package(PkgConfig REQUIRED)

enable_testing()

include(cmake/deps.cmake)

list(APPEND CEE_CORE_PRIVATE_INCLUDEDIRS /usr/include ${CMAKE_CURRENT_SOURCE_DIR})
list(APPEND CEE_CORE_LIBRARIES fmt::fmt)

list(APPEND CEE_CORE_SOURCES
	${CMAKE_CURRENT_SOURCE_DIR}/assert.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/baseSink.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/callbackSink.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/consoleSink.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/fileSink.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/formatter.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/sink.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/log.cpp
)

add_library(ceeCore ${CEE_CORE_SOURCES})
add_library(cee::ceeCore ALIAS ceeCore)

set_target_properties(ceeCore PROPERTIES
	CXX_STANDARD 20
	CXX_STANDARD_REQUIRED ON)
target_include_directories(ceeCore PRIVATE ${CEE_CORE_PRIVATE_INCLUDEDIRS})
target_include_directories(ceeCore PUBLIC
	$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
	$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>
	$<INSTALL_INTERFACE:include>)
target_link_libraries(ceeCore INTERFACE ${CEE_CORE_LIBRARIES})
target_compile_definitions(ceeCore PUBLIC ${CEE_CORE_DEFINES})

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
		target_compile_options(ceeCore PRIVATE -Wall -Wextra -Wno-unused-parameter)
endif ()

if (CEE_USE_ADDRESS_SANITIZER)
	if (NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
		message(WARNING "Building ceeCore with address sanitizer in non-debug build")
	endif ()
	target_compile_options(ceeCore PRIVATE -fsanitize=address,leak)
	target_link_options(ceeCore INTERFACE -fsanitize=address,leak)
endif ()

configure_file(config.h.in "${CMAKE_CURRENT_BINARY_DIR}/include/cee/core/config.h" @ONLY)

target_sources(ceeCore INTERFACE FILE_SET HEADERS
	BASE_DIRS
		${CMAKE_CURRENT_SOURCE_DIR}/include
		${CMAKE_CURRENT_BINARY_DIR}/include
	FILES
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/core/assert.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/core/except.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/core/hash.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/core/profiler.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/core/ringbuffer.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/core/staticString.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/core/util.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/log/dispatch.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/log/formatter.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/log/level.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/log/log.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/log/types.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/log/sinks/baseSink.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/log/sinks/callbackSink.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/log/sinks/consoleSink.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/log/sinks/fileSink.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/log/sinks/ringbufferSink.h
		${CMAKE_CURRENT_SOURCE_DIR}/include/cee/log/sinks/sink.h
		${CMAKE_CURRENT_BINARY_DIR}/include/cee/core/config.h)

if (CEE_BUILD_TESTS)
	add_subdirectory(tests)
endif ()

if (CEE_BUILD_EXAMPLES)
	add_subdirectory(examples)
endif ()

if (CEE_CORE_INSTALL)
	include(CPack)

	install(TARGETS ceeCore
		EXPORT ceeCore
		FILE_SET HEADERS
		LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
		ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
		RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
	install(EXPORT ceeCore
		NAMESPACE cee::
		DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/cee"
		FILE ceeCoreConfig.cmake)
	include(CMakePackageConfigHelpers)
	write_basic_package_version_file(
		"${CMAKE_CURRENT_BINARY_DIR}/ceeCoreConfigVersion.cmake"
		COMPATIBILITY AnyNewerVersion)
	install(
		FILES "${CMAKE_CURRENT_BINARY_DIR}/ceeCoreConfigVersion.cmake"
		DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/cee")
endif (CEE_CORE_INSTALL)

