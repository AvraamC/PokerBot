//
//  Agent.hpp
//  PokerBot
//
//  One seat's decision policy. The match harness and the interactive advisor can
//  both drive a hand through this, so LBR and a human sit behind the same interface.
//

#ifndef Agent_hpp
#define Agent_hpp

#include <string>
#include <vector>
#include "../Abstractions/State.hpp"

class Agent {
public:
    virtual ~Agent() = default;

    // Called once at the start of each hand. seat is 0 or 1.
    virtual void NewHand(int seat){ (void)seat; }

    // Called on a PlayState whose children have already been created. Must return an
    // index into gs.children, which runs parallel to gs.GetValidActions().
    virtual int ChooseAction(State& gs, int seat) = 0;

    // Called after any seat acts, including this one, so belief-tracking agents can
    // update. actionIndex indexes the same list as ChooseAction returned.
    virtual void ObserveAction(State& gs, int actor, int actionIndex){
        (void)gs; (void)actor; (void)actionIndex;
    }

    virtual std::string Name() const = 0;
};

// ---------------------------------------------------------------------------
// Baselines. Deliberately dumb - they exist to sanity check the harness and to
// give LBR something with a known answer to exploit.
// ---------------------------------------------------------------------------

// Folds whenever folding is legal, otherwise checks.
class FoldAgent : public Agent {
public:
    int ChooseAction(State& gs, int seat) override;
    std::string Name() const override { return "always-fold"; }
};

// Never folds, never raises. A calling station.
class CallAgent : public Agent {
public:
    int ChooseAction(State& gs, int seat) override;
    std::string Name() const override { return "always-call"; }
};

// Takes the largest non-all-in raise available, otherwise calls.
class RaiseAgent : public Agent {
public:
    int ChooseAction(State& gs, int seat) override;
    std::string Name() const override { return "always-raise"; }
};

class RandomAgent : public Agent {
public:
    explicit RandomAgent(unsigned seed) : rng(seed) {}
    int ChooseAction(State& gs, int seat) override;
    std::string Name() const override { return "random"; }
private:
    unsigned rng;
    unsigned Next();
};

// Samples from the trained blueprint's average strategy. Falls back to uniform for
// infosets the blueprint has never visited (which is everything if myfile.binary was
// never loaded).
class BlueprintAgent : public Agent {
public:
    // regretFallback is a DIAGNOSTIC only. The average strategy is what CFR says to
    // play; regret matching on the current regrets is not. But the average strategy
    // is only accumulated preflop, so postflop this agent otherwise plays uniformly
    // at random. Turning the fallback on tells us how much of the measured
    // exploitability is that random tail rather than the strategy itself.
    explicit BlueprintAgent(unsigned seed, bool regretFallback = false)
        : rng(seed), useRegretFallback(regretFallback) {}

    int ChooseAction(State& gs, int seat) override;
    std::string Name() const override {
        return useRegretFallback ? "blueprint+rm" : "blueprint";
    }

    long Decisions() const { return decisions; }
    // Decisions where the average strategy was something other than uniform. If this
    // is 0 the agent played uniformly at random the whole match and any win rate
    // measured against it says nothing about the blueprint.
    long InformedDecisions() const { return informed; }
    // Decisions the fallback rescued: no average strategy, but regret matching gave
    // something non-uniform.
    long FallbackDecisions() const { return fallback; }
private:
    unsigned rng;
    bool useRegretFallback;
    long decisions = 0;
    long informed = 0;
    long fallback = 0;
    unsigned Next();
};

// GetValidActions only exists on PlayState in Abstractions/, and agents are only ever
// asked to act on a play node, so downcast here rather than widen the shared State.
std::vector<ACTION> ValidActionsOf(State& gs);

// Helper shared by the agents: index of the first action of this type in the state's
// valid-action list, or -1.
int IndexOfAction(State& gs, ACTION want);

#endif /* Agent_hpp */
