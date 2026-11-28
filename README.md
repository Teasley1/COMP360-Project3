cat > README.md <<'EOF'
# COMP 360 - Project 3
## Auditorium Reservation System

Author: Aniya Teasley
Individual project completed with professor approval.

## Description
A C++ auditorium reservation system that uses object-oriented
programming and custom exception handling to manage 15 seats
arranged in 3 rows and 5 columns.

## Features
- Seat reservations and cancellations
- Auditorium capacity detection
- NoSeatAvailable exception handling
- Meeting date and time display
- Seating chart and input validation

## Compilation
g++ -std=c++17 -Wall -Wextra main.cpp -o auditorium

## Execution
./auditorium

## Testing
Successfully tested reservations, duplicate reservations,
cancellations, invalid input, full auditorium exceptions,
and reuse of canceled seats.
EOF

git add README.md
git commit -m "Add project documentation"
git push
