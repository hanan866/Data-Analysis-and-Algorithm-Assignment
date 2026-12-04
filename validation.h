
#ifndef VALIDATION_H
#define VALIDATION_H

#include <iostream>
#include <vector>
#include "models.h"
#include "conflicts.h"

using namespace std;

// Independently checks whether the final timetable is valid.
inline bool validateSchedule(
    const vector<Course>& courses,
    const vector<Room>& rooms,
    const vector<TimeSlot>& slots,
    const vector<Assignment>& assignments
) {
    // Reject empty input datasets.
    if (courses.empty() || rooms.empty() || slots.empty()) {
        cout << "Validation failed: Input dataset is empty.\n";
        return false;
    }

    // Every course must have exactly one assignment.
    if (assignments.size() != courses.size()) {
        cout << "Validation failed: Not every course is scheduled exactly once.\n";
        return false;
    }

    for (size_t i = 0; i < assignments.size(); ++i) {
        const Assignment& a = assignments[i];

        const Course* course = nullptr;
        const Room* room = nullptr;
        bool slotExists = false;

        // Find the assigned course.
        for (const Course& c : courses) {
            if (c.id == a.courseId) {
                course = &c;
                break;
            }
        }

        // Find the assigned room.
        for (const Room& r : rooms) {
            if (r.id == a.roomId) {
                room = &r;
                break;
            }
        }

        // Check whether the time slot exists.
        for (const TimeSlot& s : slots) {
            if (s.id == a.timeSlotId) {
                slotExists = true;
                break;
            }
        }

        if (course == nullptr || room == nullptr || !slotExists) {
            cout << "Validation failed: Invalid course, room, or time slot ID.\n";
            return false;
        }

        // Check room capacity.
        if (static_cast<int>(course->studentIds.size()) > room->capacity) {
            cout << "Validation failed: Room capacity exceeded.\n";
            return false;
        }

        // Check duplicate assignments and scheduling conflicts.
        for (size_t j = i + 1; j < assignments.size(); ++j) {
            const Assignment& other = assignments[j];

            // A course cannot be scheduled more than once.
            if (a.courseId == other.courseId) {
                cout << "Validation failed: A course is scheduled more than once.\n";
                return false;
            }

            // A room cannot host two exams at the same time.
            if (a.timeSlotId == other.timeSlotId &&
                a.roomId == other.roomId) {
                cout << "Validation failed: Room double-booking detected.\n";
                return false;
            }

            // Courses sharing students cannot run simultaneously.
            if (a.timeSlotId == other.timeSlotId) {
                const Course* otherCourse = nullptr;

                for (const Course& c : courses) {
                    if (c.id == other.courseId) {
                        otherCourse = &c;
                        break;
                    }
                }

                if (otherCourse == nullptr) {
                    cout << "Validation failed: Unknown course in assignment.\n";
                    return false;
                }

                if (haveConflict(*course, *otherCourse)) {
                    cout << "Validation failed: Student exam conflict detected.\n";
                    return false;
                }
            }
        }
    }

    // Check that every course appears in the assignments.
    for (const Course& course : courses) {
        bool found = false;

        for (const Assignment& a : assignments) {
            if (a.courseId == course.id) {
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Validation failed: A course is missing.\n";
            return false;
        }
    }

    cout << "Validation passed: The timetable is valid!\n";
    return true;
}

#endif
