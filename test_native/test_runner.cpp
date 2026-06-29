// Minimal, dependency-free test runner for Windows users without PlatformIO.
// Compile with any g++ (MinGW-w64 / w64devkit) - see README "Run unit tests
// on Windows" section. Mirrors the same cases as the canonical PlatformIO
// Unity suite, so either toolchain proves the same thing.
#include <iostream>
#include <string>
#include "../ServoTDD/src/ServoController.h"
#include "MockServoDriver.h"

static int g_failures = 0;
static int g_total = 0;

#define CHECK(cond, msg)                                                     \
    do {                                                                     \
        g_total++;                                                          \
        if (!(cond)) {                                                       \
            g_failures++;                                                    \
            std::cout << "[FAIL] " << __func__ << ": " << msg << "\n";       \
        }                                                                     \
    } while (0)

void test_begin_attaches_driver()
{
    MockServoDriver m; ServoController c(m, 0, 180);
    c.begin();
    CHECK(m.isAttached(), "expected attached after begin()");
    CHECK(m.attachCallCount == 1, "expected attach() called exactly once");
}

void test_end_detaches_driver()
{
    MockServoDriver m; ServoController c(m, 0, 180);
    c.begin(); c.end();
    CHECK(!m.isAttached(), "expected detached after end()");
    CHECK(m.detachCallCount == 1, "expected detach() called exactly once");
}

void test_setAngle_ignored_when_not_attached()
{
    MockServoDriver m; ServoController c(m, 0, 180);
    c.setAngle(90);
    CHECK(m.writeAngleCallCount == 0, "expected no write before begin()");
}

void test_setAngle_within_range_passes_through()
{
    MockServoDriver m; ServoController c(m, 0, 180);
    c.begin(); c.setAngle(90);
    CHECK(m.lastWrittenAngle == 90, "expected driver to receive 90");
    CHECK(c.currentAngle() == 90, "expected currentAngle() == 90");
}

void test_setAngle_clamps_above_max()
{
    MockServoDriver m; ServoController c(m, 0, 180);
    c.begin(); c.setAngle(999);
    CHECK(m.lastWrittenAngle == 180, "expected clamp to 180");
}

void test_setAngle_clamps_below_min()
{
    MockServoDriver m; ServoController c(m, 0, 180);
    c.begin(); c.setAngle(-50);
    CHECK(m.lastWrittenAngle == 0, "expected clamp to 0");
}

void test_setAngle_does_not_rewrite_unchanged_angle()
{
    MockServoDriver m; ServoController c(m, 0, 180);
    c.begin(); c.setAngle(45); c.setAngle(45);
    CHECK(m.writeAngleCallCount == 1, "expected only 1 write for repeated same angle");
}

void test_currentAngle_defaults_to_minAngle_before_any_move()
{
    MockServoDriver m; ServoController c(m, 0, 180);
    CHECK(c.currentAngle() == 0, "expected default currentAngle() == 0");
}

void test_first_move_to_default_angle_still_writes_driver()
{
    MockServoDriver m; ServoController c(m, 0, 180);
    c.begin(); c.setAngle(0);
    CHECK(m.writeAngleCallCount == 1, "expected first move to 0 to still write");
    CHECK(m.lastWrittenAngle == 0, "expected driver to receive 0");
}

int main()
{
    test_begin_attaches_driver();
    test_end_detaches_driver();
    test_setAngle_ignored_when_not_attached();
    test_setAngle_within_range_passes_through();
    test_setAngle_clamps_above_max();
    test_setAngle_clamps_below_min();
    test_setAngle_does_not_rewrite_unchanged_angle();
    test_currentAngle_defaults_to_minAngle_before_any_move();
    test_first_move_to_default_angle_still_writes_driver();

    std::cout << "\n" << (g_total - g_failures) << "/" << g_total << " checks passed\n";
    if (g_failures == 0) {
        std::cout << "ALL TESTS PASSED\n";
        return 0;
    }
    std::cout << g_failures << " CHECK(S) FAILED\n";
    return 1;
}
