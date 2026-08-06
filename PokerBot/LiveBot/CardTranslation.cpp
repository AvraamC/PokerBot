//
//  CardTranslation.cpp
//  PokerBot live
//
//  Created by Avraam Chatzimichailidis on 19.12.20.
//

#include "CardTranslation.hpp"
#include <iostream>
#include <cstdlib>

Card::Card(char cardString[]){
    int rank;
    int suit;
    
    if(cardString[0] == RANK_TO_CHAR[12]){
        rank = 12;
    }
    else if (cardString[0] == RANK_TO_CHAR[11]){
        rank = 11;
    }
    else if (cardString[0] == RANK_TO_CHAR[10]){
        rank = 10;
    }
    else if (cardString[0] == RANK_TO_CHAR[9]){
        rank = 9;
    }
    else if (cardString[0] == RANK_TO_CHAR[8]){
        rank = 8;
    }
    else{
        //std::cout << "Stinrg 1 "<< cardString[0] <<std::endl;
        rank = cardString[0]-'2';
        //rank = cardString[0]-'0';
    }
    
    if(cardString[1] == SUIT_TO_CHAR[0]){
        suit = 0;
    }
    else if (cardString[1] == SUIT_TO_CHAR[1]){
        suit = 1;
    }
    else if (cardString[1] == SUIT_TO_CHAR[2]){
        suit = 2;
    }
    else if (cardString[1] == SUIT_TO_CHAR[3]){
        suit = 3;
    }
    else{
        //std::cout << "Hard error in suit conversion!" <<std::endl;
        suit = -1;
    }
    
    this->cardindex = rank<<2 | suit;
    
}

Card::Card(int cardIndex){
    int suit = cardIndex&3;
    int rank = cardIndex>>2;
    //this->cardname = {RANK_TO_CHAR[rank],SUIT_TO_CHAR[suit]};
    this->cardname[0] = RANK_TO_CHAR[rank];
    this->cardname[1] = SUIT_TO_CHAR[suit];
}

Card ReadCard(const char* prompt){

    const std::string ranks = "23456789TJQKA";
    const std::string suits = "cdhs";

    while(true){
        std::cout << prompt << std::endl;

        std::string token;
        if(!(std::cin >> token)){
            std::cout << "No more input, giving up." << std::endl;
            std::exit(EXIT_FAILURE);
        }

        if(token.size() == 2 &&
           ranks.find(token[0]) != std::string::npos &&
           suits.find(token[1]) != std::string::npos){
            char buffer[2] = {token[0], token[1]};
            return Card(buffer);
        }

        std::cout << "Could not read '" << token
                  << "'. Expected rank " << ranks << " then suit " << suits
                  << ", e.g. Ah or Ts." << std::endl;
    }
}
