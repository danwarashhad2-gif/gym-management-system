# Test Cases — Gym Management System

| Test ID | Scenario | Input | Expected Output | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| TC-01 | Register new member | Menu `1`, ID `101`, Name `Ali Raza`, Plan `1` (Monthly), Fee `1` (Paid) | Member `101` registered in Slot 1 with Monthly plan and Paid status | Member `101` registered in Slot 1 with Monthly plan and Paid status | Pass |
| TC-02 | Invalid menu & non-numeric input | Menu `abc`, then `15`, then `1` | Rejects invalid inputs cleanly and prompts again without crashing | Rejects invalid inputs cleanly and accepts `1` | Pass |
| TC-03 | Mark 7-day attendance & view percentage | Menu `2`, ID `101`, days `1, 1, 0, 1, 1, 1, 0` (5/7), then Menu `3` | Displays 7-day grid, `5/7` present days, and `71.4%` attendance | Displays 7-day grid, `5/7` present days, and `71.4%` attendance | Pass |
| TC-04 | Book equipment slot & block duplicate | Menu `4`, ID `101`, Equipment `1` (Treadmill), Slot `1` (`8AM`), then retry same slot | First booking succeeds; duplicate booking on same slot is rejected | First booking succeeds; duplicate booking is rejected | Pass |
| TC-05 | Search existing & missing member ID | Menu `5` with ID `101`, then Menu `5` with ID `999` | Shows full details for ID `101`; shows not found for ID `999` | Shows full details for ID `101`; shows not found for ID `999` | Pass |
