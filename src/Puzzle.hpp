//ONE class for all the puzzles of the game. A Puzzle is either
//- a MISSING LETTER puzzle:  "EMER_LD"  -> which letter is missing?  (the answer is one letter)
//  - or a RIDDLE:              "What has a head and a tail but no body?" -> coin
//- or a MATH question:       "7 + 5 = ?" -> 12
//The vault (PuzzleRoom) owns one Puzzle. A new one is made with 'new Puzzle()' and picks a random puzzle.

//LEARN (string):https://www.learncpp.com  (chapter 5: "Introduction to string")
//LEARN (rand):https://www.learncpp.com  (lesson "Generating random numbers using rand()")
#ifndef PUZZLE_HPP
#define PUZZLE_HPP
#include <string>
using namespace std;   
class Puzzle{
    private:
        string type;       
        string question;   
        string answer;     
        string hint;      

    public:
        Puzzle();

        string getType() const;
        string getQuestion() const;
        string getHint() const;

        bool isCorrect(string typed) const;
        bool isMissingLetter() const;
};

#endif
