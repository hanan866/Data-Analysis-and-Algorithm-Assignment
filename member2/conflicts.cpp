
#include "conflicts.h"

#include <iostream>
#include <unordered_set>
#include <algorithm>

using namespace std;

// Return unique shared student IDs
vector<int> getSharedStudents(
    const Course& courseA,
    const Course& courseB
) {
    unordered_set<int> studentsA(
        courseA.studentIds.begin(),
        courseA.studentIds.end()
    );

    unordered_set<int> added;
    vector<int> shared;

    for (int id : courseB.studentIds) {
        if (studentsA.count(id) && !added.count(id)) {
            shared.push_back(id);
            added.insert(id);
        }
    }

    sort(shared.begin(), shared.end());
    return shared;
}

// Check whether two courses share at least one student
bool hasConflict(const Course& courseA, const Course& courseB) {
    unordered_set<int> studentsA(
        courseA.studentIds.begin(),
        courseA.studentIds.end()
    );

    for (int id : courseB.studentIds) {
        if (studentsA.count(id)) {
            return true;
        }
    }

    return false;
}

// Build conflict matrix
vector<vector<int>> buildConflictMatrix(
    const vector<Course>& courses
) {
    int n = static_cast<int>(courses.size());

    vector<vector<int>> matrix(n, vector<int>(n, 0));

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (hasConflict(courses[i], courses[j])) {
                matrix[i][j] = 1;
                matrix[j][i] = 1;
            }
        }
    }

    return matrix;
}

// Build conflict graph using adjacency lists
// Neighbors are indexes in the courses vector
vector<vector<int>> buildConflictGraph(
    const vector<Course>& courses
) {
    int n = static_cast<int>(courses.size());

    vector<vector<int>> graph(n);

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (hasConflict(courses[i], courses[j])) {
                graph[i].push_back(j);
                graph[j].push_back(i);
            }
        }
    }

    return graph;
}

// Print conflict matrix
void printConflictMatrix(
    const vector<Course>& courses,
    const vector<vector<int>>& matrix
) {
    cout << "\n========== CONFLICT MATRIX ==========\n\n";

    int n = static_cast<int>(courses.size());

    if (matrix.size() != courses.size()) {
        cout << "Error: Invalid matrix size.\n";
        return;
    }

    cout << "     ";

    for (const Course& course : courses) {
        cout << course.id << "\t";
    }

    cout << "\n";

    for (int i = 0; i < n; i++) {
        if (matrix[i].size() != courses.size()) {
            cout << "Error: Invalid matrix row.\n";
            return;
        }

        cout << courses[i].id << "    ";

        for (int value : matrix[i]) {
            cout << value << "\t";
        }

        cout << "\n";
    }
}

// Print conflict graph
void printConflictGraph(
    const vector<Course>& courses,
    const vector<vector<int>>& graph
) {
    cout << "\n========== CONFLICT GRAPH ==========\n\n";

    if (graph.size() != courses.size()) {
        cout << "Error: Invalid graph size.\n";
        return;
    }

    for (int i = 0; i < static_cast<int>(courses.size()); i++) {
        cout << courses[i].name << " -> ";

        for (int neighbor : graph[i]) {
            if (neighbor >= 0 &&
                neighbor < static_cast<int>(courses.size())) {
                cout << courses[neighbor].name << " ";
            }
        }

        cout << "\n";
    }
}

// Count each conflict pair once
int countTotalConflicts(
    const vector<vector<int>>& matrix
) {
    int count = 0;

    for (int i = 0; i < static_cast<int>(matrix.size()); i++) {
        for (int j = i + 1;
             j < static_cast<int>(matrix[i].size()); j++) {
            if (matrix[i][j] == 1) {
                count++;
            }
        }
    }

    return count;
}

// Calculate conflict degree of each course
vector<int> getConflictDegrees(
    const vector<vector<int>>& graph
) {
    vector<int> degrees;

    for (const auto& neighbors : graph) {
        degrees.push_back(static_cast<int>(neighbors.size()));
    }

    return degrees;
}

// Return indexes of courses with no conflicts
vector<int> getIsolatedCourses(
    const vector<vector<int>>& graph
) {
    vector<int> isolated;

    for (int i = 0; i < static_cast<int>(graph.size()); i++) {
        if (graph[i].empty()) {
            isolated.push_back(i);
        }
    }

    return isolated;
}
