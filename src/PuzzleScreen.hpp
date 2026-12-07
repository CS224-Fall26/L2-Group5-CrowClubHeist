//The timed puzzle of the vault. It opens when the crew presses E next to the artifact (after the guards are defeated).
//The active crew member has 'puzzleTime' seconds. The player types the answer and presses Enter.
//- correct answer              -> the artifact is stolen: the mission is WON
//- wrong answer                -> the member loses 1 usage and may try again (if usage is left and time is left)
//- no usage left (exhausted)   -> the next crew member takes over (with a NEW puzzle)
//- the time runs out           -> the member is LOST and the next crew member takes over (with a NEW puzzle)
//- nobody is left to try       -> the mission is LOST
// Every attempt (every Enter) costs 1 usage.

#ifndef PUZZLESCREEN_HPP
#define PUZZLESCREEN_HPP
#include "Screen.hpp"
#include "Mission.hpp"
#include <string>
using namespace std; 

class PuzzleScreen : public Screen{
    private:
        Mission* mission;        
        string typed;        
        float timeLeft;            
        float totalTime;           
        string message;       
        bool saidHurry;            
        sf::Texture background;

        void submitAnswer();                       
        void giveUp(string reasonIfNobody);   
        void drawLetterBoxes(sf::RenderWindow& window, string question);  
        void drawWrapped(sf::RenderWindow& window, string text, float x, float y);   

    public:
        PuzzleScreen(Game* newGame);
        virtual void handleEvent(const sf::Event& event);
        virtual void update(float dt);
        virtual void draw(sf::RenderWindow& window);
};

#endif
