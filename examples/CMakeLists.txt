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

add_executable(core_example
	core_example.cpp)

target_include_directories(core_example PRIVATE ${PROJECT_SOURCE_DIR})
target_link_libraries(core_example PRIVATE cee::ceeCore)
set_target_properties(core_example PROPERTIES
	CXX_STANDARD 20
	CXX_STANDARD_REQUIRED ON)

if (CEE_USE_ADDRESS_SANITIZER)
	target_compile_options(core_example PRIVATE -fsanitize=address,leak)
	target_link_options(core_example PRIVATE -fsanitize=address,leak)
endif ()

