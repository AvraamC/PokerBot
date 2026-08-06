//
//  LiveTrainer.hpp
//  PokerBot live
//
//  Created by Avraam Chatzimichailidis on 12.12.20.
//

#ifndef LiveTrainer_hpp
#define LiveTrainer_hpp

#include <stdio.h>
//#include <vector>
#include "LiveState.hpp"
#include "Bayesian.hpp"

class Trainer{
    
private:
    int threadIndex = 0;
    bool realRound = false;
public:
    std::vector<std::tuple<int,int, std::string,int>> history_array;
    BayesDistr bayes;

public:
    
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
    float TraverseMCCFRReal(State& gs, int traverser, int iteration);
    void UpdateStrategyReal(State& gs, int traverser);
    void RealTimeSolving(State& gs);
    float UnrollLeaf(State* gs, int traverser, std::vector<int> strategies, int iteration);
};
#endif /* LiveTrainer_hpp */
