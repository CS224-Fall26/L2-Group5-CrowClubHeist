#ifndef DIALOGUE_HPP
#define DIALOGUE_HPP
#include <string>
using namespace std;   
const int EVENT_FIGHT_WON = 0;       
const int EVENT_FIGHT_TIE = 1;     
const int EVENT_FIGHT_LOST = 2;     
const int EVENT_PUZZLE_WRONG = 3;    
const int EVENT_PUZZLE_LAST_SECONDS = 4;   
const int EVENT_MISSION_WON = 5;     
const int EVENT_MISSION_LOST = 6;    
const int EVENT_COUNT = 7;

const int SPEAKER_COUNT = 7;

class Dialogue{
    public:
        //gives back the line that 'speaker' says when 'event' happens.
        //(if the speaker is not in the table, it gives back an empty text)
        string getLine(string speaker, int event) const;
};

#endif
