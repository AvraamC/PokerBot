//
//  Match.cpp
//  PokerBot
//

#include "Match.hpp"
#include "../Abstractions/GlobalsAbs.hpp"
#include "../Abstractions/Random.hpp"
#include <cmath>
#include <cstdio>
#include <iostream>

MatchResult PlayMatch(Agent& a, Agent& b, long hands, unsigned seed, bool verbose){

    MatchResult r;
    r.hands = hands;

    // Every hand's result for agent A, so the interval comes from the observed
    // spread rather than an assumed one.
    double sum = 0.0, sumSq = 0.0;

    for(long h = 0; h < hands; ++h){

        const int seatOfA = int(h % 2);   // alternate position
        const int seatOfB = 1 - seatOfA;
        r.seatCount[seatOfA]++;

        a.NewHand(seatOfA);
        b.NewHand(seatOfB);

        State* root = new ChanceState();
        State* gs = root;

        int guard = 0;
        while(gs->whichState() != 2){
            if(++guard > 4000){
                std::cout << "Match: hand did not terminate, aborting it" << std::endl;
                break;
            }
            if(gs->whichState() == 1){
                gs = gs->DoRandomAction();      // deals, no input needed
            }
            else {
                gs->CreateChildren();
                if(gs->children.empty()) break;

                const int seat = gs->playerToMove;
                Agent& actor = (seat == seatOfA) ? a : b;

                int idx = actor.ChooseAction(*gs, seat);
                if(idx < 0 || idx >= int(gs->children.size())) idx = 0;

                a.ObserveAction(*gs, seat, idx);
                b.ObserveAction(*gs, seat, idx);

                gs = gs->children.at(idx);
            }
        }

        double rewardA = 0.0;
        if(gs->whichState() == 2){
            rewardA = gs->GetReward(seatOfA);
            const double rewardB = gs->GetReward(seatOfB);
            if(std::fabs(rewardA + rewardB) > 1e-6) r.zeroSumViolations++;
        }

        sum   += rewardA;
        sumSq += rewardA * rewardA;

        if(verbose && h < 10)
            std::cout << "  hand " << h << ": A in seat " << seatOfA
                      << " -> " << rewardA << " chips" << std::endl;

        delete root;   // State::~State recurses into children
    }

    r.totalChips = sum;

    if(hands > 0){
        const double meanChips = sum / double(hands);
        r.mbbPerGame = meanChips / double(BB) * 1000.0;

        if(hands > 1){
            const double var = (sumSq - sum*sum/double(hands)) / double(hands - 1);
            const double sePerHandChips = std::sqrt(var > 0 ? var : 0.0) / std::sqrt(double(hands));
            r.ci95 = 1.96 * sePerHandChips / double(BB) * 1000.0;
        }
    }
    return r;
}

void PrintResult(const MatchResult& r, const std::string& aName, const std::string& bName){
    std::printf("  %-14s vs %-14s  %9.1f +/- %7.1f mbb/g   (%ld hands, seats %ld/%ld)",
                aName.c_str(), bName.c_str(), r.mbbPerGame, r.ci95,
                r.hands, r.seatCount[0], r.seatCount[1]);
    if(r.zeroSumViolations) std::printf("  !! %ld zero-sum violations", r.zeroSumViolations);
    std::printf("\n");
}
