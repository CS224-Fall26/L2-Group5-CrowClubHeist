#include "Character.hpp"
#include <iostream>
//REFERENCE for the sprite and texture lines in this file (same code, same order): SFML official tutorial 2.6, "Sprites and textures"
//https://www.sfml-dev.org/tutorials/2.6/graphics/sprite/   (sections "Loading a texture" and "Ok, can I have my sprite now?")

Character::Character(string newName, int newStrength, string sheetName){
    name = newName;
    strength = newStrength;
    x = 0.0f;
    y = 0.0f;

    
    string path = "assets/characters/" + sheetName + "_sheet.png";
    if (!texture.loadFromFile(path)){   
        cout << "Could not load " << path << endl;
    }
}

Character::~Character(){}

//CALLED FROM: CrewSelectScreen::draw, IntelScreen::draw, PlayScreen::enterRoom, PlayScreen::handleEvent, PlayScreen::startFight, PlayScreen::closeFight ... and 5 more [same name in 4 classes: the real object decides which one runs]
string Character::getName() const{
    return name;
}

//CALLED FROM: CrewSelectScreen::draw, PlayScreen::startFight, PlayScreen::drawGuardNumbers, PlayScreen::drawHud
int Character::getStrength() const{
    return strength;
}

//CALLED FROM: PlayScreen::handleEvent, PlayScreen::moveActive, PlayScreen::closeFight, PlayScreen::drawGuardNumbers
float Character::getX() const{
    return x;
}

//CALLED FROM: PlayScreen::handleEvent, PlayScreen::moveActive, PlayScreen::closeFight, PlayScreen::drawGuardNumbers
float Character::getY() const{
    return y;
}

//CALLED FROM: Character::drawAt, Guard::draw, GuardRoom::GuardRoom, IntelScreen::draw, MenuScreen::draw, PlayScreen::enterRoom ... and 11 more
void Character::setPosition(float newX, float newY){
    x = newX;
    y = newY;
}

sf::FloatRect Character::getFeetBox() const{
    return sf::FloatRect(x + FEET_LEFT, y + FEET_TOP, FEET_WIDTH, FEET_HEIGHT);
}

void Character::drawAt(sf::RenderWindow& window, float screenX, float screenY, float scale, int row, int column){
    sf::IntRect rectSourceSprite(column * FRAME_WIDTH, row * FRAME_HEIGHT, FRAME_WIDTH, FRAME_HEIGHT);
    sprite.setTexture(texture);
    sprite.setTextureRect(rectSourceSprite);
    sprite.setPosition(sf::Vector2f(screenX, screenY));   //absolute position
    sprite.setScale(sf::Vector2f(scale, scale));          //absolute scale factor
    window.draw(sprite);
}

void Character::draw(sf::RenderWindow& window){
    drawAt(window, x, y, 1.0f, DIR_DOWN, 0);
}
