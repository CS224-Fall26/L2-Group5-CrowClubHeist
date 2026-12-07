#ifndef GUARD_HPP
#define GUARD_HPP
#include "Character.hpp"
using namespace std;  

class Guard : public Character{
    private:
        bool defeated;
        bool revealed;
        sf::Texture defeatedTexture;//picture of the guard lying down
        sf::Sprite defeatedSprite;

    public:
        Guard(int newStrength);

        void weaken();
        void defeat();
        bool isDefeated() const;
        void reveal();
        bool isRevealed() const;

        sf::FloatRect getTouchBox() const;
        virtual void draw(sf::RenderWindow& window);
};

#endif
