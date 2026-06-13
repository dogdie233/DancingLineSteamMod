#pragma once

enum class LogLevel {
    Verbose = 0,
    Info    = 1,
    Warn    = 2,
    Error   = 3,
    Fatal   = 4
};

// 初始化日志系统。logFilePath 为日志文件路径，传 nullptr 则只输出到 stdout 和 DebugOutput。
void LogInit(const char* logFilePath);

// 关闭日志系统，等待所有待写入日志刷盘后退出。
void LogShutdown();

// 核心日志函数。推荐使用下面的宏。
void LogWrite(LogLevel level, const char* format, ...);

// 便捷宏
#define LOG_VERBOSE(fmt, ...) LogWrite(LogLevel::Verbose, fmt, ##__VA_ARGS__)
#define LOG_INFO(fmt, ...)    LogWrite(LogLevel::Info,    fmt, ##__VA_ARGS__)
#define LOG_WARN(fmt, ...)    LogWrite(LogLevel::Warn,    fmt, ##__VA_ARGS__)
#define LOG_ERROR(fmt, ...)   LogWrite(LogLevel::Error,   fmt, ##__VA_ARGS__)
#define LOG_FATAL(fmt, ...)   LogWrite(LogLevel::Fatal,   fmt, ##__VA_ARGS__)
