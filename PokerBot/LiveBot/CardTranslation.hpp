//
//  CardTranslation.hpp
//  PokerBot live
//
//  Created by Avraam Chatzimichailidis on 19.12.20.
//

#ifndef CardTranslation_hpp
#define CardTranslation_hpp

#include <stdio.h>
#include <string>

class Card{
public:
    const char RANK_TO_CHAR[14] = "23456789TJQKA";
    const char SUIT_TO_CHAR[5] = "cdhs";//"shdc";
    
    char cardname[2];
    int cardindex;
    
    Card(char cardString[]);
    Card(int cardIndex);
    
};

#endif /* CardTranslation_hpp */
