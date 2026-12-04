
#include <iostream>
#include "heuristics.h"

using namespace std;
using namespace member4;

int main() {

    vector<Course> courses = {
        {1, "Mathematics", {101, 102}},
        {2, "Programming", {101, 103}},
        {3, "Database", {104, 105}}
    };

    vector<TimeSlot> slots = {
        {1, "Monday", "08:00", "10:00"},
        {2, "Tuesday", "08:00", "10:00"},
        {3, "Wednesday", "08:00", "10:00"}
    };

    vector<Room> rooms = {
        {1, "Room A", 30},
        {2, "Room B", 40}
    };

    vector<Assignment> assignments;

    cout << "===== MEMBER 4 TEST =====\n";

    cout << "\nLegal options:\n";

    for (const Course& course : courses) {
        cout << course.name << ": "
             << countLegalOptions(
                    course, courses, slots, rooms, assignments
                ) << endl;
    }

    int selected = selectMCVCourse(
        courses, slots, rooms, assignments
    );

    if (selected != -1) {
        cout << "\nMCV Selected: "
             << courses[selected].name << endl;
    }

    cout << "\nForward Checking: "
         << (forwardCheck(courses, slots, rooms, assignments)
             ? "SUCCESS" : "FAILURE") << endl;

    // Normal assignment test
    assignments.push_back({1, 1, 1});

    cout << "\nAfter assigning Mathematics:\n";

    cout << "Programming options: "
         << countLegalOptions(
                courses[1], courses, slots, rooms, assignments
            ) << endl;

    cout << "Forward Checking: "
         << (forwardCheck(courses, slots, rooms, assignments)
             ? "SUCCESS" : "FAILURE") << endl;

    // Failure detection test
    cout << "\n===== FAILURE DETECTION TEST =====\n";

vector<Course> failureCourses = {
    {1, "Programming", {101}},
    {2, "Mathematics", {101}},
    {3, "Database", {101}},
    {4, "Networking", {101}}
};

vector<Assignment> impossibleAssignments = {
    {2, 1, 1},
    {3, 2, 1},
    {4, 3, 1}
};

cout << "Programming options: "
     << countLegalOptions(
            failureCourses[0],
            failureCourses,
            slots,
            rooms,
            impossibleAssignments
        ) << endl;

cout << "Forward Checking: "
     << (forwardCheck(
            failureCourses,
            slots,
            rooms,
            impossibleAssignments
        ) ? "SUCCESS" : "FAILURE") << endl;

    return 0;
}
