#include "CampusSort.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

bool recordsEqual(const std::vector<RoomRecord>& actual,
                  const std::vector<RoomRecord>& expected) {
    if (actual.size() != expected.size()) {
        return false;
    }
    for (std::size_t i = 0; i < actual.size(); ++i) {
        if (actual[i].id != expected[i].id ||
            actual[i].location != expected[i].location) {
            return false;
        }
    }
    return true;
}

int runTest(const std::string& name,
            std::vector<RoomRecord> input,
            const std::vector<RoomRecord>& expected) {
    sortRooms(input);
    if (recordsEqual(input, expected)) {
        std::cout << "[PASS] " << name << "\n";
        return 0;
    }
    std::cerr << "[FAIL] " << name << "\n";
    std::cerr << "  Expected:\n";
    for (const auto& r : expected) {
        std::cerr << "    {" << r.id << ", \"" << r.location << "\"}\n";
    }
    std::cerr << "  Actual:\n";
    for (const auto& r : input) {
        std::cerr << "    {" << r.id << ", \"" << r.location << "\"}\n";
    }
    return 1;
}

}  // namespace

int main() {
    int failures = 0;

    failures += runTest(
        "Five-record example",
        {
            {24, "Computer Lab"},
            {31, "Library"},
            {17, "Tutoring"},
            {10, "Library"},
            {11, "Cafeteria"},
        },
        {
            {11, "Cafeteria"},
            {24, "Computer Lab"},
            {10, "Library"},
            {31, "Library"},
            {17, "Tutoring"},
        });

    failures += runTest("Empty vector", {}, {});

    failures += runTest("Single room", {{42, "Admin"}}, {{42, "Admin"}});

    failures += runTest(
        "Already sorted",
        {
            {1, "Art"},
            {2, "Biology"},
            {5, "Biology"},
            {9, "Chemistry"},
        },
        {
            {1, "Art"},
            {2, "Biology"},
            {5, "Biology"},
            {9, "Chemistry"},
        });

    failures += runTest(
        "Reverse sorted",
        {
            {9, "Chemistry"},
            {5, "Biology"},
            {2, "Biology"},
            {1, "Art"},
        },
        {
            {1, "Art"},
            {2, "Biology"},
            {5, "Biology"},
            {9, "Chemistry"},
        });

    failures += runTest(
        "Empty name, ID zero, and case sensitivity",
        {
            {3, "lab"},
            {0, ""},
            {5, "Lab"},
            {2, ""},
            {0, "Lab"},
        },
        {
            {0, ""},
            {2, ""},
            {0, "Lab"},
            {5, "Lab"},
            {3, "lab"},
        });

    if (failures == 0) {
        std::cout << "All student tests passed.\n";
    }
    return failures == 0 ? 0 : 1;
}
