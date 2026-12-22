//
//  GlobalsAbs.cpp
//  PokerBot copy
//
//  Created by Avraam Chatzimichailidis on 26.10.20.
//

#include "GlobalsAbs.hpp"

const int NOF_THREADS = 12; //für OpenMP

//public static List<float> raises = new List<float>() { 1f, 1.5f, 2.0f}; // fraction of current pot

const float raises[3] = {1.f,1.5f,2.f};

const int buyIn = 200;
const int nofPlayers = 2; // !=2 not tested yet TODO
const float C = -100000.f; //Pruning threshold set to -300.000.000 in paper
const float regretFloor = -110000.f; //Regret floor set to -310.000.000 in paper

const int BB = 2;
const int SB = 1;

// information abstraction parameters, currently this would be a
// 169 - 200 - 200 - 200 abstraction, where the river is bucketed using OCHS and the turn and flop using EMD
const int nofRiverBuckets = 50;//1000;
const int nofTurnBuckets = 20;//1000;
const int nofFlopBuckets = 50;//1000;
// 100k or even 1 million shouldn't take too much time compared to the rest of the information abstraction
const int nofMCSimsPerPreflopHand = 500;
// for the river, determines the river histogram size (in theory could be up to 169 but will be very slow) default 8
const int nofOpponentClusters = 8;//16;
const int flopHistogramSize = 50;
const int turnHistogramSize = 50;

// this is used to create the nofOpponentClusters, it can be increased (default 50)
// with little time penalty because the clustering for 169 hands is very fast
const int preflopHistogramSize = 100;

// dont change
hand_indexer_t indexer_2;
hand_indexer_t indexer_2_3;
hand_indexer_t indexer_2_4;
hand_indexer_t indexer_2_5;
hand_indexer_t indexer_2_3_1;
hand_indexer_t indexer_2_3_1_1;
hand_indexer_t indexer_2_5_2;

int HR[32487834];
/*int LookupHand(int* pCards){
    int p = HR[53 + *pCards++];
    p = HR[p + *pCards++];
    p = HR[p + *pCards++];
    p = HR[p + *pCards++];
    p = HR[p + *pCards++];
    p = HR[p + *pCards++];
    return HR[p + *pCards++];
}*/

std::map<std::string, Infoset*> nodeMap;
std::map<ACTION,std::string> MapAction = {{ACTION::FOLD,"FOLD"},{ACTION::NONE,"NONE"},{ACTION::CALL,"CALL"},{ACTION::RAISE1,"RAISE1"},{ACTION::RAISE2,"RAISE2"},{ACTION::RAISE3,"RAISE3"},{ACTION::ALLIN,"ALLIN"}};

//std::random_device rd;     // only used once to initialise (seed) engine
//std::mt19937 rng(rd());    // random-number engine used (Mersenne-Twister in this case)
//std::mt19937 rng;
