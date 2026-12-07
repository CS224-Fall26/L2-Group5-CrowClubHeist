
#ifndef CREWMEMBER_HPP
#define CREWMEMBER_HPP
#include "Character.hpp"
using namespace std;   
const int MAX_CREW_MEMBERS = 6;

class Guard;  
class CrewMember : public Character{
    private:
        int puzzleTime;

        int usage;

        bool lost;

        string description;  
        string quote;         

        float speed;             //pixels per second
        int direction;           //one of DIR_DOWN, DIR_LEFT, DIR_RIGHT, DIR_UP
        sf::Clock animationClock; //a stopwatch: every 0.12 seconds the walking frame changes
        int walkFrame;            //0 = standing, 1 and 2 = the two walking frames
        bool isMoving;           //true while a walking key is held

    public:
        CrewMember(string newName, int newStrength, int newPuzzleTime, string newDescription,
                   string newQuote);

        
        int getUsage() const;
        int getPuzzleTime() const;
        string getDescription() const;
        string getQuote() const;

        void rollUsage();           
        void loseUsage();           
        bool isExhausted() const;   
        bool isLost() const;
        void markLost();
        bool canAct() const;        

        bool operator>(const Guard& guard) const;    
        bool operator==(const Guard& guard) const;   

        void move(float dx, float dy);
        float getSpeed() const;
        void setDirection(int newDirection);
        void faceTowards(float dx, float dy);          
        void updateAnimation(bool moving);             

        sf::FloatRect getFeetBoxAt(float atX, float atY) const;

        //replaces Character::draw: uses the direction and the walking frame
        virtual void draw(sf::RenderWindow& window);
};

#endif
