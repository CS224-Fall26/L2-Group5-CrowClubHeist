#include "PuzzleScreen.hpp"
#include "Game.hpp"
#include "UI.hpp"
#include <iostream>
#include <string>
PuzzleScreen::PuzzleScreen(Game* newGame) : Screen(newGame){
    mission = game->getMission();
    typed = "";
    totalTime = (float)mission->getActive()->getPuzzleTime();
    timeLeft = totalTime;
    message = "";
    saidHurry = false;
    if (!background.loadFromFile("assets/rooms/study.png")){
        cout << "Could not load the background picture" << endl;
    }
}


void PuzzleScreen::handleEvent(const sf::Event& event){
    Puzzle* puzzle = mission->getCurrentRoom()->getPuzzle();

    if (event.type == sf::Event::TextEntered){
        int letter = event.text.unicode;
        bool isLetter = (letter >= 'a' && letter <= 'z') || (letter >= 'A' && letter <= 'Z');
        bool isDigit = (letter >= '0' && letter <= '9');
        if (isLetter == true || isDigit == true){
            if (puzzle->isMissingLetter() == true){
                if (isLetter == true){
                    typed = string(1, (char)letter);   
                }
            }
            else if (typed.size() < 14){              
                typed = typed + (char)letter;
            }
        }
    }
    else if (event.type == sf::Event::KeyPressed){
        if (event.key.code == sf::Keyboard::BackSpace && typed.size() > 0){
            typed.erase(typed.size() - 1, 1);   //removes the last letter
        }
        else if (event.key.code == sf::Keyboard::Enter && typed.size() > 0){
            submitAnswer();
        }
    }
}


void PuzzleScreen::submitAnswer(){
    CrewMember* member = mission->getActive();
    Puzzle* puzzle = mission->getCurrentRoom()->getPuzzle();

    member->loseUsage();
    if (puzzle->isCorrect(typed) == true){
        mission->setWon();                      
        game->changeScreen(SCREEN_RESULT);
    }
    else if (member->isExhausted() == true){   
        giveUp("Crew lost: no crew member with usage left can continue.");
    }
    else{
        message = member->getName() + ": \"" + game->getDialogue()->getLine(member->getName(), EVENT_PUZZLE_WRONG) + "\"";
        typed = "";
    }
}


void PuzzleScreen::giveUp(string reasonIfNobody){
    mission->getCurrentRoom()->newPuzzle();     
    if (mission->makeSureActiveCanAct() == false){
        mission->setLost(reasonIfNobody);
        game->changeScreen(SCREEN_RESULT);
    }
    else{
        game->changeScreen(SCREEN_PLAY);         
    }
}


void PuzzleScreen::update(float dt){
    timeLeft = timeLeft - dt;

    if (timeLeft <= 5.0f && timeLeft > 0.0f && saidHurry == false){
        CrewMember* member = mission->getActive();
        message = member->getName() + ": \"" + game->getDialogue()->getLine(member->getName(), EVENT_PUZZLE_LAST_SECONDS) + "\"";
        saidHurry = true;
    }

    if (timeLeft <= 0.0f){
        mission->getActive()->markLost();
        giveUp("Time ran out and no crew member is left.");
    }
}


void PuzzleScreen::drawLetterBoxes(sf::RenderWindow& window, string question){
    int count = question.size();
    float boxWidth = 72.0f;
    float gap = 12.0f;
    float totalWidth = count * boxWidth + (count - 1) * gap;
    float startX = 855.0f - totalWidth / 2.0f;  

    for (int i = 0; i < count; i++){
        float x = startX + i * (boxWidth + gap);
        bool missing = (question[i] == '_');

        sf::RectangleShape box(sf::Vector2f(boxWidth, 90.0f));
        box.setPosition(x, 214.0f);
        box.setFillColor(sf::Color(23, 16, 12));
        box.setOutlineThickness(3.0f);
        if (missing == true){
            box.setOutlineColor(sf::Color(255, 215, 90));   
        }
        else{
            box.setOutlineColor(sf::Color(110, 74, 44));
        }
        window.draw(box);

        string letter = string(1, question[i]);
        sf::Color color = COLOR_CREAM;
        if (missing == true){
            letter = "?";
            color = sf::Color(255, 215, 90);
        }
        drawText(window, letter, 52, x + boxWidth / 2.0f, 224.0f, color, ALIGN_CENTER);
    }
}


void PuzzleScreen::drawWrapped(sf::RenderWindow& window, string text, float x, float y){
    int cut = text.find(' ', text.size() / 2);   
    if (cut == (int)string::npos || text.size() < 20){
        cut = text.size();
    }
    drawText(window, text.substr(0, cut), 30, x, y, COLOR_CREAM, ALIGN_CENTER);
    if (cut < (int)text.size()){
        drawText(window, text.substr(cut + 1), 30, x, y + 44.0f, COLOR_CREAM, ALIGN_CENTER);
    }
}

void PuzzleScreen::draw(sf::RenderWindow& window){
    CrewMember* member = mission->getActive();
    Room* room = mission->getCurrentRoom();
    Puzzle* puzzle = room->getPuzzle();

    sf::Sprite picture;
    picture.setTexture(background);
    picture.setScale(sf::Vector2f(5.0f, 5.0f));
    picture.setPosition(sf::Vector2f((WINDOW_WIDTH - background.getSize().x * 5.0f) / 2.0f, -40.0f));
    window.draw(picture);
    sf::RectangleShape shade(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    shade.setFillColor(sf::Color(26, 12, 12, 165));
    window.draw(shade);

    //top left: where we are
    drawPanel(window, 32, 24, 348, 58);
    drawText(window, "FLOOR " + to_string(mission->getFloorNumber()) + " - VAULT", 25, 51, 36);

    //left: the crew member who is trying
    member->drawAt(window, 190, 395, 10.0f, DIR_DOWN, 0);
    drawPanel(window, 133, 577, 235, 64);
    drawText(window, member->getName(), 21, 250, 583, COLOR_CREAM, ALIGN_CENTER);
    drawText(window, "Usage " + to_string(member->getUsage()) + "  -  Time " + to_string(member->getPuzzleTime()) + " s",
             16, 250, 611, COLOR_GOLD, ALIGN_CENTER);

    //right: the terminal
    drawPanel(window, 473, 63, 765, 615, sf::Color(36, 22, 22, 240));
    drawText(window, "VAULT TERMINAL", 32, 855, 78, COLOR_CREAM, ALIGN_CENTER);
    drawText(window, puzzle->getType() + " puzzle", 19, 855, 124, sf::Color(184, 170, 160), ALIGN_CENTER);

    if (puzzle->isMissingLetter() == true){
        drawText(window, "Which letter is missing?", 26, 855, 165, COLOR_CREAM, ALIGN_CENTER);
        drawLetterBoxes(window, puzzle->getQuestion());
    }
    else{
        drawWrapped(window, puzzle->getQuestion(), 855, 190);
    }

    //the clock: the number and a bar that gets shorter.
    int secondsLeft = (int)timeLeft + 1;
    if (secondsLeft < 0){
        secondsLeft = 0;
    }
    sf::Color clockColor = sf::Color(255, 120, 100);
    drawText(window, "TIME LEFT", 17, 510, 340, sf::Color(184, 170, 160));
    drawText(window, to_string(secondsLeft) + " s", 50, 1198, 322, clockColor, ALIGN_RIGHT);

    sf::RectangleShape barBack(sf::Vector2f(690, 25));
    barBack.setPosition(510, 393);
    barBack.setFillColor(sf::Color(50, 32, 28));
    window.draw(barBack);
    float fraction = timeLeft / totalTime;      //1.0 = full, 0.0 = empty
    if (fraction < 0.0f){
        fraction = 0.0f;
    }
    sf::RectangleShape barFill(sf::Vector2f(684 * fraction, 19));
    barFill.setPosition(513, 396);
    barFill.setFillColor(sf::Color(240, 110, 90));
    window.draw(barFill);

    //the answer box
    drawText(window, "YOUR ANSWER", 17, 510, 460, sf::Color(184, 170, 160));
    sf::RectangleShape answerBox(sf::Vector2f(300, 72));
    answerBox.setPosition(512, 487);
    answerBox.setFillColor(sf::Color(23, 16, 12));
    answerBox.setOutlineThickness(3.0f);
    answerBox.setOutlineColor(COLOR_GOLD);
    window.draw(answerBox);
    drawText(window, typed, 40, 530, 497, COLOR_CREAM);

    drawText(window, "Press Enter to submit.", 23, 840, 497, COLOR_CREAM);
    drawText(window, "Each attempt costs 1 usage.", 19, 840, 531, COLOR_GOLD);

    //the hint, and the dialogue line (wrong answer / hurry)
    drawText(window, puzzle->getHint(), 22, 510, 580, sf::Color(201, 239, 216));
    drawText(window, message, 20, 510, 620, COLOR_GOLD);
    drawText(window, "Type your answer + Backspace + Enter", 16, 1200, 650, sf::Color(184, 170, 160), ALIGN_RIGHT);
}
