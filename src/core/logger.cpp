#include"logger.h"
#include"util.h"
#include<iostream>
#include<fstream>
#include<iomanip>
using namespace std;

static const char* objectiveNames[OBJ_MISSION_WON]={
"Master Key Collected","Clue Digit 4 Found","Clue Digit 2 Found",
"Clue Digit 7 Found","Cabinet Unlocked (Code 427)","Train Key Acquired",
"Fuse Collected","Fuse Installed at Control Panel","Lift Pass Collected",
"Lift 2 Fully Working","Passenger Rescued","Cat Carrier Collected",
"Cat Secured","Train Prepared & Boarded"
};

bool saveGameStateToFile(const char* filename,
int playerFloor,int playerRoom,
int energy,int time,int score,
const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,
const bool objectives[NUM_OBJECTIVES],int emergencyTripsLeft,
const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
ofstream fout(filename);
if(!fout){
return false;
}
fout<<"THE_LAST_TRAIN_SAVE"<<endl;
fout<<"PLAYER_FLOOR "<<playerFloor<<endl;
fout<<"PLAYER_ROOM "<<playerRoom<<endl;
fout<<"ENERGY "<<energy<<endl;
fout<<"TIME "<<time<<endl;
fout<<"SCORE "<<score<<endl;
fout<<"EMERGENCY_TRIPS "<<emergencyTripsLeft<<endl;
fout<<"INVENTORY_COUNT "<<inventoryCount<<endl;

fout<<"INVENTORY";
for(int i=0;i<inventoryCount;i++){
fout<<" "<<inventory[i];
}
fout<<endl<<"OBJECTIVES";
for(int i=0;i<NUM_OBJECTIVES;i++){
fout<<" "<<objectives[i];
}
fout<<endl;

for(int f=0;f<NUM_FLOORS;f++){
for(int r=0;r<ROOMS_PER_FLOOR;r++){
fout<<"ROOM "<<f+1<<" "<<r+1<<" "<<entityCounts[f][r];
for(int e=0;e<entityCounts[f][r];e++){
fout<<" "<<roomEntities[f][r][e];
}
fout<<endl;
}
}
return true;
}

bool loadGameStateFromFile(const char* filename,
int& playerFloor,int& playerRoom,
int& energy,int& time,int& score,
char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,
bool objectives[NUM_OBJECTIVES],int& emergencyTripsLeft,
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
ifstream fin(filename);
if(!fin){
return false;
}

char label[MAX_NAME_LEN];
fin>>setw(MAX_NAME_LEN)>>label;
if(!stringEquals(label,"THE_LAST_TRAIN_SAVE")){
return false;
}

fin>>setw(MAX_NAME_LEN)>>label>>playerFloor;
fin>>setw(MAX_NAME_LEN)>>label>>playerRoom;
fin>>setw(MAX_NAME_LEN)>>label>>energy;
fin>>setw(MAX_NAME_LEN)>>label>>time;
fin>>setw(MAX_NAME_LEN)>>label>>score;
fin>>setw(MAX_NAME_LEN)>>label>>emergencyTripsLeft;
fin>>setw(MAX_NAME_LEN)>>label>>inventoryCount;

if(fin.fail()||
playerFloor<1||playerFloor>NUM_FLOORS||
playerRoom<1||playerRoom>ROOMS_PER_FLOOR||
inventoryCount<0||inventoryCount>MAX_INVENTORY_CAPACITY){
return false;
}
energy=clampInt(energy,0,MAX_ENERGY);
time=clampInt(time,0,MAX_TIME);
emergencyTripsLeft=clampInt(emergencyTripsLeft,0,3);
fin>>setw(MAX_NAME_LEN)>>label;
for(int i=0;i<inventoryCount;i++){
fin>>inventory[i];
}

fin>>setw(MAX_NAME_LEN)>>label;
for(int i=0;i<NUM_OBJECTIVES;i++){
int value=0;
fin>>value;
objectives[i]=(value==1);
}

for(int i=0;i<TOTAL_ROOMS;i++){
int f=0,r=0,count=0;
fin>>setw(MAX_NAME_LEN)>>label>>f>>r>>count;
if(fin.fail()||f<1||f>NUM_FLOORS||r<1||r>ROOMS_PER_FLOOR||
count<0||count>MAX_ENTITIES_PER_ROOM){
return false;
}

entityCounts[f-1][r-1]=count;
for(int e=0;e<MAX_ENTITIES_PER_ROOM;e++){
roomEntities[f-1][r-1][e]=ENT_NONE;
}
for(int e=0;e<count;e++){
fin>>roomEntities[f-1][r-1][e];
}
}
return !fin.fail();
}

void writeGameSummaryReport(const char* filename,
int score,int remainingEnergy,int remainingTime,
const bool objectives[NUM_OBJECTIVES],bool victory){
ofstream fout(filename);
if(!fout){
cout<<"Error: could not write "<<filename<<endl;
return;
}
fout<<"==========================================="<<endl;
fout<<" THE LAST TRAIN - FINAL SESSION REPORT"<<endl;
fout<<"==========================================="<<endl;
fout<<"RESULT           : ";
if(victory)fout<<"VICTORY"<<endl;
else if(objectives[OBJ_MISSION_FAILED])fout<<"DEFEAT"<<endl;
else fout<<"QUIT (mission not finished)"<<endl;

fout<<"FINAL SCORE      : "<<score<<" / 520"<<endl;
fout<<"REMAINING ENERGY : "<<remainingEnergy<<" / "<<MAX_ENERGY<<endl;
fout<<"REMAINING TIME   : "<<remainingTime<<" / "<<MAX_TIME<<endl<<endl;
fout<<"OBJECTIVES CHECKLIST:"<<endl;
int completed=0;
for(int i=0;i<OBJ_MISSION_WON;i++){
fout<<(objectives[i]?"[X] ":"[ ] ")<<objectiveNames[i]<<endl;
if(objectives[i])completed++;
}
fout<<"Objectives Completed: "<<completed<<" / "<<OBJ_MISSION_WON<<endl<<endl;
fout<<"SESSION AUDIT:"<<endl;
if(victory)fout<<"- The train left with the passenger and the cat on board."<<endl;
if(remainingEnergy<=0)fout<<"- Energy reached 0."<<endl;
if(remainingTime<=0)fout<<"- Time reached 0."<<endl;
if(!victory&&remainingEnergy>0&&remainingTime>0){
fout<<"- The player stopped the game before finishing."<<endl;
}
fout<<(objectives[OBJ_PASSENGER_RESCUED]?"- Passenger: Rescued":"- Passenger: Not rescued")<<endl;
fout<<(objectives[OBJ_CAT_SECURED]?"- Cat      : Secured":"- Cat      : Not secured")<<endl;
fout<<(objectives[OBJ_TRAIN_KEY]?"- Train Key: Acquired":"- Train Key: Not acquired")<<endl;
}
