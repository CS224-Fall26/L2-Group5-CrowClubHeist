#include "GuardRoom.hpp"
#include <cstdlib>
const int MIN_STRENGTH[3] = {2, 4, 7};
const int MAX_STRENGTH[3] = {5, 8, 10};


//CALLED FROM: runs by itself when the object is created: Mansion::Mansion, PuzzleRoom::PuzzleRoom (base-class part)
GuardRoom::GuardRoom(RoomInfo newInfo, int newRoomNumber, int floorNumber) : Room(newInfo, newRoomNumber){
    cleared = false;
    guardCount = 0;

    int count = 1 + rand() % 2;
    int spotCount = info.guardSpotCount;
    int firstSpot = rand() % spotCount;

    int minStrength = MIN_STRENGTH[floorNumber - 1];
    int maxStrength = MAX_STRENGTH[floorNumber - 1];

    for (int i = 0; i < count; i++){
        int strength = minStrength + rand() % (maxStrength - minStrength + 1);

        Guard* guard = new Guard(strength);  
        int spot = (firstSpot + i) % spotCount;  
        
        guard->setPosition(info.guardSpots[spot].x, info.guardSpots[spot].y);
        guards[guardCount] = guard;
        guardCount++;
    }
}

GuardRoom::~GuardRoom(){
    for (int i = 0; i < guardCount; i++){
        delete guards[i];
    }
}

//CALLED FROM: PlayScreen::enterRoom [same name in 2 classes: the real object decides which one runs]
void GuardRoom::onEnter(){
    for (int i = 0; i < guardCount; i++){
        guards[i]->reveal();
    }
}

void GuardRoom::draw(sf::RenderWindow& window){
    Room::draw(window);     
    for (int i = 0; i < guardCount; i++){
        if (guards[i]->isDefeated() == true){
            guards[i]->draw(window);
        }
    }
    for (int i = 0; i < guardCount; i++){
        if (guards[i]->isDefeated() == false){
            guards[i]->draw(window);
        }
    }
}

//CALLED FROM: GuardRoom::fight
bool GuardRoom::allGuardsDefeated() const{
    for (int i = 0; i < guardCount; i++){
        if (guards[i]->isDefeated() == false){
            return false;
        }
    }
    return true;
}

int GuardRoom::getGuardCount() const{
    return guardCount;
}

Guard* GuardRoom::getGuard(int index){
    return guards[index];
}

Guard* GuardRoom::getTouchedGuard(const sf::FloatRect& feetBox){
    for (int i = 0; i < guardCount; i++){
        if (guards[i]->isDefeated() == false && guards[i]->getTouchBox().intersects(feetBox) == true){
            return guards[i];
        }
    }
    return nullptr;
}

int GuardRoom::fight(CrewMember* crew, Guard* guard){
    if (*crew > *guard){
        guard->defeat();
        crew->loseUsage();
        cleared = allGuardsDefeated();
        return FIGHT_WIN;
    }
    if (*crew == *guard){
        crew->markLost();
        guard->weaken();
        return FIGHT_TIE;
    }
    crew->markLost();
    return FIGHT_LOSS;
}
