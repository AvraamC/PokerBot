//
//  Deck.cpp
//  PokerBot Single
//
//  Created by Avraam Chatzimichailidis on 25.11.20.
//

#include "Deck.hpp"
#include "Random.hpp"

Deck::Deck(int removedCards ){
    
    this->removedCards = removedCards;
    cards = new int[52];
    for(int i = 0;i<52;++i){
        cards[i] = i;
    }
    position = 0;
    
}

void Deck::Shuffle(int from){
    
    for(int i = from;i<52;++i){
        int n = RandomGen::shared_instance().Next(from,52);
        int temp = cards[i];
        cards[i] = cards[n];
        cards[n] = temp;
    }
}

int* Deck::Draw_(int count){
    
    int* hand = new int[count];
    for(int i = 0;i<count;i++){
        
        //implement this
        //if(removedCards[i]==1)
        //    continue;
        
        hand[i] = i;
                
    }
    return hand;//change
}

int Deck::Draw(int pos){
    
    return cards[pos];
    
}
