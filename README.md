# CIS277-Assignment7-Sapunxhiu

## Initial Plan and Prediction
- **Algorithm:** For the algorithm I plan to use merge sort with a single reusable scratch buffer of size `n`.
- **Comparison rule:** The `location` will be compared first in ascending, case-sensitive order. If two locations are equal, the numeric `id` will be compared in ascending (smallest first). On a full tie, the left record will be taken first.
- **Predicted ID order for the sample input:** `11` (Cafeteria), `24` (Computer Lab), `10` (Library), `31` (Library), `17` (Tutoring).

## Build and Run Commands
```text
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp CampusSort.cpp -o directory_demo
./directory_demo
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp CampusSort.cpp -o student_tests
./student_tests
python3 validate.py
```

## Test Results
```text
./student_tests
[PASS] Five-record example
[PASS] Empty vector
[PASS] Single room
[PASS] Already sorted
[PASS] Reverse sorted
[PASS] Empty name, ID zero, and case sensitivity

validate.py
PASS  empty
PASS  singleton
PASS  two out of order
PASS  campus directory
PASS  same location, numeric IDs
PASS  case, prefixes, and an empty location
PASS  already sorted
PASS  reverse sorted
```

## Analysis Questions
1. Trace one step. For merge sort, show two sorted runs from your example, each choice between their front records, and the merged run. Explain why your pictured step preserves the algorithm’s ordering rule.

Answer: Using merge sort, at the top-level (after they have been sorted recursilvely), the left sorted runs carries array [24 Computer Lab, 31 Library, 17 Tutoring] and the right sort carries [11 Cafeteria, 10 Library] In merge sort, the leftmost values in each array are compared first.
Rounds of Comparisons:
a. 24 Computer Lab vs 11 Cafeteria : 11 Cafeteria is taken
b. 24 Computer Lab vs 10 Library : 24 Computer Lab is taken
c. 31 Library vs 10 Library : 10 Library is taken (smaller ID value)
d. 31 Library vs empty : 31 Library is taken
d. 17 Tutoring vs empty : 17 Tutoring

2. Explain the tie. Suppose the visitor asks for ordering by location only, and the two Library records arrive as ID 31 followed by ID 10. What would a stable sort guarantee here? Does your chosen algorithm guarantee that behavior with a location-only comparison? Explain why the two-key specification for your submitted program places ID 10 first.

Answer: A stable sort guarantees that ID 31 stays before ID 10 in the output, preserving the input order. The algorithm I chose, merge sort, also guarantees stability because it will choose the left record first (function comesBeforeOrEqual). The two-key specification places ID 10 first because it breaks equal location ties by comparing numeric id ascending (10 < 31), rather than treating the two records as equal.

3. Account for the cost. For n records, explain the worst-case number of record comparisons and the extra storage used by your implementation, including any recursive stack. Count a record comparison as one operation. Point to the loops or calls that produce those bounds.

Answer: The worst case number of record comparisons is O(nlogn). The recursion in mergeRange splits the range in half $\lceil \log_2 n \rceil$ times. The while loop performs at most n-1 comparisons across all merges at that level, giving the worst case total bounded by $n \lceil \log_2 n \rceil - 2^{\lceil \log_2 n \rceil} + 1 = O(n \log n)$

4. Connect to Assignment 6. Why is a lookup by room ID useful at a front desk, while a directory printed in hash-bucket order could be awkward for a visitor browsing by location?

Answer: A hash table lookup by room ID is ideal at a front desk because the staff member usually has a specific room number and needs immediate access to its location, a O(1) average-case. However, hash functions scatter keys across buckets to minimize collisions, so iterating through buckets prints records in an arbitrary order that appears random to a visitor trying to browse locations. Sorting a snapshot into alphabetical order gives visitors a digestible directory that is easier to navigate.

## Analysis Questions
Gemini was used to check my initial code for CampusSort.cpp, including assistance with copying merged arrays back into the caller's vector. Gemini also built the initial code structure for main.cpp and student_tests and clarified the need for the helpful function recordsEqual to compare test outputs with expected. I reviewed all the code, and the program was verified with student_tests and validate.py.
