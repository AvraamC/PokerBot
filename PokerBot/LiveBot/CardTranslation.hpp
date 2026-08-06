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

// Prompts on stdout and reads one card (e.g. "Ah", "Ts", "7c") from stdin.
// Reading straight into a char[2] with std::cin >> overflows it, because the
// stream also writes a terminating NUL. Re-prompts until the input parses.
Card ReadCard(const char* prompt);

#endif /* CardTranslation_hpp */
