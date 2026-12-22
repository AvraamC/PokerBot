//
//  PokerEvaluator.hpp
//  PokerBot
//
//  Created by Avraam Chatzimichailidis on 04.11.20.
//

#ifndef PokerEvaluator_hpp
#define PokerEvaluator_hpp


#include <stdio.h>

class Evaluator{

public:
    static Evaluator &shared_instance() {static Evaluator eval; return eval;}
    int Lookuphand(int* pCards);
    int Lookuphand6(int* pCards);
    int Lookuphand5(int* pCards);
    void EnumerateAll7CardHands();
private:
    Evaluator();
};

#endif /* PokerEvaluator_hpp */
