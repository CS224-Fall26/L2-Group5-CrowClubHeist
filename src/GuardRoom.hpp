#ifndef GUARDROOM_HPP
#define GUARDROOM_HPP
#include "Room.hpp"
using namespace std;  

const int MAX_GUARDS = 2;

class GuardRoom : public Room{ 
    protected:
        Guard* guards[MAX_GUARDS];
        int guardCount;

    public:
        GuardRoom(RoomInfo newInfo, int newRoomNumber, int floorNumber);
        virtual ~GuardRoom();

        virtual void onEnter();   //shows the strength of every guard
        virtual void draw(sf::RenderWindow& window);
        virtual int getGuardCount() const;
        virtual Guard* getGuard(int index);
        virtual Guard* getTouchedGuard(const sf::FloatRect& feetBox);

        
        virtual int fight(CrewMember* crew, Guard* guard);

        bool allGuardsDefeated() const; 
    };

#endif
