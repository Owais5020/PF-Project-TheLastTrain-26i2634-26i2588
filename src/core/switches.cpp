#include "switches.h"
#include "util.h"

// Door lock mechanics, lifts, and cabinet verification without structures

bool canUseLift1(int fromFloor, int toFloor)
{
    if ((fromFloor ==1 && toFloor ==2) || (fromFloor ==2 && toFloor ==1))
    {
        return true;
    }
    return false;
}

bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft)
{
    if (fromFloor == toFloor)
    {
        return false;
    }

    bool validFromFloor = (fromFloor == 2 || fromFloor == 4 || fromFloor == 5);
    bool validToFloor = (toFloor == 2 || toFloor == 4 || toFloor == 5);

    if (validFromFloor == false || validToFloor == false)
    {
        return false;
    }

    if (lift2Operational == true)
    {
        return true;
    }

    if (emergencyTripsLeft > 0)
    {
        return true;
    }

    return false;

}


bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount)
{
    for (int i = 0; i < inventoryCount; i++)
{
    if (inventory[i] == '<')
    {
        return true;
    }
}
return false;
}


bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                             bool objectives[NUM_OBJECTIVES], int& score)
                             {
    for (int i = 0; i < inventoryCount; i++)
    {
        if (inventory[i] == ENT_FUSE)
        {
            for (int j = i; j < inventoryCount - 1; j++)
            {
                inventory[j] = inventory[j + 1];
            }

            inventoryCount--;

            inventory[inventoryCount] = ENT_NONE;

            objectives[OBJ_FUSE_INSTALLED] = true;

            objectives[OBJ_LIFT2_ACTIVE] = objectives[OBJ_FUSE_INSTALLED] &&
                                           objectives[OBJ_LIFT_PASS];

            score += SCORE_INSTALL_FUSE;

            return true;
        }
    }

    return false;
}  

bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES])
{
    if (enteredCode == nullptr)
    {
        return false;
    }

    if (objectives[OBJ_CLUE_4] == false ||
        objectives[OBJ_CLUE_2] == false ||
        objectives[OBJ_CLUE_7] == false)
    {
        return false;
    }

    if (stringEquals(enteredCode, "427"))
    {
        return true;
    }

    return false;
}