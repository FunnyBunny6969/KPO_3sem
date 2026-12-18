#include "pch.h"
#include <cstring>
#include <random>
#include <windows.h>

extern "C" {

    short __stdcall str_len(const char* s) {
        if (!s) return 0;
        return static_cast<short>(std::strlen(s));
    }

    const char* __stdcall str_concat(const char* a, const char* b) {
        static char buffers[8][256];
        static int idx = 0;
        char* buf = buffers[idx];
        idx = (idx + 1) % 8;

        buf[0] = '\0';
        if (a) strncat_s(buf, 256, a, _TRUNCATE);
        if (b) strncat_s(buf, 256, b, _TRUNCATE);
        return buf;
    }

    char __stdcall char_at(const char* s, short pos) {
        if (!s || pos < 0) return '\0';
        size_t len = std::strlen(s);
        if (static_cast<size_t>(pos) >= len) return '\0';
        return s[pos];
    }

    short __stdcall rand_range(short min_v, short max_v) {
        static std::mt19937 gen(std::random_device{}());
        if (min_v > max_v) {
            short tmp = min_v; min_v = max_v; max_v = tmp;
        }
        std::uniform_int_distribution<int> dist(min_v, max_v);
        return static_cast<short>(dist(gen));
    }

    short __stdcall pause_ms(short ms) {
        if (ms > 0) Sleep(static_cast<DWORD>(ms));
        return 0;
    }
}
