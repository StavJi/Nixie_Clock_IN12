#pragma once

#include <cstdio>

// Minimal test support, so the tests need nothing but a compiler.
struct TestCase {
    TestCase(const char* caseName, void (*function)()) : name(caseName), run(function), next(first) {
        first = this;
    }
    const char* name;
    void (*run)();
    TestCase* next;
    inline static TestCase* first = nullptr;
    inline static int failures = 0;
};

#define TEST(name)                                  \
    static void name();                             \
    static TestCase name##_registration(#name, name); \
    static void name()

#define CHECK(condition)                                                          \
    do {                                                                          \
        if (!(condition)) {                                                       \
            ++TestCase::failures;                                                 \
            std::printf("  %s:%d: failed: %s\n", __FILE__, __LINE__, #condition); \
        }                                                                         \
    } while (false)
