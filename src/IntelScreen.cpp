#include "IntelScreen.hpp"
#include "Game.hpp"
#include "UI.hpp"
#include <cmath>
#include <string>

IntelScreen::IntelScreen(Game* newGame, bool newViewOnly) : Screen(newGame){
    viewOnly = newViewOnly;
    choice = 0;
    timer = 0.0f;
}

void IntelScreen::handleEvent(const sf::Event& event){
    if (event.type != sf::Event::KeyPressed){
        return;
    }

    int count = game->getArtifactCount();

    if (event.key.code == sf::Keyboard::Up){
        choice = (choice + count - 1) % count;
    }
    else if (event.key.code == sf::Keyboard::Down){
        choice = (choice + 1) % count;
    }
    else if (event.key.code == sf::Keyboard::Escape){
        game->changeScreen(SCREEN_MENU);
    }
    else if (event.key.code == sf::Keyboard::Enter){
        if (viewOnly == true){
            game->changeScreen(SCREEN_MENU);
        }
        else{
            game->setSelectedArtifact(choice);
            game->changeScreen(SCREEN_CREW);
        }
    }
}

void IntelScreen::update(float dt){
    timer = timer + dt;
}

void IntelScreen::draw(sf::RenderWindow& window){
    drawText(window, "KAZ'S INTEL", 44, 640, 28, COLOR_GOLD, ALIGN_CENTER);
    drawText(window, "Choose the artifact the crew will steal.", 20, 640, 90, COLOR_CREAM, ALIGN_CENTER);

    int targetFloor = game->getArtifact(choice)->getFloorNumber();

    drawPanel(window, 60, 140, 500, 330);
    drawText(window, "MANSION MAP", 22, 310, 150, COLOR_GOLD, ALIGN_CENTER);

    for (int floorNumber = 3; floorNumber >= 1; floorNumber--){
        float y = 200.0f + (3 - floorNumber) * 84.0f;
        bool isTargetFloor = (floorNumber == targetFloor);

        drawText(window, "Floor " + to_string(floorNumber), 20, 80, y + 22);

        for (int room = 0; room < 3; room++){
            float x = 200.0f + room * 115.0f;
            bool isVault = (room == 2);

            sf::RectangleShape box(sf::Vector2f(100, 64));
            box.setPosition(x, y);
            if (isVault == true){
                box.setFillColor(sf::Color(90, 70, 30));
            }
            else{
                box.setFillColor(sf::Color(60, 42, 34));
            }
            box.setOutlineThickness(3);
            if (isTargetFloor == true){
                box.setOutlineColor(COLOR_GOLD);
            }
            else{
                box.setOutlineColor(sf::Color(110, 80, 60));
            }
            window.draw(box);

            if (isVault == true){
                drawText(window, "VAULT", 16, x + 50, y + 8, COLOR_CREAM, ALIGN_CENTER);
                if (isTargetFloor == true){
                    int blink = (int)(120 + 100 * sin(timer * 5.0f));
                    drawText(window, "TARGET", 18, x + 50, y + 34, sf::Color(255, blink, 100), ALIGN_CENTER);
                }
            }
            else{
                drawText(window, "Room " + to_string(room + 1), 16, x + 50, y + 8, COLOR_CREAM, ALIGN_CENTER);
            }
        }
    }

    for (int i = 0; i < game->getArtifactCount(); i++){
        Artifact* artifact = game->getArtifact(i);
        float y = 140.0f + i * 110.0f;

        if (i == choice){
            drawPanel(window, 620, y, 600, 96, COLOR_PANEL_SELECTED, COLOR_GOLD);
        }
        else{
            drawPanel(window, 620, y, 600, 96, COLOR_PANEL, sf::Color(120, 90, 60));
        }

        sf::Sprite icon;

        icon.setTexture(artifact->getIcon());
        icon.setScale(sf::Vector2f(6.0f, 6.0f));
        icon.setPosition(sf::Vector2f(640, y + 12));
        window.draw(icon);

        drawText(window, artifact->getName() + "   (Floor " + to_string(artifact->getFloorNumber()) + ")", 26, 740, y + 12);
        drawText(window, artifact->getDescription(), 16, 740, y + 54);
    }

    drawPanel(window, 60, 510, 1160, 110);
    drawText(window, "Kaz: \"The deeper the artifact, the stronger the guards. Pick wisely.\"", 22, 90, 535);
    drawText(window, "Guard strength: floor 1 = 2-5, floor 2 = 4-8, floor 3 = 7-10.", 18, 90, 580, COLOR_GOLD);

    if (viewOnly == true){
        drawText(window, "Up / Down look at the artifacts    Esc back", 18, 640, 660, COLOR_GOLD, ALIGN_CENTER);
    }
    else{
        drawText(window, "Up / Down choose    Enter confirm    Esc back", 18, 640, 660, COLOR_GOLD, ALIGN_CENTER);
    }
}
