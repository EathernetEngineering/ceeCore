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

#include <cee/log/log.h>
#include <cee/log/sinks/consoleSink.h>

int main(int argc, char *argv[]) {
	using namespace cee::log;
	auto sink = CreateSink<sinks::ColorStdoutSink<cee::log::NullMutex>>(cee::log::Level::Trace, "[%n] [%l]: %v");
	auto logger = std::make_shared<cee::log::Logger>("Example App", sink);
	logger->SetLevel(cee::log::Level::Trace);

	logger->Trace(CEE_SOURCE_LOCATION, "Hello, {}", "Trace!");
	logger->Debug("Hello, {}", "Debug!");
	logger->Info("Hello, Info!");
	logger->Warning("Hello, Warning!");
	logger->Error("Hello, Error!");
	logger->Critical("Hello, Critical!");

	return 0;
}

