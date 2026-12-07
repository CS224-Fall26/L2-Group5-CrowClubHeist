#include "Mission.hpp"

Mission::Mission(CrewMember* newCrew[], int newCrewCount, Artifact* newTarget, RoomInfo roomInfos[], int roomInfoCount,
                 Artifact* artifacts[], int artifactCount, int starterIndex){
    crewCount = newCrewCount;
    for (int i = 0; i < crewCount; i++){
        crew[i] = newCrew[i];
    }
    target = newTarget;
    mansion = new Mansion(roomInfos, roomInfoCount, artifacts, artifactCount);
    activeIndex = starterIndex;
    status = "In progress";
    failureReason = "";
    currentRoom = mansion->getFloor(target->getFloorNumber())->getFirstRoom();
}

Mission::~Mission(){
    delete mansion;
}

Artifact* Mission::getTarget(){
    return target;
}

int Mission::getFloorNumber() const{
    return target->getFloorNumber();
}

Mansion* Mission::getMansion(){
    return mansion;
}

Room* Mission::getCurrentRoom(){
    return currentRoom;
}

bool Mission::goToNextRoom(){
    Room* next = currentRoom->getNextRoom();
    if (next == nullptr){
        return false;   
    }
    currentRoom = next;
    return true;
}

//CALLED FROM: ResultScreen::draw
int Mission::getRoomsCleared(){
    return mansion->getFloor(getFloorNumber())->countClearedRooms();
}

//CALLED FROM: PuzzleScreen::submitAnswer
void Mission::setWon(){
    status = "Won";
}

//CALLED FROM: PlayScreen::closeFight, PuzzleScreen::giveUp
void Mission::setLost(string reason){
    status = "Lost";
    failureReason = reason;
}

//CALLED FROM: ResultScreen::ResultScreen
bool Mission::isWon() const{
    return status == "Won";
}

bool Mission::isLost() const{
    return status == "Lost";
}

string Mission::getFailureReason() const{
    return failureReason;
}

int Mission::getCrewCount() const{
    return crewCount;
}

CrewMember* Mission::getCrewMember(int index){
    return crew[index];
}

CrewMember* Mission::getActive(){
    return crew[activeIndex];
}

//CALLED FROM: PlayScreen::drawHud
int Mission::getActiveIndex() const{
    return activeIndex;
}

bool Mission::selectCrew(int index){ 
    if (index < 0 || index >= crewCount){ /
        return false;
    }
    if (crew[index]->canAct() == false){ 
        return false;
    }
    activeIndex = index;
    return true;
}

bool Mission::switchToNextCrew(){ 
    int count = crewCount; 
    for (int step = 1; step < count; step++){ 
        int index = (activeIndex + step) % count; 
        if (crew[index]->canAct() == true){   
            activeIndex = index;
            return true;
        }
    }
    return false;
}

//CALLED FROM: PlayScreen::closeFight, PuzzleScreen::giveUp
bool Mission::makeSureActiveCanAct(){
    if (crew[activeIndex]->canAct() == true){
        return true;
    }
    return switchToNextCrew();
}
