#ifndef MEMBER4_HEURISTICS_H
#define MEMBER4_HEURISTICS_H

#include <string>
#include <vector>

namespace member4 {

// Temporary standalone data structures.
// During integration, these can be adapted to the group's shared models.h.
struct Course {
    int id = 0;
    std::string name;
    std::vector<int> studentIds;
};

struct TimeSlot {
    int id = 0;
    std::string day;
    std::string startTime;
    std::string endTime;
};

struct Room {
    int id = 0;
    std::string name;
    int capacity = 0;
};

struct Assignment {
    int courseId = 0;
    int timeSlotId = 0;
    int roomId = 0;
};

// Counts legal (time slot, room) combinations for one course.
int countLegalOptions(
    const Course& course,
    const std::vector<Course>& courses,
    const std::vector<TimeSlot>& slots,
    const std::vector<Room>& rooms,
    const std::vector<Assignment>& assignments
);

// Returns the index in courses of the next unassigned course using MCV.
// Tie-breaks: most conflicting neighbors, then lowest course ID.
// Returns -1 if every course is already assigned.
int selectMCVCourse(
    const std::vector<Course>& courses,
    const std::vector<TimeSlot>& slots,
    const std::vector<Room>& rooms,
    const std::vector<Assignment>& assignments
);

// Returns false if any unassigned course has no legal combination.
bool forwardCheck(
    const std::vector<Course>& courses,
    const std::vector<TimeSlot>& slots,
    const std::vector<Room>& rooms,
    const std::vector<Assignment>& assignments
);

} // namespace member4

#endif
