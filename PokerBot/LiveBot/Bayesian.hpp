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
#include "OCHS.hpp"
#include "EMDTable.hpp"

class BayesDistr{
public:
    std::vector<std::vector<float>> jointDistribution;
    std::vector<float> p0Distribution;
    std::vector<float> p1Distribution;
    std::vector<std::vector<unsigned>> holeTranslation;
public:
    void HandDistributions();
    unsigned PrivateHandIndex(int h1, int h2);
    unsigned CardIndex(std::vector<int> boardCards,std::vector<int> privateCards);
    unsigned nChoosek( unsigned n, unsigned k );
    std::vector<std::vector<unsigned>> IndexConflicts();
    std::vector<std::vector<float>> BayesHandDistributions(std::vector<int> B,std::vector<std::tuple<int,int, std::string,int>> history_array);
    void BayesHandDistributionsLocal(std::vector<int> B,std::vector<std::tuple<int,int, std::string,int>> history_array);
    void GetHoleTranslations();
    //std::vector<unsigned> CardUnindex(unsigned index, unsigned M=2);
};


#endif /* Bayesian_hpp */
