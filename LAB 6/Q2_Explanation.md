# Q2 — Runway Reservation System

## Suitable data structure
Use an ordered set (implemented by `std::set<double>`, typically a balanced red-black tree). It keeps landing times sorted and supports search, insertion and deletion in O(log n).

## Reservation rule
For a proposed time t:
1. Find the first reserved time greater than or equal to t using `lower_bound(t)`.
2. Check its successor, if present.
3. Check its predecessor, if present.
4. Reject the new time if either neighbouring time is less than k minutes away; otherwise insert it.

Checking only the immediate predecessor and successor is sufficient because the set is sorted. The implementation treats a separation of exactly k minutes as valid; a smaller separation is rejected.

## Removal
Use `find(t)` and erase the matching reservation once the airplane has landed.

## Complexity
| Operation | Time |
|---|---:|
| Find insertion position | O(log n) |
| Check predecessor/successor | O(1) after lookup |
| Insert reservation | O(log n) |
| Find and delete reservation | O(log n) |
| Display all reservations | O(n) |

The reservation set uses O(n) space.

## Assumption
The program uses exact double equality when cancelling a reservation: the entered landing time must match the stored time. For a production system, a defined time representation such as integer seconds or milliseconds would avoid floating-point equality concerns.
