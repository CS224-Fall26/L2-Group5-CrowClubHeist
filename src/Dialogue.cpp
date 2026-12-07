#include "Dialogue.hpp"

//the names of the speakers. The row of LINES below has the same position as the name here.
const string SPEAKERS[SPEAKER_COUNT] = {"Kaz", "Inej", "Jesper", "Nina", "Matthias", "Wylan", "Guard"};

//LINES[speaker][event]. The events are in this order:
//  fight won | fight tie | fight lost | puzzle wrong | puzzle last seconds | mission won | mission lost
const string LINES[SPEAKER_COUNT][EVENT_COUNT] = {
    //Kaz
    {"Too easy. Next.", "A tie? Somebody finish him.", "Never fight a man you cannot beat.",
     "Wrong. Think, Kaz, think.", "Ten seconds is a lifetime. This is five.",
     "Nice work. The crow club wins tonight.", "That is the end of the line. We try again with a new mansion."},
    //Inej
    {"He never heard me coming.", "I'm almost done for... Somebody finish him.", "I should have gone around him.",
     "That was not the answer.", "Please... a little more time.",
     "Quiet as a shadow. Got it.", "We were not quiet enough tonight."},
    //Jesper
    {"Lucky shot? No. Pure skill.", "A draw. Even I did not bet on that.", "Bad bet. Very bad bet.",
     "I was sure that was right!", "Come on, come on, come on...",
     "Pay up, everybody. I won this one.", "Never bet against the house. Lesson learned."},
    //Nina
    {"Did you feel your heart stop?", "He is stronger than he looks...", "I could not stop his heart in time.",
     "That is not it. Slow down, Nina.", "I need more time, please.",
     "That was a good night's work.", "We lost too many friends tonight."},
    //Matthias
    {"I fight with honour.", "An honest tie. Somebody else must finish him.", "He was the better soldier today.",
     "No. That is wrong.", "Honour does not stop the clock...",
     "Justice is done. We leave.", "We fought well. It was not enough."},
    //Wylan
    {"It worked! I did not think it would work!", "Oh no. We are even... please help.", "I am not made for this, I am so sorry.",
     "Wait, that is not right, let me think.", "Almost there... almost...",
     "I solved it! Did you see that?", "I am sorry. I am so sorry."},
    //Guard
    {"Argh... I will remember this...", "Stop! You cannot be that strong...", "Nobody gets past me.",
     "Beep. Wrong code.", "Time is running out, thief.",
     "Who left the vault open?", "Another thief is gone."}
};

//CALLED FROM: PlayScreen::startFight, PuzzleScreen::submitAnswer, PuzzleScreen::update, ResultScreen::draw
string Dialogue::getLine(string speaker, int event) const{
    //look for the speaker in the list. When found, give back the line of that row.
    for (int i = 0; i < SPEAKER_COUNT; i++){
        if (SPEAKERS[i] == speaker){
            return LINES[i][event];
        }
    }
    return "";
}
