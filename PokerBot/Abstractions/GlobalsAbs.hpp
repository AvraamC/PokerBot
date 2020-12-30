//
//  GlobalsAbs.hpp
//  PokerBot copy
//
//  Created by Maki Hatz on 26.10.20.
//

#ifndef GlobalsAbs_hpp
#define GlobalsAbs_hpp

#include <stdio.h>
#include <random>
#include <vector>
#include <map>
#include <string>
extern "C"{
#include "Isomorphisms/hand_index.h"
}
#include "Infoset.hpp"

extern const int NOF_THREADS; //für OpenMP

extern const float raises[3];

//public static List<float> raises = new List<float>() { 1f, 1.5f, 2.0f}; // fraction of current pot
extern const int buyIn;
extern const int nofPlayers; // !=2 not tested yet TODO
extern const int C;
extern const int regretFloor;

extern const int BB;
extern const int SB;

// information abstraction parameters, currently this would be a
// 169 - 200 - 200 - 200 abstraction, where the river is bucketed using OCHS and the turn and flop using EMD
extern const int nofRiverBuckets;
extern const int nofTurnBuckets;
extern const int nofFlopBuckets;
// 100k or even 1 million shouldn't take too much time compared to the rest of the information abstraction
extern const int nofMCSimsPerPreflopHand;
// for the river, determines the river histogram size (in theory could be up to 169 but will be very slow) default 8
extern const int nofOpponentClusters;
extern const int flopHistogramSize;
extern const int turnHistogramSize;

// this is used to create the nofOpponentClusters, it can be increased (default 50)
// with little time penalty because the clustering for 169 hands is very fast
extern const int preflopHistogramSize;

// dont change
extern hand_indexer_t indexer_2;
extern hand_indexer_t indexer_2_3;
extern hand_indexer_t indexer_2_4;
extern hand_indexer_t indexer_2_5;
extern hand_indexer_t indexer_2_3_1;
extern hand_indexer_t indexer_2_3_1_1;
extern hand_indexer_t indexer_2_5_2;
//extern Evaluator handEvaluator;
extern int HR[32487834];
//int LookupHand(int* pCards);


    // random-number engine used (Mersenne-Twister in this case)
//extern std::mt19937 rng;


//public static ConcurrentDictionary<string, Infoset> nodeMap = new ConcurrentDictionary<string, Infoset>(Global.NOF_THREADS, 1000000);
//public static ConcurrentDictionary<string, Infoset> nodeMapBaseline = new ConcurrentDictionary<string, Infoset>(Global.NOF_THREADS, 1000000);
extern std::map<std::string, Infoset*> nodeMap;

//public static ThreadLocal<Deck> Deck = new ThreadLocal<Deck>(() => new Deck());


enum class ACTION
{
    NONE,
    FOLD,
    //CHECK, combined with CALL, basically calling a 0 raise
    CALL,
    RAISE,
    RAISE1,
    RAISE2,
    RAISE3,
    RAISE4,
    RAISE5,
    RAISE6,
    ALLIN
};

extern std::map<ACTION,std::string> MapAction;
//
//string enum_to_string(ACTION type) {
//   switch(type) {
//      case Tiger:
//         return "Tiger";
//      case Elephant:
//         return "Elephant";
//      case Bat:
//         return "Bat";
//      case Dog:
//         return "Dog";
//      case Cat:
//         return "Cat";
//      case Mouse:
//         return "Mouse";
//      default:
//         return "Invalid animal";
//   }
//}

#endif /* GlobalsAbs_hpp */
