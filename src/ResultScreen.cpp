#include "ResultScreen.hpp"
#include "Game.hpp"
#include "UI.hpp"
#include <iostream>
#include <cmath>
#include <string>
ResultScreen::ResultScreen(Game* newGame) : Screen(newGame) {
    won = game->getMission()->isWon();
    timer = 0.0f;
    if (won == true) {
        if (!background.loadFromFile("assets/rooms/study.png")){ // happy background for winning
            cout << "Could not load the background picture" << endl;
        }
    }
    else {
        if (!background.loadFromFile("assets/rooms/bedroom.png")){ // sad background for losing
            cout << "Could not load the background picture" << endl;
        }
    }
}


void ResultScreen::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Escape) {
            game->changeScreen(SCREEN_MENU);
        }
    }
}


void ResultScreen::update(float dt) {
    timer = timer + dt;
}

void ResultScreen::draw(sf::RenderWindow& window) {
    sf::Sprite picture;
    picture.setTexture(background);
    picture.setScale(sf::Vector2f(5.0f, 5.0f));
    picture.setPosition(sf::Vector2f((WINDOW_WIDTH - background.getSize().x * 5.0f) / 2.0f, -40.0f));
    window.draw(picture);
    
    sf::RectangleShape shade(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    shade.setFillColor(sf::Color(10, 6, 10, 200));
    window.draw(shade);

    if (won == true) {
        drawText(window, "MISSION SUCCESSFUL", 56, 640, 60, COLOR_GREEN, ALIGN_CENTER);
    }
    else {
        drawText(window, "MISSION FAILED", 56, 640, 60, COLOR_RED, ALIGN_CENTER);
    }
    
    Mission* mission = game->getMission();
    if (mission == nullptr) {
        return; 
    }

    
    if (won == true) {
        drawText(window, mission->getActive()->getName() + " stole the " + mission->getTarget()->getName() + "!", 24, 640, 140, COLOR_CREAM, ALIGN_CENTER);
    }
    else {
        drawText(window, mission->getFailureReason(), 24, 640, 140, COLOR_CREAM, ALIGN_CENTER);
    }

    
    if (won == true) {
        sf::Sprite icon;
        icon.setTexture(mission->getTarget()->getIcon());
        icon.setScale(sf::Vector2f(8.0f, 8.0f));
        icon.setPosition(sf::Vector2f(640 - 48.0f, 218.0f + 5.0f * sin(timer * 3.0f)));
        window.draw(icon);
    }

    Dialogue* dialogue = game->getDialogue();
    string speaker = "Kaz";
    int event = EVENT_MISSION_LOST;
    if (won == true) {
        speaker = mission->getActive()->getName();
        event = EVENT_MISSION_WON;
    }
    drawText(window, speaker + ": \"" + dialogue->getLine(speaker, event) + "\"", 22, 640, 180, COLOR_GOLD, ALIGN_CENTER);

    drawPanel(window, 340, 335, 600, 295);
    drawText(window, "Crew report   -   rooms cleared: " + to_string(mission->getRoomsCleared()) + "/3", 24, 640, 345, COLOR_GOLD, ALIGN_CENTER);
    
    for (int i = 0; i < mission->getCrewCount(); i++) {
        CrewMember* member = mission->getCrewMember(i);
        float y = 395.0f + i * 36.0f;

        string status;
        sf::Color color = COLOR_CREAM;
        
        if (member->isLost() == true){
            status = "LOST";
            color = COLOR_RED;
        }
        else if (member->isExhausted() == true) {
            status = "exhausted";
        }
        else {
            status = "usage left: " + to_string(member->getUsage());
        }
        
        drawText(window, member->getName(), 20, 380, y, color);
        drawText(window, status, 20, 900, y, color, ALIGN_RIGHT);
    }
    
    drawText(window, "Press Enter to return to the menu", 20, 640, 660, COLOR_GOLD, ALIGN_CENTER);
}
