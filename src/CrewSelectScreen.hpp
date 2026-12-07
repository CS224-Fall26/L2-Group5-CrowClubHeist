//shows the six crew members (their real values: strength, usage, puzzle time) IN screen
//the player chooses who walks in first.
#ifndef CREWSELECTSCREEN_HPP
#define CREWSELECTSCREEN_HPP
#include "Screen.hpp"
using namespace std;   

class CrewSelectScreen:public Screen{
    private:
        int choice; 
        float timer; //counts up over time, used to animate the highlighted thief used by update() and draw()

        bool viewOnly;//true when opened from the menu ("View Crew")

    public:
        CrewSelectScreen(Game* newGame, bool newViewOnly);
        virtual void handleEvent(const sf::Event& event);
        virtual void update(float dt);
        virtual void draw(sf::RenderWindow& window);
};

#endif
