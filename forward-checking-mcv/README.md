# Member 4: Forward-Checking and MCV

This folder contains Member 4's standalone optimization module.

## Files
- `heuristics.h`: temporary data structures and public function declarations.
- `heuristics.cpp`: legal-option counting, MCV selection, and forward-checking.

## Current assumptions
- Two courses conflict when their `studentIds` contain at least one common student.
- A room can host only one exam in a time slot.
- A room is valid when its capacity is at least the number of students enrolled in the course.
- `selectMCVCourse` returns an index into the `courses` vector, or `-1` when all courses are assigned.
- Forward-checking recalculates legal options from the current assignments, so no domain restoration log is required.

## Compile check
From this folder, run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -c heuristics.cpp -o heuristics.o
```

## Integration note
These are temporary types inside the `member4` namespace because the group's shared `models.h`, `conflicts.h`, and scheduler files were not available when this module was written. Before merging into the main scheduler, adapt the function signatures and validity checks to the team's actual shared types and rules. Do not replace Member 3's scheduler with this module.
