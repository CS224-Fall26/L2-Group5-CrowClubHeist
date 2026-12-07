#include "Guard.hpp"
#include <iostream>

//CALLED FROM: runs by itself when the object is created: GuardRoom::GuardRoom
Guard::Guard(int newStrength) : Character("Guard", newStrength, "Guard"){ 
    //the part after the colon above calls the Character constructor first
    defeated = false;
    revealed = false;
    if (!defeatedTexture.loadFromFile("assets/characters/Guard_defeated.png")){
        cout << "Could not load Guard_defeated.png" << endl;
    }
}


void Guard::weaken(){
    strength = strength / 2; 
    if (strength < 1){ 
        strength = 1;
    }
}

//CALLED FROM: GuardRoom::fight
void Guard::defeat(){
    defeated = true;
}

//CALLED FROM: GuardRoom::draw, GuardRoom::allGuardsDefeated, GuardRoom::getTouchedGuard, PlayScreen::drawGuardNumbers
bool Guard::isDefeated() const{
    return defeated;
}

//CALLED FROM: GuardRoom::onEnter
void Guard::reveal(){
    revealed = true;
}

//CALLED FROM: PlayScreen::drawGuardNumbers
bool Guard::isRevealed() const{
    return revealed;
}

//CALLED FROM: GuardRoom::getTouchedGuard
sf::FloatRect Guard::getTouchBox() const{
    sf::FloatRect feet = getFeetBox();
    
    
    return sf::FloatRect(feet.left - 3.0f, feet.top - 4.0f, feet.width + 6.0f, feet.height + 8.0f);
}

//CALLED FROM: Character::drawAt, Game::run, Guard::draw, GuardRoom::draw, HowToPlayScreen::draw, IntelScreen::draw ... and 11 more [same name in 13 classes: the real object decides which one runs]
void Guard::draw(sf::RenderWindow& window){ 
    if (defeated == true){
        defeatedSprite.setTexture(defeatedTexture);
        defeatedSprite.setPosition(sf::Vector2f(x - 2.0f, y + 4.0f));
        window.draw(defeatedSprite);
    }
    else{
        Character::draw(window);
    }
}
