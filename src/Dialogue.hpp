//Dialogue holds the short lines the characters say. It is only a TABLE of text:
//   who is speaking (Kaz, Inej... or the Guard)  +  what just happened (an event)  =  one line.
//The screens ask for a line with:   game->getDialogue()->getLine("Inej", EVENT_FIGHT_LOST)

#ifndef DIALOGUE_HPP
#define DIALOGUE_HPP
#include <string>

//the things that can happen. Every event has one line for every speaker.
const int EVENT_FIGHT_WON = 0;       //the crew member defeated a guard
const int EVENT_FIGHT_TIE = 1;       //same strength: the crew member is lost, the guard gets weaker
const int EVENT_FIGHT_LOST = 2;      //the guard was stronger
const int EVENT_PUZZLE_WRONG = 3;    //a wrong answer in the vault
const int EVENT_PUZZLE_LAST_SECONDS = 4;   //almost no time left in the vault
const int EVENT_MISSION_WON = 5;     //the artifact was stolen
const int EVENT_MISSION_LOST = 6;    //the whole crew is gone
const int EVENT_COUNT = 7;

//7 speakers: the 6 crew members and the guard
const int SPEAKER_COUNT = 7;

class Dialogue{
    public:
        //gives back the line that 'speaker' says when 'event' happens.
        //(if the speaker is not in the table, it gives back an empty text)
        std::string getLine(std::string speaker, int event) const;
};

#endif
