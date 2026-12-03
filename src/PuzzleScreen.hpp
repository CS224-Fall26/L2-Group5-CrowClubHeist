//The timed puzzle of the vault. It opens when the crew presses E next to the artifact (after the guards are defeated).
//The active crew member has 'puzzleTime' seconds. The player types the answer and presses Enter.
//   - correct answer              -> the artifact is stolen: the mission is WON
//   - wrong answer                -> the member loses 1 usage and may try again (if usage is left and time is left)
//   - no usage left (exhausted)   -> the next crew member takes over (with a NEW puzzle)
//   - the time runs out           -> the member is LOST and the next crew member takes over (with a NEW puzzle)
//   - nobody is left to try       -> the mission is LOST
// Every attempt (every Enter) costs 1 usage.

#ifndef PUZZLESCREEN_HPP
#define PUZZLESCREEN_HPP
#include "Screen.hpp"
#include "Mission.hpp"
#include <string>

class PuzzleScreen : public Screen{
    private:
        Mission* mission;          //the mission is owned by Game, we only use it here
        std::string typed;         //what the player has typed so far
        float timeLeft;            //seconds left for this try
        float totalTime;           //the time the member started with (used for the bar)
        std::string message;       //the line shown under the answer box (a wrong answer, "hurry!"...)
        bool saidHurry;            //so the "last seconds" line is only said once
        sf::Texture background;

        void submitAnswer();                       //Enter was pressed
        void giveUp(std::string reasonIfNobody);   //leave the puzzle after a failure
        void drawLetterBoxes(sf::RenderWindow& window, std::string question);   //the boxes of a missing letter puzzle
        void drawWrapped(sf::RenderWindow& window, std::string text, float x, float y);   //a long riddle on two lines

    public:
        PuzzleScreen(Game* newGame);
        virtual void handleEvent(const sf::Event& event);
        virtual void update(float dt);
        virtual void draw(sf::RenderWindow& window);
};

#endif
