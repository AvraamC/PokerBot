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
    

    int* regret;
    int* actionCounter;
    //float* actionCounter;
    int len_regret = -1;

    
public:
    Infoset();
    Infoset(int actions);

    float* CalculateStrategy();
    float* GetFinalStrategy();
};


#endif /* Infoset_hpp */
