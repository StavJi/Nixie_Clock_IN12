#include "check.hpp"

int main() {
    int count = 0;
    for (TestCase* test = TestCase::first; test; test = test->next, ++count) {
        std::printf("%s\n", test->name);
        test->run();
    }
    std::printf("%d tests, %d failed checks\n", count, TestCase::failures);
    return TestCase::failures ? 1 : 0;
}
