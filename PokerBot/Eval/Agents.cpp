//
//  Agents.cpp
//  PokerBot
//

#include "Agent.hpp"
#include "../Abstractions/Infoset.hpp"
#include "../Abstractions/GlobalsAbs.hpp"
#include <algorithm>

std::vector<ACTION> ValidActionsOf(State& gs){
    PlayState* ps = dynamic_cast<PlayState*>(&gs);
    return ps ? ps->GetValidActions() : std::vector<ACTION>();
}

int IndexOfAction(State& gs, ACTION want){
    std::vector<ACTION> valid = ValidActionsOf(gs);
    for(size_t i=0;i<valid.size();++i)
        if(valid[i] == want) return int(i);
    return -1;
}

// Every agent must return something legal, so fall back to whatever exists.
static int FirstLegal(State& gs){
    return gs.children.empty() ? 0 : 0;
}

int FoldAgent::ChooseAction(State& gs, int seat){
    (void)seat;
    int i = IndexOfAction(gs, ACTION::FOLD);
    if(i >= 0) return i;
    i = IndexOfAction(gs, ACTION::CALL);
    return i >= 0 ? i : FirstLegal(gs);
}

int CallAgent::ChooseAction(State& gs, int seat){
    (void)seat;
    int i = IndexOfAction(gs, ACTION::CALL);
    if(i >= 0) return i;
    i = IndexOfAction(gs, ACTION::FOLD);
    return i >= 0 ? i : FirstLegal(gs);
}

int RaiseAgent::ChooseAction(State& gs, int seat){
    (void)seat;
    for(ACTION a : {ACTION::RAISE3, ACTION::RAISE2, ACTION::RAISE1}){
        int i = IndexOfAction(gs, a);
        if(i >= 0) return i;
    }
    int i = IndexOfAction(gs, ACTION::CALL);
    if(i >= 0) return i;
    i = IndexOfAction(gs, ACTION::FOLD);
    return i >= 0 ? i : FirstLegal(gs);
}

// xorshift, so a match is reproducible from its seed without touching the global
// RandomGen that the solver uses.
unsigned RandomAgent::Next(){
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return rng;
}

int RandomAgent::ChooseAction(State& gs, int seat){
    (void)seat;
    if(gs.children.empty()) return 0;
    return int(Next() % gs.children.size());
}

// True if the distribution says anything beyond "all actions equally likely".
static bool NonUniform(const float* sigma, int n){
    if(sigma == nullptr || n <= 1) return false;
    const float u = 1.f/float(n);
    for(int i=0;i<n;++i)
        if(sigma[i] > u + 1e-6f || sigma[i] < u - 1e-6f) return true;
    return false;
}

unsigned BlueprintAgent::Next(){
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return rng;
}

int BlueprintAgent::ChooseAction(State& gs, int seat){
    (void)seat;
    if(gs.children.empty()) return 0;
    const int n = int(gs.children.size());

    Infoset* infoset = gs.GetInfoset();
    const bool usable = (infoset != nullptr && infoset->len_regret == n);

    // GetFinalStrategy is the average strategy, which is the thing that actually
    // converges to equilibrium - the current regret-matched strategy does not.
    float* sigma = usable ? infoset->GetFinalStrategy() : nullptr;

    ++decisions;
    bool informative = NonUniform(sigma, n);
    if(informative) ++informed;

    // Diagnostic path: the average strategy only exists preflop, so postflop we would
    // otherwise play uniformly. Fall back to regret matching to see how much of the
    // exploitability comes from that random tail.
    if(!informative && useRegretFallback && usable){
        delete[] sigma;
        sigma = infoset->CalculateStrategy();
        if(NonUniform(sigma, n)) ++fallback;
    }

    int pick;
    if(sigma == nullptr){
        pick = int(Next() % n);
    } else {
        float r = float(Next() % 1000000u) / 1000000.f;
        float acc = 0.f;
        pick = n-1;
        for(int i=0;i<n;++i){
            acc += sigma[i];
            if(r <= acc){ pick = i; break; }
        }
        delete[] sigma;
    }
    if(pick < 0 || pick >= n) pick = 0;
    return pick;
}
