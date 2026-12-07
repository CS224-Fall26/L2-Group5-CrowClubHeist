//The sprite sheet is one picture with 3 columns x 4 rows of small frames (12 x 16 pixels):
//columns: standing, step 1, step 2        rows: down, left, right, up

//REFERENCE (the sprite and texture lines are copied from here, same order, same names):
//1) SFML official tutorial 2.6, "Sprites and textures": https://www.sfml-dev.org/tutorials/2.6/graphics/sprite/
//section "Loading a texture" and section "Ok, can I have my sprite now?"
//2) GameFromScratch, "SFML C++ Tutorial - Spritesheets and Animation": https://gamefromscratch.com/sfml-c-tutorial-spritesheets-and-animation/
//(cutting one frame out of a sprite sheet with sf::IntRect rectSourceSprite and setTextureRect)
#ifndef CHARACTER_HPP
#define CHARACTER_HPP
#include <SFML/Graphics.hpp>
#include <string>
using namespace std;  

const int DIR_DOWN = 0;  //the first row of the sprite sheet is facing down
const int DIR_LEFT = 1;  //the second row is facing left
const int DIR_RIGHT = 2;
const int DIR_UP = 3;

const float FEET_LEFT = 2.0f;
const float FEET_TOP = 10.0f;
const float FEET_WIDTH = 8.0f;
const float FEET_HEIGHT = 6.0f;

class Character{
    protected:
        string name;
        int strength;
        float x;   
        float y;

        sf::Texture texture;
        sf::Sprite sprite;   

    public:
        static const int FRAME_WIDTH = 12;
        static const int FRAME_HEIGHT = 16;

        Character(string newName, int newStrength, string sheetName);

        virtual ~Character();

        string getName() const;
        int getStrength() const;
        float getX() const;
        float getY() const;
        void setPosition(float newX, float newY);

        sf::FloatRect getFeetBox() const;

        virtual void draw(sf::RenderWindow& window);

        void drawAt(sf::RenderWindow& window, float screenX, float screenY, float scale, int row, int column);
};

#endif
