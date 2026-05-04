#include "pxpch.h"

#include "Logger.h"

#include <filesystem>

namespace Paradox
{
	std::map<std::string, Logger::TagDetails> Logger::s_DefaultTagDetails = {
		{ "",        TagDetails{ true, Level::Trace } },
		{ "Core",    TagDetails{ true, Level::Trace } },
	};

	Logger& Logger::Get()
	{
		static Logger instance;
		return instance;
	}

	Logger::~Logger()
	{
		Shutdown();
	}

	namespace LogColors
	{
		constexpr const char* Reset = "\033[0m";
		constexpr const char* Gray = "\033[1;30m";

		constexpr const char* LightGreen = "\033[1;32m";
		constexpr const char* LightBlue = "\033[1;34m";

		constexpr const char* Blue = "\033[34m";
		constexpr const char* Green = "\033[32m";
		constexpr const char* Yellow = "\033[33m";
		constexpr const char* Red = "\033[31m";
		constexpr const char* Purple = "\033[35m";
	}

	static const char* GetLevelColor(Logger::Level level)
	{
		switch (level)
		{
			case Logger::Level::Trace:		return LogColors::Blue;
			case Logger::Level::Info:		return LogColors::Green;
			case Logger::Level::Warn:		return LogColors::Yellow;
			case Logger::Level::Error:		return LogColors::Red;
			case Logger::Level::Fatal:		return LogColors::Purple;
			default:						return LogColors::Reset;
		}
	}

	std::unique_ptr<spdlog::formatter> LogFormatter::clone() const
	{
		return std::make_unique<LogFormatter>();
	}

	void LogFormatter::format(const spdlog::details::log_msg& msg, spdlog::memory_buf_t& dest)
	{
		std::string loggerName(msg.logger_name.data(), msg.logger_name.size());

		auto time = std::chrono::system_clock::to_time_t(msg.time);
		auto tm = spdlog::details::os::localtime(time);

		fmt::format_to(
			std::back_inserter(dest),
			"{}[{}{:02d}:{:02d}:{:02d}{}] "
			"{}[{}{}{}] "
			"{}\n",
			LogColors::Reset, LogColors::Gray, tm.tm_hour, tm.tm_min, tm.tm_sec, LogColors::Reset,
			LogColors::Reset, LogColors::LightGreen, loggerName, LogColors::Reset,
			msg.payload
		);
	}

	std::string LogFormatter::GetLevelColor(spdlog::level::level_enum level)
	{
		switch (level)
		{
			case spdlog::level::trace:    return LogColors::Blue;
			case spdlog::level::debug:    return LogColors::Reset;
			case spdlog::level::info:     return LogColors::Green;
			case spdlog::level::warn:     return LogColors::Yellow;
			case spdlog::level::err:      return LogColors::Red;
			case spdlog::level::critical: return LogColors::Purple;
			default:                      return LogColors::Reset;
		}
	}

	// Logger

	void Logger::Init()
	{
		std::string logsDirectory = "logs";
		if (!std::filesystem::exists(logsDirectory))
			std::filesystem::create_directories(logsDirectory);

		std::vector<spdlog::sink_ptr> coreSinks = {
			std::make_shared<spdlog::sinks::basic_file_sink_mt>("logs/PARADOX.log", true),
			std::make_shared<spdlog::sinks::stdout_color_sink_mt>()
		};

		std::vector<spdlog::sink_ptr> clientSinks = {
			std::make_shared<spdlog::sinks::basic_file_sink_mt>("logs/APP.log", true),
			std::make_shared<spdlog::sinks::stdout_color_sink_mt>()
		};

		coreSinks[0]->set_pattern("[%T] [%n] %v");
		clientSinks[0]->set_pattern("[%T] [%n] %v");

		coreSinks[1]->set_formatter(std::make_unique<LogFormatter>());
		clientSinks[1]->set_formatter(std::make_unique<LogFormatter>());

		m_EngineLogger = std::make_shared<spdlog::logger>("Paradox", coreSinks.begin(), coreSinks.end());
		m_EngineLogger->set_level(spdlog::level::trace);
		m_EngineLogger->flush_on(spdlog::level::err);

		m_ClientLogger = std::make_shared<spdlog::logger>("App", clientSinks.begin(), clientSinks.end());
		m_ClientLogger->set_level(spdlog::level::trace);
		m_ClientLogger->flush_on(spdlog::level::err);

		spdlog::register_logger(m_EngineLogger);
		spdlog::register_logger(m_ClientLogger);

		SetDefaultTagSettings();
	}

	void Logger::Shutdown()
	{
		if (m_EngineLogger)
			m_EngineLogger->flush();
		if (m_ClientLogger)
			m_ClientLogger->flush();

		spdlog::shutdown();
	}

	void Logger::SetDefaultTagSettings()
	{
		m_EnabledTags = s_DefaultTagDetails;
	}

	void Logger::PrintMessageInternal(Type type, Level level, std::string_view message)
	{
		auto& detail = m_EnabledTags[""];
		if (!detail.Enabled || detail.LevelFilter > level)
			return;

		auto& logger = (type == Type::Core) ? GetEngineLogger() : GetClientLogger();
		const char* levelColor = GetLevelColor(level);
		const char* levelStr = LevelToString(level);

		std::string payload = fmt::format(
			"{}[{}{}{}] {}{}{}",
			LogColors::Reset, levelColor, levelStr, LogColors::Reset,
			LogColors::Gray, message, LogColors::Reset
		);

		logger->trace("{}", payload);
	}

	void Logger::PrintMessageTagInternal(Type type, Level level, std::string_view tag, std::string_view message)
	{
		auto& detail = m_EnabledTags[std::string(tag)];
		if (!detail.Enabled || detail.LevelFilter > level)
			return;

		auto& logger = (type == Type::Core) ? GetEngineLogger() : GetClientLogger();
		const char* levelColor = GetLevelColor(level);
		const char* levelStr = LevelToString(level);

		std::string payload = fmt::format(
			"{}[{}{}{}] {}[{}{}{}] {}{}{}",
			LogColors::Reset, LogColors::LightBlue, tag, LogColors::Reset,
			LogColors::Reset, levelColor, levelStr, LogColors::Reset,
			LogColors::Gray, message, LogColors::Reset
		);

		logger->trace("{}", payload);
	}

	void Logger::PrintAssertMessage(Type type, std::string_view prefix)
	{
		auto& logger = (type == Type::Core) ? GetEngineLogger() : GetClientLogger();
		std::string payload = fmt::format(
			"{}[{}{}{}] {}{}{}",
			LogColors::Reset, LogColors::Red, "Error", LogColors::Reset,
			LogColors::Gray, prefix, LogColors::Reset
		);
		logger->trace("{}", payload);
	}
}
