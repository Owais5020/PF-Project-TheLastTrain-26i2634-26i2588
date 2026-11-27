#include "physics.h"
#include "switches.h"
#include "util.h"

static const char CONN_STAIRS = 'S';
static const char CONN_LIFT1 = '1';
static const char CONN_LIFT2 = '2';

static bool isValidRoom(int floor, int room) {
    return floor >= 1 && floor <= NUM_FLOORS &&
           room >= 1 && room <= ROOMS_PER_FLOOR;
}

bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,
                         const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                         char& outConnType) {
    outConnType = CONN_NONE;

    if (!isValidRoom(fromF, fromR) || !isValidRoom(toF, toR)) {
        return false;
    }

    // Adjacent rooms on the same floor
    if (fromF == toF && (toR == fromR + 1 || toR == fromR - 1)) {
        int leftRoom = (fromR < toR) ? fromR : toR;
        outConnType = horizontalConn[fromF - 1][leftRoom - 1];
        return outConnType != CONN_NONE && outConnType != CONN_SOLID_WALL;
    }

    // Stairs connect room 1 on adjacent floors, except between floors 3 and 4
    if (fromR == 1 && toR == 1 && fromF != toF &&
        (fromF - toF == 1 || toF - fromF == 1)) {
        int lowerFloor = (fromF < toF) ? fromF : toF;

        if (lowerFloor != 3) {
            outConnType = CONN_STAIRS;
            return true;
        }
    }

    // Lift 1 connects rooms 2 and 3
    if ((fromR == 2 || fromR == 3) && (toR == 2 || toR == 3) &&
        canUseLift1(fromF, toF)) {
        outConnType = CONN_LIFT1;
        return true;
    }

    // Lift 2 connects room 4 on the floors allowed by its controls
    if (fromR == 4 && toR == 4 &&
        canUseLift2(fromF, toF, true, 0)) {
        outConnType = CONN_LIFT2;
        return true;
    }

    return false;
}

bool canTraverse(int targetFloor, int targetRoom, char connType,
                 const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                 int emergencyTripsLeft, bool lift2Operational) {
    if (!isValidRoom(targetFloor, targetRoom)) {
        return false;
    }

    if (connType == CONN_LOCKED_DOOR) {
        return unlockFloor3Door(inventory, inventoryCount);
    }

    if (connType == CONN_LIFT2) {
        return lift2Operational || emergencyTripsLeft > 0;
    }

    return true;
}

void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime) {
    energy = clampInt(energy + deltaEnergy, 0, MAX_ENERGY);
    time = clampInt(time + deltaTime, 0, MAX_TIME);
}

void applyScoreDelta(int& score, int deltaScore) {
    score += deltaScore;

    if (score < 0) {
        score = 0;
    }
}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
             char itemSymbol) {
    for (int i = 0; i < inventoryCount; i++) {
        if (inventory[i] == itemSymbol) {
            return true;
        }
    }

    return false;
}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
             char itemSymbol) {
    if (inventoryCount >= MAX_INVENTORY_CAPACITY) {
        return false;
    }

    inventory[inventoryCount++] = itemSymbol;
    return true;
}

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                char itemSymbol) {
    for (int i = 0; i < inventoryCount; i++) {
        if (inventory[i] == itemSymbol) {
            for (int j = i; j < inventoryCount - 1; j++) {
                inventory[j] = inventory[j + 1];
            }

            inventoryCount--;
            inventory[inventoryCount] = ENT_NONE;
            return true;
        }
    }

    return false;
}