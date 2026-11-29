# The Last Train - Programming Fundamentals Project

CS-1002: Programming Fundamentals (AI & DS)

A text-based rescue game written in procedural C++. The player moves through a
5-floor building (20 rooms), rescues an injured passenger and a stranded cat,
finds the clue digits 4, 2 and 7 to open the cabinet (code 427), repairs Lift 2
and boards the last train before Energy or Time runs out.

## Design Rules
- **No structs and no OOP.** All game data is stored in primitive types (`int`, `char`, `bool`) and arrays:
  - `char horizontalConn[5][3]` - door / window / locked door / wall between rooms on the same floor
  - `char roomEntities[5][4][5]` and `int entityCounts[5][4]` - items in every room
  - `char inventory[10]` and `int inventoryCount` - player's items
  - `bool objectives[16]` - progress flags (key, clues, fuse, passenger, cat, train...)
- All array indexes and user inputs are checked before use.
- No random numbers are used, so the same inputs always give the same outputs.

## Folder Structure
```
include/    header files (config.h, state.h, level.h, simulator.h, physics.h,
            switches.h, logger.h, util.h, viewer_iface.h)
src/core/   source files (main_core.cpp, level.cpp, simulator.cpp, physics.cpp,
            switches.cpp, logger.cpp, util.cpp, viewer_iface_core.cpp)
data/       building.txt (map), initial-state.txt (starting values)
out/        savegame.txt (saved game), game_summary.txt (final report)
docs/       Project_Diagram.jpg, Flowchart.png, ConsoleUI.png
```

## Build
Run this from the project folder (the one that contains `data`, `include` and `src`):
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```
The program compiles with no warnings.

## Run
```bash
./last_train
```
Always run it from the project folder, because it reads `data/...` and writes `out/...`.
The `out` folder must exist.

### Step by step
1. Choose `1` for a New Game or `2` to load `out/savegame.txt`.
2. For a new game, enter the starting floor (1-5) and room (1-4).
   F5-R2 (the train platform) cannot be the starting room.
3. Use the menu:

| Key | Action | Cost (Energy / Time) |
|-----|--------|----------------------|
| `1` | Move: enter target floor and room | Door/Stairs -2/-1, Window -3/-2, Lift -4/-3 |
| `2` | Inspect the room (shows items, finds clue digits) | -1/-1 |
| `3` | Collect an item (enter its symbol, e.g. `<`) | -1/-1 |
| `4` | Use an item (`*` in F3-R4, `%` in F4-R1, `@` in F3-R3, `^` in F5-R2) | -1/-1 |
| `5` | Unlock the cabinet in F5-R1 (code `427`, after all 3 clues) | -1/-1 |
| `6` | View objectives | free |
| `7` | Save game to `out/savegame.txt` | free |
| `0` | Exit (writes `out/game_summary.txt`) | free |

Invalid or rejected actions cost nothing.

4. The game ends with **MISSION COMPLETE** when the train is boarded with the
   passenger rescued and the cat secured, or **MISSION FAILED** when Energy or
   Time reaches 0. The final report is written to `out/game_summary.txt`.

## Save and Resume
1. During a game press `7` to save, then `0` to exit.
2. Run `./last_train` again and choose `2`. The game continues from the same
   room with the same energy, time, score, inventory and room items.

## Verifying Deterministic Output
Run the game twice with the same input file and compare the results:
```bash
./last_train < data/test-input-victory.txt > run1.txt
cp out/game_summary.txt summary1.txt

./last_train < data/test-input-victory.txt > run2.txt

diff run1.txt run2.txt
diff summary1.txt out/game_summary.txt
```
If `diff` prints nothing, both runs produced exactly the same output.
The sample input starts in F4-R2 and finishes the mission with **520 / 520** points.

## Scoring (520 max)
Master Key 10, Clues 3 x 10, Cabinet 30, Train Key 10, Passenger 100, Cat 100,
Fuse Installed 20, Lift Pass 20, Train Boarded 100, Victory Bonus 100.
