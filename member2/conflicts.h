
#ifndef MEMBER2_CONFLICTS_H
#define MEMBER2_CONFLICTS_H

#include "../models.h"
#include <vector>

// Check whether two courses share students
bool hasConflict(const Course& courseA, const Course& courseB);

// Get IDs of shared students
std::vector<int> getSharedStudents(
    const Course& courseA,
    const Course& courseB
);

// Build conflict matrix
std::vector<std::vector<int>> buildConflictMatrix(
    const std::vector<Course>& courses
);

// Build conflict graph (adjacency list uses course indexes)
std::vector<std::vector<int>> buildConflictGraph(
    const std::vector<Course>& courses
);

// Display functions
void printConflictMatrix(
    const std::vector<Course>& courses,
    const std::vector<std::vector<int>>& matrix
);

void printConflictGraph(
    const std::vector<Course>& courses,
    const std::vector<std::vector<int>>& graph
);

// Statistics
int countTotalConflicts(
    const std::vector<std::vector<int>>& matrix
);

std::vector<int> getConflictDegrees(
    const std::vector<std::vector<int>>& graph
);

std::vector<int> getIsolatedCourses(
    const std::vector<std::vector<int>>& graph
);

#endif
