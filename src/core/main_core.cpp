#include "simulator.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include <iostream>

using namespace std;

int main() {
    // Player State Primitives
    int playerFloor = 1;
    int playerRoom = 1;
    int energy = INITIAL_ENERGY;
    int time = INITIAL_TIME;
    int score = INITIAL_SCORE;

    char inventory[MAX_INVENTORY_CAPACITY];
    int inventoryCount = 0;
    int emergencyTripsLeft = 0;

    // Objective State Booleans
    bool objectives[NUM_OBJECTIVES] = { false };

    // Building Connectivity & Entity Parallel Matrices
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1];
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] = { 0 };

    const char* mapFile = "data/building.txt";
    const char* initStateFile = "data/initial-state.txt";
    const char* saveFile = "out/savegame.txt";

    // Step 1: read the building map
    if (!loadBuildingMap(mapFile, horizontalConn, roomEntities, entityCounts)) {
        cout << "Error: Could not load " << mapFile << endl;
        return 1;
    }

    // Step 2: read the starting values (energy, time, score...)
    if (!loadInitialState(initStateFile, playerFloor, playerRoom, energy, time, score,
                          inventory, inventoryCount, objectives, emergencyTripsLeft)) {
        cout << "Error: Could not load " << initStateFile << endl;
        return 1;
    }

    cout << "===========================================" << endl;
    cout << " THE LAST TRAIN - SIMULATION INITIALIZED   " << endl;
    cout << "===========================================" << endl;

    // Step 3: ask new game or load game
    int startChoice = 0;
    cout<< "1. New Game"<<endl;
    cout<<"2. Load Saved Game"<<endl;
    cout<<"Enter choice: ";
    cin>>startChoice;

    if (cin.eof()) {
        cout<<"No input given. Exiting." << endl;
        return 0;
    }
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        startChoice = 1;   // wrong input -> treat it as a new game
    }

    bool loaded = false;

    if (startChoice==2) {
        loaded = loadGameStateFromFile(saveFile, playerFloor, playerRoom,
                                       energy, time, score,
                                       inventory, inventoryCount,
                                       objectives, emergencyTripsLeft,
                                       roomEntities, entityCounts);

        if (loaded==true) {
            cout<<"Saved game loaded. Welcome back"<<endl;
        }
        else {
            cout<<"No valid saved game found, starting a new game"<<endl;

            // the failed load may have changed some variables, so read fresh data again
            loadBuildingMap(mapFile, horizontalConn, roomEntities, entityCounts);
            loadInitialState(initStateFile, playerFloor, playerRoom, energy, time, score,
                             inventory, inventoryCount, objectives, emergencyTripsLeft);
        }
    }


    if (loaded==false) {
        while (validateStartingRoom(playerFloor, playerRoom, horizontalConn) == false) {
            cout<<"Choose starting floor (1-5): ";
            cin>>playerFloor;
            cout<<"Choose starting room (1-4): ";
            cin>>playerRoom;

            if (cin.eof()) {
                cout<<"No input given. Exiting." << endl;
                return 0;
            }
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                playerFloor = 0;
                playerRoom = 0;
            }

            if (validateStartingRoom(playerFloor, playerRoom, horizontalConn) == false) {
                cout<<"Invalid starting room, floor must be 1-5, room 1-4, and not F5-R2."<<endl;
            }
        }
        cout<<"Mission started in F"<<playerFloor<<"-R"<<playerRoom<<endl;
    }

    // Step 5: start the game loop
    runSimulation(playerFloor, playerRoom, energy, time, score,
                  inventory, inventoryCount, objectives, emergencyTripsLeft,
                  horizontalConn, roomEntities, entityCounts);

    return 0;
}