//
//  LBR.hpp
//  PokerBot
//
//  Local Best Response (Lisy & Bowling 2016), the technique Modicum and ReBeL use to
//  put a *lower bound* on an agent's exploitability. LBR plays a simple greedy
//  best-response-ish strategy against the agent under test; whatever it wins is a
//  lower bound on how much a real best response could win.
//
//  It only ever looks at its own hole cards and the public board. It must never read
//  the opponent's cards out of the State, even though the State has them.
//

#ifndef LBR_hpp
#define LBR_hpp

#include "Agent.hpp"

class LBRAgent : public Agent {
public:
    // foldEquity: probability we assume the opponent folds to a raise. LBR proper
    // derives this from the opponent's strategy; with no blueprint loaded the honest
    // assumption is 0, which turns LBR into a pure value-better. See the note in
    // LBR.cpp about what it takes to do the real thing.
    LBRAgent(unsigned seed, int rolloutSamples = 200, float foldEquity = 0.f)
        : rng(seed), samples(rolloutSamples), assumedFoldEquity(foldEquity) {}

    int ChooseAction(State& gs, int seat) override;
    std::string Name() const override { return "LBR"; }

    void SetFoldEquity(float f){ assumedFoldEquity = f; }

private:
    unsigned rng;
    int samples;
    float assumedFoldEquity;

    unsigned Next();
    // Win / tie probability of our hand against a uniform random opponent hand,
    // with the remaining board rolled out. Card removal for our cards and the board
    // is applied; the opponent's real cards are not used.
    void Equity(const std::vector<int>& myCards,
                const std::vector<int>& board,
                float& winP, float& tieP);
};

#endif /* LBR_hpp */
