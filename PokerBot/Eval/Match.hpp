//
//  Match.hpp
//  PokerBot
//
//  Headless match between two agents. Reports the result in mbb/g (thousandths of a
//  big blind per hand), which is what every paper in PokerLiterature/ uses.
//

#ifndef Match_hpp
#define Match_hpp

#include "Agent.hpp"
#include <string>

struct MatchResult {
    long hands = 0;
    double totalChips = 0;      // net chips won by agent A
    double mbbPerGame = 0;      // agent A's win rate
    double ci95 = 0;            // +/- half width of the 95% interval, same units
    long seatCount[2] = {0,0};  // how often A sat in each seat
    long zeroSumViolations = 0; // must stay 0
    std::string name;
};

// Plays `hands` hands, alternating which seat agent A occupies so position is shared
// evenly. Deterministic given `seed`.
MatchResult PlayMatch(Agent& a, Agent& b, long hands, unsigned seed, bool verbose = false);

void PrintResult(const MatchResult& r, const std::string& aName, const std::string& bName);

#endif /* Match_hpp */
