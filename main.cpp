#include "CampusSort.h"

#include <iostream>
#include <vector>

namespace {

void printDirectory(const std::vector<RoomRecord>& rooms) {
    for (const RoomRecord& room : rooms) {
        std::cout << "ID " << room.id << " -> \"" << room.location << "\"\n";
    }
}

}  // namespace

int main() {
    std::vector<RoomRecord> rooms = {
        {24, "Computer Lab"},
        {31, "Library"},
        {17, "Tutoring"},
        {10, "Library"},
        {11, "Cafeteria"},
    };

    std::cout << "Before sorting:\n";
    printDirectory(rooms);

    sortRooms(rooms);

    std::cout << "\nAfter sorting:\n";
    printDirectory(rooms);

    return 0;
}