//
//  Deck.cpp
//  PokerBot Single
//
//  Created by Avraam Chatzimichailidis on 25.11.20.
//

#include "Deck.hpp"
#include "Random.hpp"
#include <algorithm>

Deck::Deck(int removedCards ){
    
    this->removedCards = removedCards;
    cards = new int[52];
    for(int i = 0;i<52;++i){
        cards[i] = i;
    }
    position = 0;
    
}

Deck::Deck(std::vector<int> removedCards){
    std::sort(removedCards.begin(),removedCards.end());
    //this->removedCards = removedCards;
    for(int i = 0;i<52;++i){
        removeDeck.push_back(i);
    }
    for(int k=removedCards.size()-1;k>=0;--k){
        removeDeck.erase(removeDeck.begin()+removedCards[k]);
    }
}

void Deck::Shuffle(int from){
    
    for(int i = from;i<52;++i){
        int n = RandomGen::shared_instance().Next(from,52);
        int temp = cards[i];
        cards[i] = cards[n];
        cards[n] = temp;
    }
}

void Deck::ShuffleVec(){
    
    for(int i = 0;i<removeDeck.size();++i){
        int n = RandomGen::shared_instance().Next(0,removeDeck.size());
        int temp = removeDeck[i];
        removeDeck[i] = removeDeck[n];
        removeDeck[n] = temp;
    }
}

int Deck::DrawVec(){
    int cardChosen = removeDeck[0];
    removeDeck.erase(removeDeck.begin());
    return cardChosen;
    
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
