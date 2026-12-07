# Where to Learn What This Project Uses

For code understanding, every `.hpp`/`.cpp` file also has a `LEARN` line in its top comment!!

## SFML(Graphics Library / GUI)

Official SFML 2.6 tutorials, in the order that matches our code:

- **Tutorial Index:** https://www.sfml-dev.org/tutorials/2.6/
- **Class Reference:** https://www.sfml-dev.org/documentation/2.6.1/

| Topic | Tutorial | Where Used |
| :--- | :--- | :--- |
| Opening a window, main loop | https://www.sfml-dev.org/tutorials/2.6/window-window.php | `Game::Game`, `Game::run` |
| Events (key pressed, text typed, window closed) | https://www.sfml-dev.org/tutorials/2.6/window-events.php | `Game::run`, `Screen::handleEvent`, `PuzzleScreen::handleEvent` |
| Keyboard input (holding a key) | https://www.sfml-dev.org/tutorials/2.6/window-inputs.php | `PlayScreen::moveActive` |
| Drawing 2D objects (`clear` / `draw` / `display`) | https://www.sfml-dev.org/tutorials/2.6/graphics-draw.php | `Game::run`, all `draw` methods |
| Sprites and textures | https://www.sfml-dev.org/tutorials/2.6/graphics-sprite.php | `Character`, `Room`, `Artifact` |
| Text and fonts | https://www.sfml-dev.org/tutorials/2.6/graphics-text.php | `drawText` (`UI.cpp`) |
| Shapes (rectangles, circles) | https://www.sfml-dev.org/tutorials/2.6/graphics-shape.php | `drawPanel`, door, pedestal, badges |
| Views (room camera/zoom) | https://www.sfml-dev.org/tutorials/2.6/graphics-view.php | `PlayScreen::draw` |
| Time (clock and delta time) | https://www.sfml-dev.org/tutorials/2.6/system-time.php | `Game::run` |

## C++ Concepts Used

| Concept | Where Used |
| :--- | :--- |
| Classes, constructors, getters, access specifiers | Every class |
| Inheritance (`class Guard : public Character`) | `Character` -> `CrewMember` / `Guard`, `Room` -> `GuardRoom` -> `PuzzleRoom`, `Screen` -> 7 screens |
| Virtual functions & overriding | `Room::draw`, `Character::draw`, `Room::isNearArtifact`, etc. |
| Abstract classes & pure virtual methods (`= 0`) | `Screen` |
| Polymorphism (`Screen*` / `Room*` dispatch) | `Game::run`, `PlayScreen` |
| Operator overloading (`operator>`, `operator==`) | `CrewMember` (used in `GuardRoom::fight`) |
| Raw pointers, `new`/`delete`, destructors | `GuardRoom`, `Floor`, `Mansion`, `Mission`, `Game` |
| Fixed arrays + a count variable (no `vector`) | `Mission::crew`, `GuardRoom::guards`, `Mansion::floors`, `Game::crew` |
| `string` functions (`find`, `substr`, `erase`, `size`) | `Puzzle`, `PuzzleScreen`, `RoomInfo` |
| Typing text (`sf::Event::TextEntered`) | `PuzzleScreen::handleEvent` |
| Tables of text (2D array of strings) | `Dialogue.cpp` (`LINES[7][7]`) |
| Linked list | `Floor` -> `Room::nextRoom`; `Mission::goToNextRoom` |
| `rand()` and `srand()` | `GuardRoom`, `Mansion`, `CrewMember::rollUsage`, `Puzzle` |
| File I/O (`ifstream`) | `loadRoomInfos` (`RoomInfo.cpp`) |

## OOP Relationships

- **Inheritance:** Child class "is a" parent (`Guard` is a `Character`).
- **Composition (solid diamond):** Owner creates and destroys parts (`Mansion` -> `Floor` -> `Room` -> `Guard`).
- **Aggregation (hollow diamond):** Owner references independent objects (`Mission` uses the 6 `CrewMember` instances).
- **Association (arrow):** Class references/interacts with another (`Mission` -> `Artifact`).

## Exact references for sprites, textures and animation (the code follows these pages)
| What | Page | Our code |
|---|---|---|
| `if (!texture.loadFromFile(...))` | SFML 2.6 tutorial "Sprites and textures", section "Loading a texture": https://www.sfml-dev.org/tutorials/2.6/graphics/sprite/ | `Character.cpp`, `Room.cpp`, `Guard.cpp`, `Artifact.cpp` |
| `sf::Sprite`, `setTexture`, `setTextureRect`, `setPosition(sf::Vector2f(...))`, `setScale(sf::Vector2f(...))`, `window.draw(sprite)` | same page, section "Ok, can I have my sprite now?" | `Character::drawAt`, screens, `Room::draw` |
| `sf::IntRect rectSourceSprite`, `setTextureRect(rectSourceSprite)` | GameFromScratch "SFML C++ Tutorial - Spritesheets and Animation": https://gamefromscratch.com/sfml-c-tutorial-spritesheets-and-animation/ | `Character::drawAt`, `Room::draw` (fire) |
| a clock decides when the frame changes | same GameFromScratch page | `CrewMember::updateAnimation` |
| `window.clear / draw / display` loop | SFML 2.6 tutorial "Drawing 2D stuff", section "The drawing window": https://www.sfml-dev.org/tutorials/2.6/graphics-draw.php | `Game::run` |
