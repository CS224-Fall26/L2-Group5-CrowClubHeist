# The Crow Club Heist (C++ / SFML 2.6)

## Folder layout
```
CrowClubHeist/
  src/            all .hpp and .cpp files
  data/rooms.txt  walls, doors and guard spots of every room (read by the game)
  assets/         the pictures and the font
  CMakeLists.txt
```

## Build and run (macOS)
```
brew install cmake sfml@2
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix sfml@2)"
cmake --build build
./build/CrowClubHeist
```
Run it from the project folder (the one that contains `assets` and `data`).
Linux: `sudo apt install libsfml-dev cmake g++`, then the same cmake commands without the PREFIX part.

## About `string` and `using namespace std;`
Every header has `using namespace std;`, so the code says `string`, `cout`, `endl` (not `std::string`...). `string` is the easy text type: `a + b` joins, `a == b` compares, `a.size()` is the length. SFML names keep `sf::`.

## Where the sprite / texture code comes from
Lines marked `REFERENCE` in the code follow these pages exactly:
- SFML 2.6 tutorial, "Sprites and textures" (sections "Loading a texture" and "Ok, can I have my sprite now?"): https://www.sfml-dev.org/tutorials/2.6/graphics/sprite/
- GameFromScratch, "SFML C++ Tutorial - Spritesheets and Animation" (`sf::IntRect rectSourceSprite`, `setTextureRect`, a clock for the frame change): https://gamefromscratch.com/sfml-c-tutorial-spritesheets-and-animation/
- SFML 2.6 tutorial, "Drawing 2D stuff" (the loop `clear` / `draw` / `display`): https://www.sfml-dev.org/tutorials/2.6/graphics-draw.php

## Every function says where it is called
Above every function in the .cpp files there is a comment `//CALLED FROM: ...`. (If you change the code, update that comment.)

## Controls
- Menus: Up/Down/Left/Right, Enter, Esc.
- In a room: arrows or WASD to walk, TAB or 1-6 to switch crew, E at the artifact in the vault, Enter to close the fight box.
- In a puzzle: type the answer, Backspace to delete, Enter to send.

## Rules in short
Walk into a guard to fight. C = crew strength, G = guard strength.
- C > G: guard defeated, crew loses 1 usage.
- C = G: crew member lost, guard strength halved.
- C < G: crew member lost, guard unchanged.

Defeat all guards to unlock the door. In the vault, stand next to the artifact and press E: a timed puzzle opens
(a **missing letter**, a **riddle** or a **math question**, picked at random).
- Every answer you send costs 1 usage. A right answer wins the mission.
- If the time runs out, that crew member is lost and the next one gets a NEW puzzle.
- You lose when nobody with usage left can act.

## Features (same list as the proposal, now all done)
| # | Feature | Classes | Member | Status |
|---|---|---|---|---|
| 1 | Welcome menu and screen navigation | Game, Screen, MenuScreen | Zunaira | done |
| 2 | Choose a crew member | CrewSelectScreen, CrewMember, Character | Ayna | done |
| 3 | Kaz's intel and artifact choice | IntelScreen, Artifact, Mission | Ayna | done |
| 4 | Random mansion generation | Mansion, Floor (linked list of rooms), Room, GuardRoom, Guard | Zunaira (Mansion, Floor, Room) + Ayna (GuardRoom, Guard) | done |
| 5 | Top-down movement and doors | PlayScreen, CrewMember (move, animation), Room (isBlocked) | Zunaira (PlayScreen, Room) + Ayna (CrewMember move) | done |
| 6 | Guard fights | CrewMember (>, ==, loseUsage), Guard (weaken), GuardRoom (fight) | Ayna | done |
| 7 | Timed puzzles | **Puzzle** (ONE class: missing letter, riddle, math), PuzzleRoom, **PuzzleScreen** | Ayna (Puzzle, PuzzleScreen) + Zunaira (PuzzleRoom) | done |
| 8 | Dialogue | **Dialogue** (one table of lines), used by PlayScreen, PuzzleScreen, ResultScreen | Ayna | done |
| 9 | Win, lose and results | Mission (isWon, isLost), ResultScreen | Ayna | done |
| 10 | Sound | - | - | **dropped on purpose** (too difficult for now; the game is complete without it) |
| 11 | Play again and final testing | all classes | both | done (the menu starts a new mission again) |

Other things not in the game: climbing from floor 1 up to the target floor (the crew starts on the target floor).

Helper files that are not in the proposal list: `RoomInfo` (reads data/rooms.txt), `UI` (draws text and boxes), `HowToPlayScreen`.

## What changed in the final version
- **Guards do not walk:** `move` is no longer in `Character`. It is in `CrewMember` (with the walking animation and `getFeetBoxAt`). `Guard` only has a feet box and a picture.
- **ONE Puzzle class** with three kinds (missing letter, riddle, math). No Riddle / MissingLetter / Multiplication / PuzzleFactory classes.
- **Dialogue** is one small class: a table of lines (speaker x event). No linked list, no DialogueLine class.
- **No sound.** No vector anywhere (fixed arrays + a count variable).
- Functions nobody calls were removed, so every function in the code has a place where it is called (see the PDF: "Where is it called?").

## UML check
See `ClassDiagram_Final.pdf` (page 1 = game classes, page 2 = screens). Editable SVG files are in the same folder.

| UML relationship | Where it is in the code |
|---|---|
| Game owns Mission (0..1) | `Game::mission` (new in startMission, deleted in prepareNewMission / ~Game) |
| Game owns 6 CrewMember | `Game::crew` (new in the constructor, deleted in ~Game) |
| Game owns 3 Artifact | `Game::artifacts` |
| Game owns 1 Dialogue | `Game::dialogue` (a normal member object) |
| Mission uses 6 CrewMember (aggregation) | `Mission::crew` (pointers; Game deletes them) |
| Mission takes place in 1 Mansion (composition) | `Mission::mansion` (new, deleted in `~Mission`) |
| Mission targets 1 Artifact (association) | `Mission::target` |
| Mansion contains 3 Artifacts (aggregation) | `Mansion::artifacts` (pointers; not deleted by the mansion) |
| Mansion has 3 Floors (composition) | `Mansion::floors` (deleted in `~Mansion`) |
| Floor has 3 Rooms (composition) | `Floor::head`, a linked list through `Room::nextRoom` (deleted in `~Floor`) |
| GuardRoom guarded by 1..2 Guards (composition) | `GuardRoom::guards` (deleted in `~GuardRoom`) |
| PuzzleRoom holds 1 Artifact (association) | `PuzzleRoom::artifact` |
| PuzzleRoom locked by 1 Puzzle (composition) | `PuzzleRoom::puzzle` (new in the constructor, deleted in `~PuzzleRoom`) |

## Classes
| Class | Job |
|---|---|
| Game | window, main loop, owns crew, artifacts, mission, dialogue, current screen |
| Screen (abstract) + MenuScreen, HowToPlayScreen, IntelScreen, CrewSelectScreen, PlayScreen, PuzzleScreen, ResultScreen | the 7 screens |
| Character -> CrewMember, Guard | people in the rooms (only CrewMember walks) |
| Artifact | the treasures |
| Puzzle | one random puzzle (missing letter, riddle or math) |
| Dialogue | the lines the people say |
| Room -> GuardRoom -> PuzzleRoom | the rooms (PuzzleRoom = vault) |
| Floor, Mansion | 3 rooms per floor (linked list), 3 floors |
| Mission | one run: crew, mansion, target, status, active crew member, current room |
| RoomInfo | facts about a room, read from data/rooms.txt |
| UI | helper functions that draw text and boxes |

## OOP map
- **Inheritance + virtual:** `Character` <- `CrewMember`, `Guard` (`draw` is overridden in both); `Room` <- `GuardRoom` <- `PuzzleRoom`; `Screen` <- 7 screens.
- **Abstract class:** `Screen` has pure virtual functions (`= 0`).
- **Polymorphism:** `Game` calls `Screen::handleEvent / update / draw` through one `Screen*`. `PlayScreen` calls `Room::getTouchedGuard / fight / draw` through a `Room*` without knowing the room type.
- **Operator overloading:** `CrewMember::operator>` and `operator==` compare strength with a `Guard` (used in `GuardRoom::fight`).
- **Linked list:** `Floor` keeps the first room, each `Room` points to the next one. `Mission` moves along it with `goToNextRoom()`.
- **Memory:** plain pointers with `new` and `delete`. Each class that creates objects deletes them in its destructor (Mission -> Mansion -> Floor -> Room -> Guard / Puzzle).

## Work split (12 classes each, nothing shared)
**Ayna**
- Main classes: Character, CrewMember, Guard, Artifact, Puzzle, Dialogue, Mission, GuardRoom
- Screens: IntelScreen, CrewSelectScreen, PuzzleScreen, ResultScreen

**Zunaira**
- Main classes: Game (and main.cpp), Room, PuzzleRoom, Floor, Mansion, RoomInfo, UI
- Screens: Screen (the abstract parent), MenuScreen, HowToPlayScreen, PlayScreen

The PDF `CrowClubHeist_Viva_Guide.pdf` explains every line of both parts (Part A = Ayna, Part B = Zunaira).
More: `LEARNING_RESOURCES.md` (where to learn SFML and each C++ idea) and `CREDITS.md`.
