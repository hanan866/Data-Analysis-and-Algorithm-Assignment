#include "heuristics.h"

#include <algorithm>
#include <limits>
#include <unordered_set>

namespace member4 {
namespace {

bool isAssigned(int courseId, const std::vector<Assignment>& assignments) {
    for (const Assignment& assignment : assignments) {
        if (assignment.courseId == courseId) {
            return true;
        }
    }
    return false;
}

bool shareStudents(const Course& first, const Course& second) {
    for (int studentId : first.studentIds) {
        if (std::find(second.studentIds.begin(),
                      second.studentIds.end(),
                      studentId) != second.studentIds.end()) {
            return true;
        }
    }
    return false;
}

const Course* findCourse(int courseId, const std::vector<Course>& courses) {
    for (const Course& course : courses) {
        if (course.id == courseId) {
            return &course;
        }
    }
    return nullptr;
}

bool isLegalCombination(
    const Course& course,
    const TimeSlot& slot,
    const Room& room,
    const std::vector<Course>& courses,
    const std::vector<Assignment>& assignments) {

    // A course cannot be placed in a room that is too small.
    if (static_cast<int>(course.studentIds.size()) > room.capacity) {
        return false;
    }

    for (const Assignment& existing : assignments) {
        // Two exams cannot use the same room in the same time slot.
        if (existing.timeSlotId == slot.id &&
            existing.roomId == room.id) {
            return false;
        }

        // Courses sharing students cannot be scheduled at the same time.
        if (existing.timeSlotId == slot.id) {
            const Course* other = findCourse(existing.courseId, courses);
            if (other != nullptr && shareStudents(course, *other)) {
                return false;
            }
        }
    }

    return true;
}

int countConflictingNeighbors(
    const Course& course,
    const std::vector<Course>& courses,
    const std::vector<Assignment>& assignments) {

    int count = 0;

    for (const Course& other : courses) {
        if (other.id != course.id &&
            !isAssigned(other.id, assignments) &&
            shareStudents(course, other)) {
            ++count;
        }
    }

    return count;
}

} // namespace

int countLegalOptions(
    const Course& course,
    const std::vector<Course>& courses,
    const std::vector<TimeSlot>& slots,
    const std::vector<Room>& rooms,
    const std::vector<Assignment>& assignments) {

    int count = 0;

    for (const TimeSlot& slot : slots) {
        for (const Room& room : rooms) {
            if (isLegalCombination(course, slot, room, courses, assignments)) {
                ++count;
            }
        }
    }

    return count;
}

int selectMCVCourse(
    const std::vector<Course>& courses,
    const std::vector<TimeSlot>& slots,
    const std::vector<Room>& rooms,
    const std::vector<Assignment>& assignments) {

    int bestIndex = -1;
    int bestOptionCount = std::numeric_limits<int>::max();
    int bestNeighborCount = -1;
    int bestCourseId = std::numeric_limits<int>::max();

    for (std::size_t i = 0; i < courses.size(); ++i) {
        const Course& course = courses[i];

        if (isAssigned(course.id, assignments)) {
            continue;
        }

        const int optionCount =
            countLegalOptions(course, courses, slots, rooms, assignments);
        const int neighborCount =
            countConflictingNeighbors(course, courses, assignments);

        if (optionCount < bestOptionCount ||
            (optionCount == bestOptionCount &&
             neighborCount > bestNeighborCount) ||
            (optionCount == bestOptionCount &&
             neighborCount == bestNeighborCount &&
             course.id < bestCourseId)) {

            bestIndex = static_cast<int>(i);
            bestOptionCount = optionCount;
            bestNeighborCount = neighborCount;
            bestCourseId = course.id;
        }
    }

    return bestIndex;
}

bool forwardCheck(
    const std::vector<Course>& courses,
    const std::vector<TimeSlot>& slots,
    const std::vector<Room>& rooms,
    const std::vector<Assignment>& assignments) {

    for (const Course& course : courses) {
        if (isAssigned(course.id, assignments)) {
            continue;
        }

        if (countLegalOptions(course, courses, slots, rooms, assignments) == 0) {
            return false;
        }
    }

    return true;
}

} // namespace member4
