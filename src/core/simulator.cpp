#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include <iostream>

using namespace std;

// Connection types for stairs and lifts (same values as in physics.cpp)
static const char CONN_STAIRS= 'S';
static const char CONN_LIFT1 ='1';
static const char CONN_LIFT2='2';
// Modular simulation loop using primitive variables

void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    bool gameRunning = true;

    while (gameRunning)
    {
        if (checkEndConditions(energy, time, objectives))
        {
            if (objectives[OBJ_PASSENGER_RESCUED]==true && objectives[OBJ_CAT_SECURED] ==true && objectives[OBJ_TRAIN_PREPARED]==true)
            {
                if (objectives[OBJ_MISSION_WON]==false)
                {
                    objectives[OBJ_MISSION_WON]=true;
                    score +=SCORE_MISSION_VICTORY;
                }
            }
            else if (energy<= 0 || time<= 0)
            {
                objectives[OBJ_MISSION_FAILED]= true;
            }

            renderAsciiBuilding(playerFloor, playerRoom);
            renderDashboard(playerFloor, playerRoom, energy, time,score, inventory, inventoryCount,emergencyTripsLeft);
            writeGameSummaryReport("out/game_summary.txt", score,energy, time, objectives,objectives[OBJ_MISSION_WON]);
            writeGameSummaryReport("out/game_summary.txt", score,energy, time, objectives,objectives[OBJ_MISSION_WON]);

            cout<<endl;
            if (objectives[OBJ_MISSION_WON]==true)
            {
                cout<<"=========================="<<endl;
                cout<<"   MISSION COMPLETE"<<endl;
                cout<<"=========================="<<endl;
            }
            else
            {
                cout<<"=========================="<<endl;
                cout<<"   MISSION FAILED"<<endl;
                cout<<"=========================="<<endl;
                if (energy<= 0)
                {
                    cout<<"You ran out of Energy"<<endl;
                }
                if (time<= 0)
                {
                    cout<<"You ran out of Time"<<endl;
                }
            }
            cout<<"Final Score: "<<score<<" / 520"<<endl;
            cout<<"Summary saved in out/game_summary.txt"<<endl;

            break;

            break;
        }

        renderAsciiBuilding(playerFloor, playerRoom);
        renderDashboard(playerFloor, playerRoom, energy, time,score, inventory, inventoryCount,emergencyTripsLeft);

        int choice;
        cout<<endl;
        cout<<"1. Move to another room"<< endl;
        cout<<"2. Inspect this Room"<<endl;
        cout<<"3. Collect Item"<<endl;
        cout<< "4. Use Item"<<endl;
        cout<<"5. Unlock Cabinet"<<endl;
        cout<<"6. View Objectives"<<endl;
        cout<<"7. Save Game"<<endl;
        cout<< "0. Exit"<<endl;
        cout <<"Enter a choice: ";
        cin >> choice;

        if (cin.eof()) 
        { break; }
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input, try again." << endl;
            continue;
        }

        switch (choice)
        {
            case 1:
            {
                int targetFloor, targetRoom;

                cout<<"Enter floor: ";
                cin>>targetFloor;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout<<"Invalid floor input"<<endl;
                    break;
                }

                cout<<"Enter room: ";
                cin>>targetRoom;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout <<"Invalid room input"<<endl;
                    break;
                }

                handleMoveCommand(targetFloor, targetRoom,playerFloor, playerRoom,energy, time, horizontalConn,inventory, inventoryCount,emergencyTripsLeft,objectives[OBJ_LIFT2_ACTIVE]);

                break;
            }

            case 2:
            {
                int f= playerFloor - 1;
                int r=playerRoom-1;

                handleInspectCommand(playerFloor, playerRoom,energy, time, roomEntities,entityCounts[f][r],objectives, score);

                break;
            }

            case 3:
            {
                char symbol;

                cout<<"Enter the symbol of item: ";
                cin>>symbol;

                int f= playerFloor - 1;
                int r=playerRoom- 1;

                bool collected = handleCollectCommand(symbol, playerFloor, playerRoom,energy, time, score,roomEntities, entityCounts[f][r],inventory, inventoryCount,objectives);

                if (collected== true && symbol==ENT_EMERGENCY_CARD)
                {
                    emergencyTripsLeft= 3;
                }

                break;
            }

            case 4:
            {
                char symbol;

                cout<<"Enter item symbol: ";
                cin>>symbol;

                handleUseCommand(symbol, playerFloor, playerRoom,energy, time, score,inventory, inventoryCount,objectives);

                break;
            }

            case 5:
            {
                char code[10];

                cout<<"Enter cabinet code: ";

                cin.width(10);
                cin>> code;
                cin.ignore(10000, '\n');

                int f= playerFloor - 1;
                int r=playerRoom - 1;

                bool unlocked = handleUnlockCabinetCommand(code, playerFloor, playerRoom,objectives, score,roomEntities, entityCounts[f][r]);

                if (unlocked==true)
                {
                    applyResourceDelta(energy, time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
                    addItem(inventory, inventoryCount, ENT_CABINET_TRAIN_KEY);
                }
                break;
            }

            case 6:
            {
                renderObjectivesChecklist(objectives);
                break;
            }
            
            case 7:
            {
                bool saved = saveGameStateToFile("out/savegame.txt",
                                                 playerFloor, playerRoom,
                                                 energy, time, score,
                                                 inventory, inventoryCount,
                                                 objectives, emergencyTripsLeft,
                                                 roomEntities, entityCounts);
                if (saved==true)
                {
                    cout<<"Game saved successfully"<<endl;
                }
                else
                {
                    cout<<"Could not save the game"<<endl;
                }
                break;
            }

            case 0:
            {
                gameRunning=false;
                writeGameSummaryReport("out/game_summary.txt", score, energy, time, objectives, false);
                cout<<"Exiting game... summary saved in out/game_summary.txt"<<endl;
                break;
            }

            default:
            {
                cout<<"Invalid choice, try again."<<endl;
                break;
            }
        }
    }
}





bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational)
{

    if (!((targetFloor == 1 || targetFloor== 2 || targetFloor==3 ||
           targetFloor==4 || targetFloor == 5) &&
          (targetRoom ==1 || targetRoom==2 ||
           targetRoom == 3 || targetRoom== 4)))
    {
        cout<<"Invalid floor or room entered."<<endl;
        return false;
    }

        char connType = CONN_NONE;

    if (isDirectlyConnected(currentFloor, currentRoom,targetFloor, targetRoom,horizontalConn, connType) ==false)
    {
        if (connType == CONN_SOLID_WALL)
        {
            cout<<"A solid wall blocks the way, you cannot pass"<<endl;
        }
        else
        {
            cout<<"There is no direct connection to that room"<<endl;
        }
        return false;
    }

    if (canTraverse(targetFloor, targetRoom, connType,inventory, inventoryCount,emergencyTripsLeft, lift2Operational)==false)
    {
        if (connType==CONN_LOCKED_DOOR)
        {
            cout<<"The door is locked, you need the Master Key"<<endl;
        }
        else if (connType=='2')
        {
            cout<<"Lift 2 has no power. Install the Fuse and get the Lift Pass,"<<endl;
            cout<<"or collect the Emergency Access Card for 3 emergency trips"<<endl;
        }
        else
        {
            cout<<"You cannot use this connection."<<endl;
        }
        return false;
    }


    int energyCost = COST_MOVE_ORDINARY_ENERGY;
    int timeCost = COST_MOVE_ORDINARY_TIME;

    if (connType==CONN_WINDOW)
    {
        energyCost=COST_MOVE_WINDOW_ENERGY;
        timeCost=COST_MOVE_WINDOW_TIME;
    }

    else if (connType=='1' || connType =='2')
    {
        energyCost =COST_MOVE_LIFT_ENERGY;
        timeCost=COST_MOVE_LIFT_TIME;
    }

    applyResourceDelta(energy, time, energyCost, timeCost);

    if (connType=='2' && lift2Operational==false)
    {
        emergencyTripsLeft--;
    }

    currentFloor= targetFloor;
    currentRoom=targetRoom;

    cout<<"Movement successful"<<endl;
    cout<<"You are now at Floor: "<<currentFloor<<", Room: "<<currentRoom<<endl;

    return true;
    
}






bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score)
{

    if (!((currentFloor ==1 || currentFloor== 2 || currentFloor==3 ||
           currentFloor ==4 || currentFloor ==5) &&
          (currentRoom ==1 || currentRoom==2 ||
           currentRoom == 3 || currentRoom== 4)))
    {
        cout<<"Invalid floor or room entered."<<endl;
        return false;
    }


    if (entityCount< 0 || entityCount >MAX_ENTITIES_PER_ROOM)
    {
        cout<<"Invalid room data"<<endl;
        return false;
    }


    renderRoomDetails(currentFloor, currentRoom, roomEntities, entityCount);

    applyResourceDelta(energy, time,COST_INSPECT_ENERGY,COST_INSPECT_TIME);


    int f = currentFloor - 1;
    int r = currentRoom - 1;

    for (int i = 0; i < entityCount; i++)
    {
        char item = roomEntities[f][r][i];

        if (item ==ENT_CLUE_4 && objectives[OBJ_CLUE_4] ==false)
        {
            objectives[OBJ_CLUE_4] =true;
            score += SCORE_CLUE_FOUND;
            cout<<"Clue 4 discovered succesfully, +10 points."<<endl;
        }

        else if (item==ENT_CLUE_2 && objectives[OBJ_CLUE_2]== false)
        {
            objectives[OBJ_CLUE_2] =true;
            score +=SCORE_CLUE_FOUND;
            cout <<"Clue 2 discovered successfully, +10 points."<<endl;
        }

        else if (item ==ENT_CLUE_7 && objectives[OBJ_CLUE_7]== false)
        {
            objectives[OBJ_CLUE_7] =true;
            score +=SCORE_CLUE_FOUND;
            cout<<"Clue 7 discovered succesfully, +10 points."<<endl;
        }
    }

    cout<<"Room inspection completed"<<endl;
    return true;
}







bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES])
{
    if (!((currentFloor== 1 || currentFloor ==2 || currentFloor==3 ||
           currentFloor ==4 || currentFloor== 5) &&
          (currentRoom ==1 || currentRoom==2 ||
           currentRoom ==3 || currentRoom ==4)))
    {
    cout<<"Invalid floor or room"<<endl;
    return false;
    }

    if (entityCount<0 || entityCount>MAX_ENTITIES_PER_ROOM)
    {
        cout<<"Invalid room data"<<endl;
        return false;
    }

    int f = currentFloor - 1;
    int r = currentRoom - 1;
    int itemIndex = -1;

    for (int i = 0; i<entityCount; i++)
    {
        if (roomEntities[f][r][i] ==itemSymbol)
        {
            itemIndex =i;
            break;
        }
    }

    if (itemIndex ==-1)
    {
        cout<<"This item is not present in the room"<<endl;
        return false;
    }

    if (itemSymbol ==ENT_CLUE_4 || itemSymbol == ENT_CLUE_2 ||itemSymbol ==ENT_CLUE_7 || itemSymbol == ENT_CAT || itemSymbol == ENT_CONTROL_PANEL || itemSymbol == ENT_PASSENGER || itemSymbol ==ENT_CABINET_TRAIN_KEY)
    {
        cout<<"this object cannot be collected directly"<<endl;
    return false;
    }

 if (itemSymbol !=ENT_ENERGY_PACK && itemSymbol !=ENT_EMERGENCY_TOOLKIT && itemSymbol !=ENT_OBSERVATION_TOKEN)
    {
        if (inventoryCount >=MAX_INVENTORY_CAPACITY)
        {
        cout<<"Inventory is full"<<endl;
            return false;
        }

        if (addItem(inventory, inventoryCount, itemSymbol) ==false)
        {
            cout<<"Unable to add item in the inventory"<<endl;
            return false;
        }
    }

    for (int i = itemIndex; i <entityCount-1; i++)
    {
        roomEntities[f][r][i]=roomEntities[f][r][i+1];
    }

    entityCount--;

    roomEntities[f][r][entityCount] =ENT_NONE;

    if (itemSymbol ==ENT_ENERGY_PACK)
    {
        applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
        cout<<"Energy Pack collected successfuly, +25 Energy."<<endl;
    }

    else if (itemSymbol==ENT_EMERGENCY_TOOLKIT)
    {
        applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
        cout<<"Emergency Toolkit collected successsfully, +15 Energy."<<endl;
    }

    else if (itemSymbol==ENT_OBSERVATION_TOKEN)
    {
        applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
        cout<<"Observation Token collected succesfully, +15 Time."<<endl;
    }

    else
    {
        applyResourceDelta(energy, time,COST_ITEM_PICKUP_ENERGY,COST_ITEM_PICKUP_TIME);
    }

    if (itemSymbol==ENT_MASTER_KEY)
    {
        objectives[OBJ_MASTER_KEY]=true;
        applyScoreDelta(score, SCORE_KEY_COLLECT);
    }

    else if (itemSymbol==ENT_FUSE)
    {
        objectives[OBJ_FUSE_COLLECTED]=true;
    }

    else if (itemSymbol==ENT_LIFT_PASS)
    {
        objectives[OBJ_LIFT_PASS]=true;

        objectives[OBJ_LIFT2_ACTIVE] = objectives[OBJ_FUSE_INSTALLED] && objectives[OBJ_LIFT_PASS];
        applyScoreDelta(score, SCORE_LIFT_PASS);
    }

    else if (itemSymbol==ENT_CAT_CARRIER)
    {
        objectives[OBJ_CAT_CARRIER]=true;
    }

    cout<<"Item collected successfully"<<endl;

    return true;
}





bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES])
{

    if (hasItem(inventory, inventoryCount, itemSymbol) ==false)
    {
        cout<<"You don't have this item in your inventory currently"<<endl;
        return false;
    }


    if (itemSymbol==ENT_FUSE)
    {
        if (currentFloor!=3 || currentRoom!=4)
        {
            cout<<"The Fuse can only be installed at Control Panel in F3-R4"<<endl;
            return false;
        }

        if (installFuseControlPanel(inventory, inventoryCount,objectives, score)==false)
        {
            cout<<"Unable to install the Fuse"<<endl;
            return false;
        }

        applyResourceDelta(energy, time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
        cout<<"Fuse successfully installed, lift 2 power restored."<<endl;
        return true;
    }

    else if (itemSymbol==ENT_MEDICAL_KIT)
    {
        if (currentFloor!=4 || currentRoom!= 1)
        {
            cout<<"The Medical Kit must be used at F4-R1 to rescue Passenger"<<endl;
            return false;
        }

        if (objectives[OBJ_PASSENGER_RESCUED]==true)
        {
            cout<<"the passenger has already been rescued"<<endl;
            return false;
        }

        if (removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT)==false)
        {
            return false;
        }

        objectives[OBJ_PASSENGER_RESCUED]=true;
        applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
        applyResourceDelta(energy, time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);

        cout<<"Passenger successfully rescued"<<endl;
        return true;
    }


    else if (itemSymbol==ENT_CAT_CARRIER)
    {
        if (currentFloor!=3 || currentRoom!=3)
        {
            cout<<"The Cat Carrier must be used in F3-R3 to secure the Cat"<<endl;
            return false;
        }

        if (objectives[OBJ_CAT_SECURED]==true)
        {
            cout<<"The Cat has already been secured"<<endl;
            return false;
        }

        objectives[OBJ_CAT_SECURED]=true;
        applyScoreDelta(score, SCORE_SECURE_CAT);
        applyResourceDelta(energy, time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);

        cout<<"The Cat has been safely secured"<<endl;
        return true;
    }


    else if (itemSymbol==ENT_CABINET_TRAIN_KEY)
    {
        if (currentFloor!=5 || currentRoom!=2)
        {
            cout<<"The Train Key can only be used at the F5-R2 Boarding Platform"<<endl;
            return false;
        }

        if (objectives[OBJ_PASSENGER_RESCUED]==false || objectives[OBJ_CAT_SECURED]==false)
       {
          cout<<"Rescue the passenger and secure the cat first"<<endl;
          return false;
        }

        if (objectives[OBJ_TRAIN_PREPARED]==true)
        {
            cout <<"The train has already been prepared"<<endl;
            return false;
        }

        objectives[OBJ_TRAIN_PREPARED]= true;
        applyScoreDelta(score, SCORE_PREPARE_TRAIN);
        applyResourceDelta(energy, time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);

        cout<<"Train successfully prepared and boarded"<<endl;
        return true;
    }

    cout<<"This item can't be used directly here"<<endl;
    return false;
}






bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount)
{
    if (currentFloor!=5 || currentRoom!= 1)
    {
        cout<<"You must be in the Security Room F5-R1 to unlock cabinet"<<endl;
        return false;
    }

    if (objectives[OBJ_CABINET_UNLOCKED]== true)
    {
        cout<< "The cabinet has already been unlocked before"<<endl;
        return false;
    }

    if (verifyCabinetCode(code, objectives)== false)
    {
        cout<<"incorrect code or missing clues, find all three clues first."<<endl;
        return false;
    }


    int f =currentFloor-1;
    int r =currentRoom-1;
    int keyIndex= -1;

    if (entityCount<0 || entityCount>MAX_ENTITIES_PER_ROOM)
    {
        cout<<"invalid room data"<<endl;
        return false;
    }

    for (int i = 0; i <entityCount; i++)
    {
        if (roomEntities[f][r][i]==ENT_CABINET_TRAIN_KEY)
        {
            keyIndex = i;
            break;
        }
    }

    if (keyIndex==-1)
    {
        cout<< "The cabinet or Train Key is not present in this room"<<endl;
        return false;
    }

    for (int i=keyIndex; i <entityCount - 1; i++)
    {
        roomEntities[f][r][i]=roomEntities[f][r][i + 1];
    }

    entityCount--;
    roomEntities[f][r][entityCount]=ENT_NONE;

    objectives[OBJ_CABINET_UNLOCKED]=true;
    applyScoreDelta(score, SCORE_CABINET_UNLOCK);

    objectives[OBJ_TRAIN_KEY]=true;
    applyScoreDelta(score, SCORE_TRAIN_KEY);

    cout<<"Cabinet unlocked successfully"<<endl;
    cout<< "You have obtained the Train Key"<<endl;

    return true;
}







bool checkEndConditions(int energy, int time,
                        const bool objectives[NUM_OBJECTIVES])
{
    if (objectives[OBJ_MISSION_WON] ==true || objectives[OBJ_MISSION_FAILED]==true)
    {
        return true;
    }

    if (objectives[OBJ_PASSENGER_RESCUED]==true && objectives[OBJ_CAT_SECURED] == true &&objectives[OBJ_TRAIN_PREPARED]==true)
    {
        return true;
    }

    if (energy<= 0 || time<= 0)
    {
        return true;
    }

    return false;
}