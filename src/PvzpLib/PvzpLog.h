#ifndef PVZP_PVZPLIB_PVZPLOG_H
#define PVZP_PVZPLIB_PVZPLOG_H

#include <cstdint>
#include <cstdio>
#include <ctime>
#include <format>
#include <string_view>

template<typename... Args>
void PvzpLogLn(std::format_string<Args...> theFmt, Args&&... theArgs)
{
    auto msg = std::vformat(theFmt.get(), std::make_format_args(theArgs...));
    std::printf("[PvZPortable] %s\n", msg.c_str());
}

template<typename... Args>
void PvzpTraceWithoutSpamming(std::format_string<Args...> theFmt, Args&&... theArgs)
{
    static uint64_t gLastTraceTime = 0LL;
    uint64_t aTime = std::time(nullptr);
    if (aTime <= gLastTraceTime)
        return;

    gLastTraceTime = aTime;
    auto msg = std::vformat(theFmt.get(), std::make_format_args(theArgs...));
    std::printf("[PvZPortable] %s\n", msg.c_str());
}

#endif // PVZP_PVZPLIB_PVZPLOG_H
