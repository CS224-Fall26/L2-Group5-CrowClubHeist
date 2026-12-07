#include "Puzzle.hpp"
#include <cstdlib>
#include <cctype>


//missing letter puzzles: a word and a hint about it
const int WORD_COUNT = 8;
const string WORDS[WORD_COUNT] = {"EMERALD", "RAVEN", "OBSIDIAN", "CROW", "MANSION", "GUARD", "HEIST", "VAULT"};
const string WORD_HINTS[WORD_COUNT] = {
    "it is a green gem", "it is a black bird", "it is a black volcanic glass", "the club of the thieves",
    "a very big house", "he stands still in a room", "what the crew is doing", "where the treasure sleeps"
};

//riddles: the question, the one-word answer and a hint
const int RIDDLE_COUNT = 6;
const string RIDDLES[RIDDLE_COUNT] = {
    "What has a head and a tail but no body?",
    "What has hands but cannot clap?",
    "What gets wetter the more it dries?",
    "What can you break without ever touching it?",
    "What has teeth but cannot bite?",
    "What belongs to you, but other people use it more than you?"
};
const string RIDDLE_ANSWERS[RIDDLE_COUNT] = {"coin", "clock", "towel", "promise", "comb", "name"};
const string RIDDLE_HINTS[RIDDLE_COUNT] = {
    "you can flip it", "it tells the time", "you use it after a bath", "a thing you keep or break with words",
    "you use it on your hair", "you got it at birth"
};


string toSmall(string text){
    for (int i = 0; i < (int)text.size(); i++){
        text[i] = (char)tolower((unsigned char)text[i]);
    }
    return text;
}


string intToText(int number){
    string text = "";
    if (number == 0){
        return "0";
    }
    while (number > 0){
        text = (char)('0' + number % 10) + text; 
        number = number / 10;
    }
    return text;
}

Puzzle::Puzzle(){
    int kind = rand() % 3;
    if (kind == 0){
        int word = rand() % WORD_COUNT;
        int place = rand() % (int)WORDS[word].size();

        type = "Missing letter";
        question = WORDS[word];
        answer = toSmall(string(1, WORDS[word][place]));   
        question[place] = '_';                                 
        hint = "Hint: " + WORD_HINTS[word] + ".";
    }
    else if (kind == 1){
        int riddle = rand() % RIDDLE_COUNT;
        type = "Riddle";
        question = RIDDLES[riddle];
        answer = RIDDLE_ANSWERS[riddle];
        hint = "Hint: " + RIDDLE_HINTS[riddle] + ".";
    }
    else{
        int a = rand() % 9 + 2;     //2 to 10
        int b = rand() % 9 + 2;     //2 to 10
        type = "Math";
        if (rand() % 2 == 0){
            question = intToText(a) + " + " + intToText(b) + " = ?";
            answer = intToText(a + b);
            hint = "Hint: add the two numbers.";
        }
        else{
            question = intToText(a) + " x " + intToText(b) + " = ?";
            answer = intToText(a * b);
            hint = "Hint: multiply the two numbers.";
        }
    }
}

//CALLED FROM: PuzzleScreen::draw
string Puzzle::getType() const{
    return type;
}

//CALLED FROM: PuzzleScreen::draw
string Puzzle::getQuestion() const{
    return question;
}

//CALLED FROM: PuzzleScreen::draw
string Puzzle::getHint() const{
    return hint;
}

//CALLED FROM: PuzzleScreen::submitAnswer
bool Puzzle::isCorrect(string typed) const{
    return toSmall(typed) == answer;
}

//CALLED FROM: PuzzleScreen::handleEvent, PuzzleScreen::draw
bool Puzzle::isMissingLetter() const{
    return type == "Missing letter";
}
