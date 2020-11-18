//
//  Infoset.hpp
//  PokerBot copy
//
//  Created by Maki Hatz on 15.11.20.
//

#ifndef Infoset_hpp
#define Infoset_hpp

#include <stdio.h>


class Infoset{

public:
    
    float* regret;
    float* actionCounter;
    
public:
    Infoset();
    Infoset(int actions);
    float* CalculateStrategy(int len_regret);
    float* GetFinalStrategy(int len_regret);
};


#endif /* Infoset_hpp */
