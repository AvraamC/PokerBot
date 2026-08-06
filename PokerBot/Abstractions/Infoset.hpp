//
//  Infoset.hpp
//  PokerBot copy
//
//  Created by Maki Hatz on 15.11.20.
//

#ifndef Infoset_hpp
#define Infoset_hpp

#include <stdio.h>
#include <map>
//#include "GlobalsAbs.hpp"


enum class INFOACTION
{
    NONE = 0,
    FOLD = -1,
    //CHECK, combined with CALL, basically calling a 0 raise
    CALL = -2,
    RAISE,
    RAISE1 = 10,
    RAISE2 = 15,
    RAISE3 = 20,
    RAISE4,
    RAISE5,
    RAISE6,
    ALLIN = -3
};

class Infoset{

public:
    
    int* regret;
    int* actionCounter;
    //float* actionCounter;
    int len_regret = -1;
    std::map<INFOACTION, std::pair<int, int>> infoAll; //has for each possible action the regret and actioncounter
    
public:
    Infoset();
    Infoset(int actions);
    float* CalculateStrategy();
    float* GetFinalStrategy();
    float* CalculateBiasedStrategy(int strategy);
};


#endif /* Infoset_hpp */
