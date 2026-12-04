#include <iostream>
#include <vector>
#include "validation.h"

using namespace std;

bool runTest(const string& testName, bool result, bool expected) {
    bool passed = (result == expected);

    cout << (passed ? "[PASS] " : "[FAIL] ")
         << testName << '\n';

    return passed;
}

int main() {
    vector<Course> courses = {
        {101, "Mathematics", {1, 2}},
        {102, "Programming", {2, 3}}
    };

    vector<Room> rooms = {
        {1, "Room A", 3},
        {2, "Room B", 3}
    };

    vector<TimeSlot> slots = {
        {1, "Monday", "08:00", "10:00"},
        {2, "Monday", "10:30", "12:30"}
    };

    int passed = 0;
    int total = 4;

    // Valid: the two courses share a student, so they use different slots.
    vector<Assignment> validSchedule = {
        {101, 1, 1},
        {102, 2, 1}
    };
    if (runTest("Accepts a valid timetable",
                validateSchedule(courses, rooms, slots, validSchedule), true)) {
        ++passed;
    }

    // Invalid: both exams use the same room at the same time.
    vector<Assignment> roomConflict = {
        {101, 1, 1},
        {102, 1, 1}
    };
    if (runTest("Rejects room double-booking",
                validateSchedule(courses, rooms, slots, roomConflict), false)) {
        ++passed;
    }

    // Invalid: the courses share student 2 but run at the same time.
    vector<Assignment> studentConflict = {
        {101, 1, 1},
        {102, 1, 2}
    };
    if (runTest("Rejects shared-student exam conflict",
                validateSchedule(courses, rooms, slots, studentConflict), false)) {
        ++passed;
    }

    // Invalid: one course is missing.
    vector<Assignment> missingCourse = {
        {101, 1, 1}
    };
    if (runTest("Rejects a missing course",
                validateSchedule(courses, rooms, slots, missingCourse), false)) {
        ++passed;
    }

    cout << "\nTests passed: " << passed << " / " << total << '\n';
    return (passed == total) ? 0 : 1;
}