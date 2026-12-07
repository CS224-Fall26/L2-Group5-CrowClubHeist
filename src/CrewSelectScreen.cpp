// CrewSelectScreen.cpp
#include "CrewSelectScreen.hpp"
#include "Game.hpp"
#include "UI.hpp"
#include <string>
//set screen up
//CALLED FROM: runs by itself when the object is created: Game::showNextScreen
CrewSelectScreen::CrewSelectScreen(Game* newGame, bool newViewOnly) : Screen(newGame){
    viewOnly=newViewOnly;
    choice=0;
     timer=0.0f;
}

void CrewSelectScreen::handleEvent(const sf::Event& event){
    if (event.type != sf::Event::KeyPressed){
        return;
    }
    int count = game->getCrewCount();//how many crew members are there? (6 hone chhaye

    if (event.key.code == sf::Keyboard::Left){
        choice = (choice + count - 1) % count;
    }
    else if (event.key.code == sf::Keyboard::Right){
        choice = (choice + 1) % count;
    }

    else if (event.key.code == sf::Keyboard::Escape){
        if (viewOnly == true){
            game->changeScreen(SCREEN_MENU);
        }
        else{
            game->changeScreen(SCREEN_INTEL);
        }
    }
    
    else if (event.key.code == sf::Keyboard::Enter){
        if (viewOnly == true){
            game->changeScreen(SCREEN_MENU);
        }
        else{
            game->startMission(choice);
        }
    }
}


void CrewSelectScreen::update(float dt){
    timer = timer + dt;
}


void CrewSelectScreen::draw(sf::RenderWindow& window){
    if (viewOnly == true){
        drawText(window, "THE CREW", 40, 640, 28, COLOR_GOLD, ALIGN_CENTER);
        drawText(window, "Usage is rolled again at the start of every mission.", 20, 640, 88, COLOR_CREAM, ALIGN_CENTER);
    }
    else{
        drawText(window, "CHOOSE YOUR FIRST CREW MEMBER", 40, 640, 28, COLOR_GOLD, ALIGN_CENTER);
        
        Artifact* target = game->getArtifact(game->getSelectedArtifact());

        drawText(window, "Target: " + target->getName() + "   (usage was rolled for this mission)", 20, 640, 88, COLOR_CREAM, ALIGN_CENTER);
    }

    for (int i = 0; i < game->getCrewCount(); i++){
        CrewMember* member = game->getCrewMember(i);
        float x = 40.0f + i * 200.0f; 
        float y = 140.0f;

        int column = 0;
        if (i == choice){
            drawPanel(window, x, y, 185, 340, COLOR_PANEL_SELECTED, COLOR_GOLD); 
            column = 1 + (int)(timer * 6.0f) % 2; 
        }

        else{
            drawPanel(window, x, y, 185, 340, COLOR_PANEL, sf::Color(120, 90, 60));
        }

        member->drawAt(window, x + 92.5f - 48.0f, y + 24, 8.0f, DIR_DOWN, column);
        drawText(window, member->getName(), 26, x + 92.5f, y + 165, COLOR_CREAM, ALIGN_CENTER);
        drawText(window, "Strength  " + to_string(member->getStrength()), 18, x + 20, y + 215);
        drawText(window, "Usage     " + to_string(member->getUsage()), 18, x + 20, y + 245);
        drawText(window, "Puzzle    " + to_string(member->getPuzzleTime()) + " s", 18, x + 20, y + 275);
    }

    drawPanel(window, 40, 520, 1200, 100);
    CrewMember* chosen = game->getCrewMember(choice);
    drawText(window, chosen->getName() + ": " + chosen->getDescription(), 22, 70, 535);
    drawText(window, "\"" + chosen->getQuote() + "\"", 22, 70, 575, COLOR_GOLD);
    if (viewOnly == true){
        drawText(window, "Left / Right look at the crew    Esc back", 18, 640, 660, COLOR_GOLD, ALIGN_CENTER);
    }
    else{
        drawText(window, "Left / Right choose    Enter start mission    Esc back", 18, 640, 660, COLOR_GOLD, ALIGN_CENTER);
    }
}
