#include "level.h"
#include "util.h"
#include <fstream>
#include <cstdlib>
using namespace std;

bool loadBuildingMap(const char* filename,
                     char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                     char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    ifstream fin(filename);
    if (!fin) {
        return false;
    }

    for (int f = 0; f < NUM_FLOORS; f++) {
        for (int c = 0; c < ROOMS_PER_FLOOR - 1; c++) {
            horizontalConn[f][c] = CONN_NONE;
        }
        for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
            entityCounts[f][r] = 0;
            for (int e = 0; e < MAX_ENTITIES_PER_ROOM; e++) {
                roomEntities[f][r][e] = ENT_NONE;
            }
        }
    }

    char line[MAX_LINE_LEN];
    int floorsFound = 0;
    int lastFloor = 0;
    int firstRoomCol = 0;

    while (fin.getline(line, MAX_LINE_LEN)) {
        if (lastFloor != 0) {
            int f = lastFloor - 1;
            int room = 0;
            int col = (firstRoomCol > 0) ? firstRoomCol - 1 : 0;

            for (; line[col] != '\0' && room < ROOMS_PER_FLOOR; col++) {
                char ch = line[col];
                if (ch == '|') {
                    room++;
                } else if (ch != ' ' && ch != '\r' && ch != '\t') {
                    if (entityCounts[f][room] < MAX_ENTITIES_PER_ROOM) {
                        roomEntities[f][room][entityCounts[f][room]] = ch;
                        entityCounts[f][room]++;
                    }
                    if (ch == ENT_ENERGY_PACK &&
                        entityCounts[f][room] < MAX_ENTITIES_PER_ROOM) {
                        roomEntities[f][room][entityCounts[f][room]] = ch;
                        entityCounts[f][room]++;
                    }
                }
            }
            lastFloor = 0;
            continue;
        }

        int pos[ROOMS_PER_FLOOR] = {0, 0, 0, 0};
        int found = 0;
        int floorNum = 0;

        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] == 'F' &&
                line[i + 1] >= '1' && line[i + 1] <= '5' &&
                line[i + 2] == '-' && line[i + 3] == 'R' &&
                line[i + 4] >= '1' && line[i + 4] <= '4') {
                pos[line[i + 4] - '1'] = i;
                floorNum = line[i + 1] - '0';
                found++;
            }
        }

        if (found == ROOMS_PER_FLOOR) {
            for (int k = 1; k < ROOMS_PER_FLOOR; k++) {
                char c = line[pos[k] - 2];
                bool isWallOrDoor =
                    (c == CONN_DOOR || c == CONN_WINDOW ||
                     c == CONN_LOCKED_DOOR || c == CONN_SOLID_WALL);
                horizontalConn[floorNum - 1][k - 1] =
                    isWallOrDoor ? c : CONN_NONE;
            }
            lastFloor = floorNum;
            firstRoomCol = pos[0];
            floorsFound++;
        }
    }

    fin.close();
    return floorsFound == NUM_FLOORS;
}

bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom, int& energy,
                      int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY],
                      int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES],
                      int& emergencyTripsLeft) {
    playerFloor = 0;
    playerRoom = 0;
    energy = INITIAL_ENERGY;
    time = INITIAL_TIME;
    score = INITIAL_SCORE;
    inventoryCount = 0;
    emergencyTripsLeft = 0;

    for (int i = 0; i < NUM_OBJECTIVES; i++) {
        objectives[i] = false;
    }
    for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++) {
        inventory[i] = ENT_NONE;
    }

    ifstream fin(filename);
    if (!fin) {
        return false;
    }

    char line[MAX_LINE_LEN];
    char key[MAX_LINE_LEN];
    char value[MAX_LINE_LEN];

    while (fin.getline(line, MAX_LINE_LEN)) {
        trimWhitespace(line);
        int i = 0;

        while (line[i] != ':' && line[i] != '\0') {
            key[i] = line[i];
            i++;
        }
        key[i] = '\0';

        if (line[i] != ':') {
            continue;
        }
        i++;

        int j = 0;
        while (line[i] != '\0') {
            value[j] = line[i];
            i++;
            j++;
        }
        value[j] = '\0';

        trimWhitespace(key);
        trimWhitespace(value);
        bool yes = stringEquals(value, "YES");

        if (stringEquals(key, "START_ROOM")) {
            if (value[0] == 'F' && value[2] == '-' && value[3] == 'R') {
                playerFloor = value[1] - '0';
                playerRoom = value[4] - '0';
            }
        } else if (stringEquals(key, "INITIAL_ENERGY")) {
            energy = clampInt(atoi(value), 0, MAX_ENERGY);
        } else if (stringEquals(key, "INITIAL_TIME")) {
            time = clampInt(atoi(value), 0, MAX_TIME);
        } else if (stringEquals(key, "INITIAL_SCORE")) {
            score = atoi(value);
        } else if (stringEquals(key, "INITIAL_INVENTORY")) {
            if (!stringEquals(value, "NONE")) {
                for (int k = 0; value[k] != '\0'; k++) {
                    if (value[k] != ' ' && value[k] != ',' &&
                        inventoryCount < MAX_INVENTORY_CAPACITY) {
                        inventory[inventoryCount] = value[k];
                        inventoryCount++;
                    }
                }
            }
        } else if (stringEquals(key, "CLUES_COLLECTED")) {
            for (int k = 0; value[k] != '\0'; k++) {
                if (value[k] == ENT_CLUE_4) objectives[OBJ_CLUE_4] = true;
                if (value[k] == ENT_CLUE_2) objectives[OBJ_CLUE_2] = true;
                if (value[k] == ENT_CLUE_7) objectives[OBJ_CLUE_7] = true;
            }
        } else if (stringEquals(key, "PASSENGER_RESCUED")) {
            objectives[OBJ_PASSENGER_RESCUED] = yes;
        } else if (stringEquals(key, "CAT_RESCUED")) {
            objectives[OBJ_CAT_SECURED] = yes;
        } else if (stringEquals(key, "CABINET_UNLOCKED")) {
            objectives[OBJ_CABINET_UNLOCKED] = yes;
        } else if (stringEquals(key, "TRAIN_KEY_COLLECTED")) {
            objectives[OBJ_TRAIN_KEY] = yes;
        } else if (stringEquals(key, "FUSE_INSTALLED")) {
            objectives[OBJ_FUSE_INSTALLED] = yes;
        } else if (stringEquals(key, "LIFT_PASS_COLLECTED")) {
            objectives[OBJ_LIFT_PASS] = yes;
        } else if (stringEquals(key, "TRAIN_PREPARED")) {
            objectives[OBJ_TRAIN_PREPARED] = yes;
        }
    }

    fin.close();
    return true;
}

bool validateStartingRoom(
    int startFloor, int startRoom,
    const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1]) {
    if (startFloor < 1 || startFloor > NUM_FLOORS ||
        startRoom < 1 || startRoom > ROOMS_PER_FLOOR) {
        return false;
    }
    if (startFloor == 5 && startRoom == 2) {
        return false;
    }

    if (startRoom > 1) {
        char left = horizontalConn[startFloor - 1][startRoom - 2];
        if (left != CONN_NONE && left != CONN_SOLID_WALL) {
            return true;
        }
    }

    if (startRoom < ROOMS_PER_FLOOR) {
        char right = horizontalConn[startFloor - 1][startRoom - 1];
        if (right != CONN_NONE && right != CONN_SOLID_WALL) {
            return true;
        }
    }

    return false;
}

const char* getEntityName(char entitySymbol) {
    switch (entitySymbol) {
        case ENT_MASTER_KEY: return "Master Key";
        case ENT_ENERGY_PACK: return "Energy Pack";
        case ENT_EMERGENCY_TOOLKIT: return "Emergency Toolkit";
        case ENT_CLUE_4: return "Clue Digit 4";
        case ENT_FUSE: return "Fuse";
        case ENT_CAT: return "Cat";
        case ENT_CONTROL_PANEL: return "Control Panel";
        case ENT_LIFT_PASS: return "Lift Pass";
        case ENT_PASSENGER: return "Injured Passenger";
        case ENT_MEDICAL_KIT: return "Medical Kit";
        case ENT_EMERGENCY_CARD: return "Emergency Access Card";
        case ENT_CLUE_2: return "Clue Digit 2";
        case ENT_CLUE_7: return "Clue Digit 7";
        case ENT_CABINET_TRAIN_KEY: return "Cabinet / Train Key";
        case ENT_CAT_CARRIER: return "Cat Carrier";
        case ENT_OBSERVATION_TOKEN: return "Observation Token";
        default: return "Unknown";
    }
}
