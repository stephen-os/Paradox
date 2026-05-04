#pragma once

#include <cstdint>
#include <format>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>

namespace Paradox
{
	class LogFormatter : public spdlog::formatter
	{
	public:
		LogFormatter() = default;
		void format(const spdlog::details::log_msg& msg, spdlog::memory_buf_t& dest) override;
		std::unique_ptr<spdlog::formatter> clone() const override;

	private:
		std::string GetLevelColor(spdlog::level::level_enum level);
	};

	class Logger
	{
	public:
		enum class Type : uint8_t
		{
			Core = 0,
			Client
		};

		enum class Level : uint8_t
		{
			Trace = 0,
			Info,
			Warn,
			Error,
			Fatal
		};

		struct TagDetails
		{
			bool Enabled = true;
			Level LevelFilter = Level::Trace;
		};

	public:
		static Logger& Get();
		
		Logger(const Logger&) = delete;
		Logger& operator=(const Logger&) = delete;
		Logger(Logger&&) = delete;
		Logger& operator=(Logger&&) = delete;

		void Init();
		void Shutdown();

		std::shared_ptr<spdlog::logger>& GetEngineLogger() { return m_EngineLogger; }
		std::shared_ptr<spdlog::logger>& GetClientLogger() { return m_ClientLogger; }

		bool HasTag(const std::string& tag) const { return m_EnabledTags.find(tag) != m_EnabledTags.end(); }
		std::map<std::string, TagDetails>& EnabledTags() { return m_EnabledTags; }
		void SetDefaultTagSettings();

		template<typename... Args>
		void PrintMessage(Type type, Level level, std::format_string<Args...> format, Args&&... args);

		void PrintMessageInternal(Type type, Level level, std::string_view message);
		void PrintMessageTagInternal(Type type, Level level, std::string_view tag, std::string_view message);

		template<typename... Args>
		void PrintMessageTag(Type type, Level level, std::string_view tag, std::format_string<Args...> format, Args&&... args);

		template<typename... Args>
		void PrintAssertMessage(Type type, std::string_view prefix, std::format_string<Args...> message, Args&&... args);
		void PrintAssertMessage(Type type, std::string_view prefix);

		static const char* LevelToString(Level level)
		{
			switch (level)
			{
				case Level::Trace:		return "Trace";
				case Level::Info:		return "Info";
				case Level::Warn:		return "Warn";
				case Level::Error:		return "Error";
				case Level::Fatal:		return "Fatal";
			}
			return "";
		}

		static Level LevelFromString(std::string_view string)
		{
			if (string == "Trace")		return Level::Trace;
			if (string == "Info")		return Level::Info;
			if (string == "Warn")		return Level::Warn;
			if (string == "Error")		return Level::Error;
			if (string == "Fatal")	return Level::Fatal;
			return Level::Trace;
		}

	private:
		Logger() = default;
		~Logger();

		std::shared_ptr<spdlog::logger> m_EngineLogger;
		std::shared_ptr<spdlog::logger> m_ClientLogger;

		std::map<std::string, TagDetails> m_EnabledTags;
		static std::map<std::string, TagDetails> s_DefaultTagDetails;
	};
}

#define PX_LOGGER_INIT() ::Paradox::Logger::Get().Init() 
#define PX_LOGGER_SHUTDOWN() ::Paradox::Logger::Get().Shutdown()

#define PX_ENGINE_TRACE(...)  ::Paradox::Logger::Get().PrintMessage(::Paradox::Logger::Type::Core, ::Paradox::Logger::Level::Trace, __VA_ARGS__)
#define PX_ENGINE_INFO(...)   ::Paradox::Logger::Get().PrintMessage(::Paradox::Logger::Type::Core, ::Paradox::Logger::Level::Info, __VA_ARGS__)
#define PX_ENGINE_WARN(...)   ::Paradox::Logger::Get().PrintMessage(::Paradox::Logger::Type::Core, ::Paradox::Logger::Level::Warn, __VA_ARGS__)
#define PX_ENGINE_ERROR(...)  ::Paradox::Logger::Get().PrintMessage(::Paradox::Logger::Type::Core, ::Paradox::Logger::Level::Error, __VA_ARGS__)
#define PX_ENGINE_FATAL(...)  ::Paradox::Logger::Get().PrintMessage(::Paradox::Logger::Type::Core, ::Paradox::Logger::Level::Fatal, __VA_ARGS__)

#define PX_ENGINE_TRACE_TAG(tag, ...) ::Paradox::Logger::Get().PrintMessageTag(::Paradox::Logger::Type::Core, ::Paradox::Logger::Level::Trace, tag, __VA_ARGS__)
#define PX_ENGINE_INFO_TAG(tag, ...)  ::Paradox::Logger::Get().PrintMessageTag(::Paradox::Logger::Type::Core, ::Paradox::Logger::Level::Info, tag, __VA_ARGS__)
#define PX_ENGINE_WARN_TAG(tag, ...)  ::Paradox::Logger::Get().PrintMessageTag(::Paradox::Logger::Type::Core, ::Paradox::Logger::Level::Warn, tag, __VA_ARGS__)
#define PX_ENGINE_ERROR_TAG(tag, ...) ::Paradox::Logger::Get().PrintMessageTag(::Paradox::Logger::Type::Core, ::Paradox::Logger::Level::Error, tag, __VA_ARGS__)
#define PX_ENGINE_FATAL_TAG(tag, ...) ::Paradox::Logger::Get().PrintMessageTag(::Paradox::Logger::Type::Core, ::Paradox::Logger::Level::Fatal, tag, __VA_ARGS__)

#define PX_TRACE(...)  ::Paradox::Logger::Get().PrintMessage(::Paradox::Logger::Type::Client, ::Paradox::Logger::Level::Trace, __VA_ARGS__)
#define PX_INFO(...)   ::Paradox::Logger::Get().PrintMessage(::Paradox::Logger::Type::Client, ::Paradox::Logger::Level::Info, __VA_ARGS__)
#define PX_WARN(...)   ::Paradox::Logger::Get().PrintMessage(::Paradox::Logger::Type::Client, ::Paradox::Logger::Level::Warn, __VA_ARGS__)
#define PX_ERROR(...)  ::Paradox::Logger::Get().PrintMessage(::Paradox::Logger::Type::Client, ::Paradox::Logger::Level::Error, __VA_ARGS__)
#define PX_FATAL(...)  ::Paradox::Logger::Get().PrintMessage(::Paradox::Logger::Type::Client, ::Paradox::Logger::Level::Fatal, __VA_ARGS__)

#define PX_TRACE_TAG(tag, ...) ::Paradox::Logger::Get().PrintMessageTag(::Paradox::Logger::Type::Client, ::Paradox::Logger::Level::Trace, tag, __VA_ARGS__)
#define PX_INFO_TAG(tag, ...)  ::Paradox::Logger::Get().PrintMessageTag(::Paradox::Logger::Type::Client, ::Paradox::Logger::Level::Info, tag, __VA_ARGS__)
#define PX_WARN_TAG(tag, ...)  ::Paradox::Logger::Get().PrintMessageTag(::Paradox::Logger::Type::Client, ::Paradox::Logger::Level::Warn, tag, __VA_ARGS__)
#define PX_ERROR_TAG(tag, ...) ::Paradox::Logger::Get().PrintMessageTag(::Paradox::Logger::Type::Client, ::Paradox::Logger::Level::Error, tag, __VA_ARGS__)
#define PX_FATAL_TAG(tag, ...) ::Paradox::Logger::Get().PrintMessageTag(::Paradox::Logger::Type::Client, ::Paradox::Logger::Level::Fatal, tag, __VA_ARGS__)

namespace Paradox
{
	template<typename... Args>
	void Logger::PrintMessage(Type type, Level level, std::format_string<Args...> format, Args&&... args)
	{
		std::string formatted = std::format(format, std::forward<Args>(args)...);
		PrintMessageInternal(type, level, formatted);
	}

	template<typename... Args>
	void Logger::PrintMessageTag(Type type, Level level, std::string_view tag, std::format_string<Args...> format, Args&&... args)
	{
		std::string formatted = std::format(format, std::forward<Args>(args)...);
		PrintMessageTagInternal(type, level, tag, formatted);
	}

	template<typename... Args>
	void Logger::PrintAssertMessage(Type type, std::string_view prefix, std::format_string<Args...> message, Args&&... args)
	{
		std::string formatted = std::format(message, std::forward<Args>(args)...);
		PrintMessageInternal(type, Level::Error, std::format("{}: {}", prefix, formatted));
	}
}
