//
//  LBR.cpp
//  PokerBot
//

#include "LBR.hpp"
#include "../Abstractions/GlobalsAbs.hpp"
#include "../Evaluator/PokerEvaluator.hpp"
#include <algorithm>
#include <cmath>

unsigned LBRAgent::Next(){
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return rng;
}

void LBRAgent::Equity(const std::vector<int>& myCards,
                      const std::vector<int>& board,
                      float& winP, float& tieP){

    bool dead[52] = {false};
    for(int c : myCards) if(c >= 0 && c < 52) dead[c] = true;
    for(int c : board)   if(c >= 0 && c < 52) dead[c] = true;

    int wins = 0, ties = 0, total = 0;

    for(int s = 0; s < samples; ++s){

        bool used[52];
        std::copy(std::begin(dead), std::end(dead), std::begin(used));

        // opponent's two cards, drawn uniformly from what is left
        int opp[2];
        for(int i=0;i<2;++i){
            int c;
            do { c = int(Next() % 52u); } while(used[c]);
            used[c] = true;
            opp[i] = c;
        }

        // finish the board out to five
        int full[5];
        int nb = 0;
        for(int c : board) if(nb < 5) full[nb++] = c;
        while(nb < 5){
            int c;
            do { c = int(Next() % 52u); } while(used[c]);
            used[c] = true;
            full[nb++] = c;
        }

        int mine[7]  = {myCards[0], myCards[1], full[0], full[1], full[2], full[3], full[4]};
        int theirs[7]= {opp[0],     opp[1],     full[0], full[1], full[2], full[3], full[4]};

        const int vm = Evaluator::shared_instance().Lookuphand(mine);
        const int vt = Evaluator::shared_instance().Lookuphand(theirs);

        if(vm > vt) ++wins;
        else if(vm == vt) ++ties;
        ++total;
    }

    winP = total ? float(wins)/float(total) : 0.f;
    tieP = total ? float(ties)/float(total) : 0.f;
}

int LBRAgent::ChooseAction(State& gs, int seat){

    const int n = int(gs.children.size());
    if(n == 0) return 0;

    // Only our own cards and the public board. Never gs.playerCards[1-seat].
    if(seat >= int(gs.playerCards.size()) || gs.playerCards[seat].size() < 2)
        return 0;
    const std::vector<int> myCards = gs.playerCards[seat];

    float wp = 0.f, tp = 0.f;
    Equity(myCards, gs.tableCards, wp, tp);
    const float lp = 1.f - wp - tp;

    const std::vector<ACTION> valid = ValidActionsOf(gs);
    const int opp = 1 - seat;
    const int myBet  = gs.bets[seat];
    const int oppBet = gs.bets[opp];

    int best = 0;
    double bestEV = -1e18;

    for(int i = 0; i < n && i < int(valid.size()); ++i){

        double ev;

        if(valid[i] == ACTION::FOLD){
            // we forfeit whatever we already put in
            ev = -double(myBet);
        }
        else {
            // What this action commits us to, read off the resulting state rather
            // than recomputed from the raise ladder.
            const int myNew = gs.children.at(i)->bets[seat];

            // Neither side can win more than the shorter stack can cover.
            const int cap = oppBet + gs.stacks[opp];
            const int committed = std::min(myNew, cap);

            // Simplification (this is what makes it LBR and not a full best response):
            // assume the hand is checked down from here, so the showdown equity we
            // just computed is the equity of the whole rest of the hand.
            const double showdown = double(wp) * committed - double(lp) * committed;

            if(myNew > myBet && valid[i] != ACTION::CALL){
                // a raise: opponent may fold outright
                ev = double(assumedFoldEquity) * double(oppBet)
                   + (1.0 - double(assumedFoldEquity)) * showdown;
            } else {
                ev = showdown;
            }
        }

        if(ev > bestEV){ bestEV = ev; best = i; }
    }

    return best;
}

// ---------------------------------------------------------------------------
// What is missing versus textbook LBR
//
// Real LBR keeps a belief distribution over the opponent's hole cards and updates it
// by Bayes' rule from the opponent's own action probabilities, which also gives it the
// fold probability for a raise. Doing that here needs a way to ask "what would the
// blueprint do at this node holding hand h", i.e. building the infoset key
// (history + F/T/R + clusterID) for a hypothetical hand rather than the one in the
// State. That is a contained piece of work but it cannot be tested until a blueprint
// exists, so it is deliberately left out. Until then LBR runs with a uniform
// card-removal range and assumedFoldEquity, which still yields a valid lower bound -
// just a looser one.
// ---------------------------------------------------------------------------
