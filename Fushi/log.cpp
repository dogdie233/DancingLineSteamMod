#include "log.h"

#include <windows.h>
#include <cstdio>
#include <cstdarg>
#include <ctime>
#include <string>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>
#include <chrono>

// ============================================================================
// 内部状态
// ============================================================================

static std::mutex              g_logMutex;
static std::condition_variable g_logCv;
static std::queue<std::string> g_logQueue;
static std::atomic<bool>       g_logRunning{false};
static std::thread             g_logThread;
static FILE*                   g_logFile = nullptr;
static bool                    g_logInitialized = false;

// ============================================================================
// 辅助函数
// ============================================================================

static const char* LevelToPrefix(LogLevel level) {
    switch (level) {
        case LogLevel::Verbose: return "VERB";
        case LogLevel::Info:    return "INFO";
        case LogLevel::Warn:    return "WARN";
        case LogLevel::Error:   return "ERROR";
        case LogLevel::Fatal:   return "FATAL";
        default:                return "????";
    }
}

// 安全写入到 stdout（控制台可能不存在，不能直接崩溃）
static void WriteStdout(const char* text) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (h && h != INVALID_HANDLE_VALUE) {
        DWORD written;
        WriteConsoleA(h, text, (DWORD)strlen(text), &written, nullptr);
    }
}

// ============================================================================
// 后台工作线程
// ============================================================================

static void LogWorker() {
    while (g_logRunning.load(std::memory_order_acquire)) {
        std::string msg;
        {
            std::unique_lock<std::mutex> lock(g_logMutex);
            g_logCv.wait(lock, [] {
                return !g_logQueue.empty() ||
                       !g_logRunning.load(std::memory_order_acquire);
            });

            if (!g_logRunning.load(std::memory_order_acquire) && g_logQueue.empty())
                break;

            if (!g_logQueue.empty()) {
                msg = std::move(g_logQueue.front());
                g_logQueue.pop();
            }
        }

        if (!msg.empty()) {
            // 1. stdout
            WriteStdout(msg.c_str());

            // 2. Debug 输出 (OutputDebugString 本身是非阻塞的)
            OutputDebugStringA(msg.c_str());

            // 3. 日志文件
            if (g_logFile) {
                fwrite(msg.c_str(), 1, msg.size(), g_logFile);
                fflush(g_logFile);
            }
        }
    }

    // 退出前刷空队列中剩余的消息
    {
        std::lock_guard<std::mutex> lock(g_logMutex);
        while (!g_logQueue.empty()) {
            const auto& msg = g_logQueue.front();
            WriteStdout(msg.c_str());
            OutputDebugStringA(msg.c_str());
            if (g_logFile) {
                fwrite(msg.c_str(), 1, msg.size(), g_logFile);
                fflush(g_logFile);
            }
            g_logQueue.pop();
        }
    }
}

// ============================================================================
// 公开接口
// ============================================================================

void LogInit(const char* logFilePath) {
    if (g_logInitialized) return;

    // 打开日志文件
    if (logFilePath && logFilePath[0]) {
        g_logFile = fopen(logFilePath, "a");
    }

    g_logInitialized = true;
    g_logRunning.store(true, std::memory_order_release);
    g_logThread = std::thread(LogWorker);

    LOG_INFO("===== Log system initialized =====");
}

void LogShutdown() {
    if (!g_logInitialized) return;

    LOG_INFO("===== Log system shutting down =====");

    g_logInitialized = false;
    g_logRunning.store(false, std::memory_order_release);
    g_logCv.notify_one();

    if (g_logThread.joinable()) {
        g_logThread.join();
    }

    if (g_logFile) {
        fclose(g_logFile);
        g_logFile = nullptr;
    }
}

void LogWrite(LogLevel level, const char* format, ...) {
    if (!g_logInitialized) return;

    // ---- 时间戳 ----
    auto now = std::chrono::system_clock::now();
    auto time_t_now = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                  now.time_since_epoch()) % 1000;

    struct tm timeinfo;
    localtime_s(&timeinfo, &time_t_now);

    char timeBuf[32];
    strftime(timeBuf, sizeof(timeBuf), "%Y-%m-%d %H:%M:%S", &timeinfo);

    // ---- 组装消息 ----
    // 格式: [2026-06-13 14:30:00.123] [INFO] message\n
    char msgBuf[4096];
    int offset = snprintf(msgBuf, sizeof(msgBuf), "[%s.%03lld] [%s] ",
                          timeBuf, ms.count(), LevelToPrefix(level));
    if (offset < 0 || offset >= (int)sizeof(msgBuf)) return;

    va_list args;
    va_start(args, format);
    vsnprintf(msgBuf + offset, sizeof(msgBuf) - offset, format, args);
    va_end(args);

    // 确保以换行结尾
    size_t len = strlen(msgBuf);
    if (len + 2 <= sizeof(msgBuf) && (len == 0 || msgBuf[len - 1] != '\n')) {
        msgBuf[len]     = '\n';
        msgBuf[len + 1] = '\0';
    }

    // ---- 推入队列（轻量锁，不阻塞 I/O） ----
    {
        std::lock_guard<std::mutex> lock(g_logMutex);
        g_logQueue.emplace(msgBuf);
    }
    g_logCv.notify_one();
}
