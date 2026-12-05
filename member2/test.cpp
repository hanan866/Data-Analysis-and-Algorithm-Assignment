
#include "conflicts.h"

#include <iostream>
#include <vector>

using namespace std;

int main() {

    // Sample dataset: 6 courses
    vector<Course> courses = {
        {1, "Programming", {1, 2, 3}},
        {2, "Database", {2, 3, 4}},
        {3, "Mathematics", {5, 6}},
        {4, "Algorithms", {1, 2, 5}},
        {5, "Networking", {7}},
        {6, "Web Development", {4, 8}}
    };

    // Build matrix and graph
    vector<vector<int>> matrix = buildConflictMatrix(courses);
    vector<vector<int>> graph = buildConflictGraph(courses);

    // Display matrix and graph
    printConflictMatrix(courses, matrix);
    printConflictGraph(courses, graph);

    // Shared student details
    cout << "\n========== SHARED STUDENT DETAILS ==========\n";

    for (int i = 0; i < static_cast<int>(courses.size()); i++) {
        for (int j = i + 1; j < static_cast<int>(courses.size()); j++) {

            vector<int> shared = getSharedStudents(
                courses[i], courses[j]
            );

            if (!shared.empty()) {
                cout << courses[i].name << " and "
                     << courses[j].name << ": ";

                cout << "Shared student IDs: ";

                for (int id : shared) {
                    cout << id << " ";
                }

                cout << "\n";
            }
        }
    }

    // Conflict statistics
    cout << "\n========== CONFLICT STATISTICS ==========\n";

    cout << "Total conflict pairs: "
         << countTotalConflicts(matrix) << "\n";

    vector<int> degrees = getConflictDegrees(graph);

    cout << "\nConflict degree of each course:\n";

    for (int i = 0; i < static_cast<int>(courses.size()); i++) {
        cout << courses[i].name << ": " << degrees[i] << "\n";
    }

    // Most conflicted courses
    int maxDegree = 0;

    for (int degree : degrees) {
        if (degree > maxDegree) {
            maxDegree = degree;
        }
    }

    cout << "\nMost conflicted course(s):\n";

    if (maxDegree == 0) {
        cout << "No conflicts found.\n";
    } else {
        for (int i = 0; i < static_cast<int>(courses.size()); i++) {
            if (degrees[i] == maxDegree) {
                cout << courses[i].name
                     << " (degree: " << degrees[i] << ")\n";
            }
        }
    }

    // Isolated courses
    vector<int> isolated = getIsolatedCourses(graph);

    cout << "\nIsolated courses:\n";

    if (isolated.empty()) {
        cout << "None\n";
    } else {
        for (int index : isolated) {
            cout << courses[index].name << "\n";
        }
    }

    // Basic conflict tests
    cout << "\n========== CONFLICT TESTS ==========\n";

    cout << "Programming and Database: "
         << (hasConflict(courses[0], courses[1])
             ? "Conflict" : "No Conflict") << "\n";

    cout << "Programming and Mathematics: "
         << (hasConflict(courses[0], courses[2])
             ? "Conflict" : "No Conflict") << "\n";

    cout << "Networking and Mathematics: "
         << (hasConflict(courses[4], courses[2])
             ? "Conflict" : "No Conflict") << "\n";

    return 0;
}
