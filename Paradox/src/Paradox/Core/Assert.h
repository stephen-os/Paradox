#pragma once

#include <cstdio>
#include <cstdlib>

#ifdef _MSC_VER
    #define PX_DEBUGBREAK() __debugbreak()
#else
    #define PX_DEBUGBREAK() __builtin_trap()
#endif

namespace Paradox::Detail
{
    namespace AssertColors
    {
        constexpr const char* Reset = "\033[0m";
        constexpr const char* Gray = "\033[1;30m";
        constexpr const char* Red = "\033[31m";
        constexpr const char* LightGreen = "\033[1;32m";
    }

    inline void AssertFailed(const char* expr, const char* file, int line, const char* msg)
    {
        std::fprintf(stderr, "\n%s========== PARADOX ASSERT FAILED ==========%s\n", AssertColors::Red, AssertColors::Reset);
        std::fprintf(stderr, "%s  Expression:%s %s%s%s\n", AssertColors::Gray, AssertColors::Reset, AssertColors::LightGreen, expr, AssertColors::Reset);
        std::fprintf(stderr, "%s  Message:   %s %s%s%s\n", AssertColors::Gray, AssertColors::Reset, AssertColors::LightGreen, msg, AssertColors::Reset);
        std::fprintf(stderr, "%s  Location:  %s %s%s:%d%s\n", AssertColors::Gray, AssertColors::Reset, AssertColors::LightGreen, file, line, AssertColors::Reset);
        std::fprintf(stderr, "%s==============================================%s\n\n", AssertColors::Red, AssertColors::Reset);
        std::fflush(stderr);

        PX_DEBUGBREAK();
        std::abort();
    }
}

#ifdef PARADOX_DEBUG
    #define PX_ASSERT(expr, msg) \
        do { \
            if (!(expr)) { \
                ::Paradox::Detail::AssertFailed(#expr, __FILE__, __LINE__, msg); \
            } \
        } while (0)
#else
    #define PX_ASSERT(expr, msg) ((void)sizeof(expr))
#endif

#ifdef PARADOX_DEBUG
    #define PX_VERIFY(expr, msg) PX_ASSERT(expr, msg)
#else
    #define PX_VERIFY(expr, msg) ((void)(expr))
#endif

#define PX_CHECK(expr, msg) \
    do { \
        if (!(expr)) { \
            ::Paradox::Detail::AssertFailed(#expr, __FILE__, __LINE__, msg); \
        } \
    } while (0)
