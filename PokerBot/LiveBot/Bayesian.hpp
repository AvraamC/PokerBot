//
//  Bayesian.hpp
//  PokerBot live
//
//  Created by Avraam Chatzimichailidis on 25.12.20.
//

#ifndef Bayesian_hpp
#define Bayesian_hpp

#include <stdio.h>
#include <vector>
#include <iostream>
#include "GlobalsAbs.hpp"

class BayesDistr{
public:
    void HandDistributions();
    unsigned PrivateHandIndex(int h1, int h2);
    unsigned CardIndex(std::vector<int> boardCards,std::vector<int> privateCards);
    unsigned nChoosek( unsigned n, unsigned k );
    void IndexConflicts();
    std::vector<std::vector<unsigned>> IndexConflictsTest();
    std::vector<std::vector<float>> BayesHandDistributions(std::vector<int> B,std::vector<int> Private,std::vector<ACTION> history);
    
};


#endif /* Bayesian_hpp */
