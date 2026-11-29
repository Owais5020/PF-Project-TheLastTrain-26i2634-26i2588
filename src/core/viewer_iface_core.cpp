#include "viewer_iface.h"
#include "level.h"
#include "util.h"

#include <iostream>
using namespace std;

const char* THIN_LINE = "-------------------------------------------";
const char* MAP_BORDER = "+-----------+-----------+-----------+-----------+";

static const char* getRoomDisplayName(int room) {
    static const char* names[ROOMS_PER_FLOOR] = {
        "Room 1", "Room 2", "Room 3", "Room 4"
    };

    if (room < 1 || room > ROOMS_PER_FLOOR) {
        return "Unknown Room";
    }

    return names[room - 1];
}

static const char* getObjectiveDisplayName(int objective) {
    static const char* names[NUM_OBJECTIVES] = {
        "Master Key",
        "Clue 4",
        "Clue 2",
        "Clue 7",
        "Cabinet Unlocked",
        "Train Key",
        "Fuse Collected",
        "Fuse Installed",
        "Lift Pass",
        "Lift 2 Active",
        "Passenger Rescued",
        "Cat Carrier",
        "Cat Secured",
        "Train Prepared",
        "Mission Won",
        "Mission Failed"
    };

    if (objective < 0 || objective >= NUM_OBJECTIVES) {
        return "Unknown Objective";
    }

    return names[objective];
}

static void printChecklistItem(bool done, const char* name) {
    cout << (done ? " [X] " : " [ ] ") << name << endl;
}

void renderDashboard(int playerFloor, int playerRoom, int energy, int time,
                     int score,
                     const char inventory[MAX_INVENTORY_CAPACITY],
                     int inventoryCount, int emergencyTripsLeft) {
    cout << endl << THIN_LINE << endl;
    cout << "Location:F" << playerFloor << "-" << playerRoom
         << "(" << getRoomDisplayName(playerRoom) << ")" << endl;
    cout << "Energy:" << energy << "/" << MAX_ENERGY << endl;
    cout << "Time:" << time << "/" << MAX_TIME << endl;
    cout << "Score:" << score << endl;
    cout << "Lift 2 Emergency Trips:" << emergencyTripsLeft << endl;

    cout << "Inventory:";
    if (inventoryCount == 0) {
        cout << "Empty";
    }

    for (int i = 0; i < inventoryCount; i++) {
        cout << getEntityName(inventory[i]) << "(" << inventory[i] << ")";
        if (i < inventoryCount - 1) {
            cout << ",";
        }
    }

    cout << endl << THIN_LINE << endl;
}

void renderRoomDetails(
    int floor, int room,
    const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
    int entityCount) {
    cout << "You search F" << floor << "-R" << room << " ("
         << getRoomDisplayName(room) << ")..." << endl;

    if (entityCount == 0) {
        cout << "  The room is empty." << endl;
        return;
    }

    for (int e = 0; e < entityCount; e++) {
        char symbol = roomEntities[floor - 1][room - 1][e];
        cout << "  " << symbol << " = " << getEntityName(symbol) << endl;
    }
}

void renderAsciiBuilding(int playerFloor, int playerRoom) {
    cout << endl << "                 BUILDING MAP" << endl;
    cout << MAP_BORDER << endl;

    for (int f = NUM_FLOORS; f >= 1; f--) {
        cout << "|";
        for (int r = 1; r <= ROOMS_PER_FLOOR; r++) {
            cout << " F" << f << "-R" << r << "     |";
        }

        cout << endl << "|";
        for (int r = 1; r <= ROOMS_PER_FLOOR; r++) {
            bool playerHere = (f == playerFloor && r == playerRoom);
            cout << (playerHere ? "   [YOU]   |" : "           |");
        }

        cout << endl << MAP_BORDER << endl;
    }

    cout << "Doors: F1-R3/R4, F2-R1/R2, F2-R3/R4, F3-R3/R4, F4-R3/R4, F5-R1/R2, F5-R2/R3" << endl;
    cout << "Windows: F1-R1/R2, F3-R2/R3, F4-R1/R2, F5-R3/R4" << endl;
    cout << "Locked: F3-R1/R2 (Master Key)  Wall: F4-R2/R3" << endl;
    cout << "Stairs: S1 F1-R1/F2-R1, S2 F2-R1/F3-R1, S3 F4-R1/F5-R1" << endl;
    cout << "Lift 1: F1-R2/R3 <-> F2-R2/R3" << endl;
    cout << "Lift 2: F2-R4, F4-R4, F5-R4 (skips floor 3)" << endl;
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]) {
    cout << "OBJECTIVES:" << endl;

    for (int i = 0; i < OBJ_MISSION_WON; i++) {
        printChecklistItem(objectives[i], getObjectiveDisplayName(i));
    }
}

