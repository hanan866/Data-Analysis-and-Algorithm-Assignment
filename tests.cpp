#include <iostream>
#include <vector>
#include "validation.h"
#include "scheduler.h"

using namespace std;

bool runTest(const string& testName, bool result, bool expected) {
    bool passed = (result == expected);

    cout << (passed ? "[PASS] " : "[FAIL] ")
         << testName << '\n';

    return passed;
}

int main() {
    int passed = 0;
    int total = 8;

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

    // 1. Valid timetable: shared students use different time slots.
    vector<Assignment> validSchedule = {
        {101, 1, 1},
        {102, 2, 1}
    };

    if (runTest("Accepts a valid timetable",
                validateSchedule(courses, rooms, slots, validSchedule), true)) {
        ++passed;
    }

    // 2. Invalid: two exams use the same room at the same time.
    vector<Assignment> roomConflict = {
        {101, 1, 1},
        {102, 1, 1}
    };

    if (runTest("Rejects room double-booking",
                validateSchedule(courses, rooms, slots, roomConflict), false)) {
        ++passed;
    }

    // 3. Invalid: shared student has two exams at the same time.
    vector<Assignment> studentConflict = {
        {101, 1, 1},
        {102, 1, 2}
    };

    if (runTest("Rejects shared-student exam conflict",
                validateSchedule(courses, rooms, slots, studentConflict), false)) {
        ++passed;
    }

    // 4. Invalid: one course is missing.
    vector<Assignment> missingCourse = {
        {101, 1, 1}
    };

    if (runTest("Rejects a missing course",
                validateSchedule(courses, rooms, slots, missingCourse), false)) {
        ++passed;
    }

    // 5. No shared students: both courses may run at the same time
    // in different rooms.
    vector<Course> independentCourses = {
        {201, "History", {10, 11}},
        {202, "Geography", {12, 13}}
    };

    vector<Assignment> sameTimeSchedule = {
        {201, 1, 1},
        {202, 1, 2}
    };

    if (runTest("Accepts courses with no shared students at the same time",
                validateSchedule(independentCourses, rooms, slots,
                                sameTimeSchedule), true)) {
        ++passed;
    }

    // 6. Invalid: room capacity is smaller than the course's enrollment.
    vector<Room> smallRooms = {
        {1, "Small Room", 1}
    };

    vector<Assignment> tooSmallRoom = {
        {101, 1, 1},
        {102, 2, 1}
    };

    if (runTest("Rejects a room that is too small",
                validateSchedule(courses, smallRooms, slots,
                                tooSmallRoom), false)) {
        ++passed;
    }

    // 7. Unsatisfiable: two courses share a student, but only one
    // time slot and one room are available.
    vector<TimeSlot> oneSlot = {
        {1, "Monday", "08:00", "10:00"}
    };

    vector<Room> oneRoom = {
        {1, "Room A", 3}
    };

    vector<Assignment> generatedSchedule;

    if (runTest("Reports failure for an unsatisfiable scheduling problem",
                scheduleCourses(courses, oneSlot, oneRoom,
                               generatedSchedule), false)) {
        ++passed;
    }

    // 8. Empty input should not produce a schedule.
    vector<Course> emptyCourses;
    vector<Assignment> emptyAssignments;

    if (runTest("Rejects empty input",
                scheduleCourses(emptyCourses, slots, rooms,
                               emptyAssignments), false)) {
        ++passed;
    }

    cout << "\nTests passed: " << passed << " / " << total << '\n';
    return (passed == total) ? 0 : 1;
}