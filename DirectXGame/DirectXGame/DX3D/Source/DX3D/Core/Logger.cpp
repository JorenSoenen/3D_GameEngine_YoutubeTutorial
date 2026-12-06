#include <DX3D/Core/Logger.h>
#include <iostream>

dx3d::Logger::Logger(LogLevel logLevel)
	: m_LogLevel{ logLevel }
{
	std::clog << "PardCode | C++ 3D Game Tutorial Series\n";
	std::clog << "--------------------------------------\n";
}

dx3d::Logger::~Logger() {

}

void dx3d::Logger::Log(LogLevel level, const char* message) const {
	auto logLevelToString = [](LogLevel level) {
		switch (level) {
		case dx3d::Logger::LogLevel::Error: return "Error";
		case dx3d::Logger::LogLevel::Warning: return "Warning";
		case dx3d::Logger::LogLevel::Info: return "Info";
		default: return "Unknown";
		}
	};

	if (level > m_LogLevel) return;
	std::clog << "[DX3D " << logLevelToString(level) << "]: " << message << "\n";
}
