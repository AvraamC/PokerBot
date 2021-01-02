//
//  Trainer.hpp
//  PokerBot copy
//
//  Created by Maki Hatz on 15.11.20.
//

#ifndef Trainer_hpp
#define Trainer_hpp

#include <stdio.h>
#include "State.hpp"
#include "Deck.hpp"

class Trainer{
    
private:
    int threadIndex = 0;
    
public:
    Deck deckk;
    State* rootState;
    Trainer(int threadIndex);
    void ResetGame();
    void UpdateStrategy(State& gs, int traverser);
    void UpdateStrategy(int traverser);
    float TraverseMCCFRPruned(int traverser);
    float TraverseMCCFR(int traverser, int iteration);
    float TraverseMCCFRPruned(State& gs, int traverser);
    void PlayOneGame();
    float PlayOneGame_d(int mainPlayer, bool display);
    float TraverseMCCFR(State& gs, int traverser, int iteration);
    void TraverseMCCFRPruned();
    void DiscountInfosets(float d);
    void PrintStartingHandsChart();
    void PrintStatistics(long iterations);
    void EnumerateActionSpace(State& gs);
    void EnumerateActionSpace();
    
};

#endif /* Trainer_hpp */
