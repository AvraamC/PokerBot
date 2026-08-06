//
//  Deck.hpp
//  PokerBot Single
//
//  Created by Avraam Chatzimichailidis on 25.11.20.
//

#ifndef Deck_hpp
#define Deck_hpp

#include <stdio.h>
#include <vector>

class Deck{
private:
    int* cards;
    int removedCards;
    int position;
    std::vector<int> removeDeck;
public:
    static Deck &shared_instance() {static Deck deck; return deck;}
    Deck(std::vector<int> removeCards);
    void Shuffle(int from=0);
    int* Draw_(int count);
    int Draw(int pos);
    void ShuffleVec();
    int DrawVec();
private:
    Deck(int removedCards=0);
};
#endif /* Deck_hpp */
