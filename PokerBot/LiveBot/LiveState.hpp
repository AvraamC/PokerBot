//
//  LiveState.hpp
//  PokerBot live
//
//  Created by Avraam Chatzimichailidis on 12.12.20.
//

#ifndef LiveState_hpp
#define LiveState_hpp

#include <stdio.h>
#include <vector>
#include <string>
#include "../Abstractions/GlobalsAbs.hpp"
#include "../Abstractions/Infoset.hpp"
#include "../Abstractions/OCHS.hpp"
#include "../Abstractions/EMDTable.hpp"

// Maps an opponent raise (in chips) onto one of the abstraction's raise buckets
// using randomized pseudo-harmonic translation (Ganzfried & Sandholm 2013).
// A raise that is already one of the abstraction's sizes maps to itself with
// probability 1, as the paper's boundary-constraint desideratum requires.
ACTION TranslateRaise(int raise, int pot);

class State{
public:
    
    int mainPlayer;
    
    std::vector<std::vector<int>> playerCards;// = new std::vector<std::vector<int>>;
    std::vector<int> tableCards;// = new std::vector<int>;
    int* stacks = new int[nofPlayers];
    int* bets = new int[nofPlayers];
    int* rewards = new int[nofPlayers];
    bool* isPlayerIn = new bool[nofPlayers];
    

    std::vector<State*> children;// = new std::vector<State*>;
    int playerToMove = 2 % nofPlayers;
    int bettingRound = 0; // 0, 1, 2, 3 (0 deal player cards, 1 first betting round, 1 deal flop)
    int playersInHand = 0;
    int lastPlayer = 1;
    int minRaise = BB; // see https://poker.stackexchange.com/questions/2729/what-is-the-min-raise-and-min-reraise-in-holdem-no-limit#targetText=The%20minimum%20raise%20is%20going,blind%20and%20then%20raising%20%242.
    bool isBettingOpen = false;
    int actionCount = -1;
    std::string infosetString;
    bool infosetStringGenerated = false;
    std::vector<ACTION> history;// = new std::vector<ACTION>;

    std::vector<ACTION> lastActions{ACTION::NONE,ACTION::NONE};
    
    int playersDecided;
    int totalPlayers;
    State* passThrough;
    std::vector<int> contStrategies;
    
public:
    //(const OCHSTable &ochstable,const EMDTable &emdtable);
    virtual int GetNextPlayer();
    int GetNextPlayer(int lastToMoveTemp);
    int GetLastPlayer(int playerThatRaised);
    int GetNumberOfPlayersThatNeedToAct();
    int GetActivePlayers(bool* newIsPlayerIn);
    int GetNumberOfAllInPlayers();
    virtual void CreateChildren();
    virtual bool IsPlayerInHand(int traverser);
    virtual Infoset* GetInfoset();
    virtual Infoset* GetInfosetLeaf();
    virtual Infoset* GetInfosetSecondary();
    virtual bool IsPlayerTurn(int traverser);
    int BettingRound();
    virtual State* DoRandomAction();
    virtual float GetReward(int traverser);
    virtual float GetRewardRealTime(int traverser);
    virtual ~State();
    virtual int whichState()=0;
    virtual std::vector<ACTION> GetValidActions();
    virtual Infoset* GetInfosetRealTime();
    virtual State* clone() const = 0; //in order to copy
    virtual State* GetLeafState(State* gs);
    virtual State* GetNextLeafState();
    virtual void SetStrategy(int k);
    
    virtual State* GetSavedState(){return nullptr;};
    virtual std::vector<int> GetStrategies(){return std::vector<int>{};};
    virtual bool HaveAllDecided(){return 0;};
    
    virtual void CreateChildrenRealTime(){};
    virtual State* DoRandomActionRealTime(){return nullptr;};
};


class TerminalState : public State {
private:
    bool rewardGenerated = false;
    
public:
    TerminalState(int* stacks, int* bets, std::vector<ACTION> history,
                 std::vector<std::vector<int>> playerCards, std::vector<int> tableCards, std::vector<ACTION> lastActions,
                  bool* isPlayerIn);
    float GetReward(int player) override;
    float GetRewardRealTime(int player) override;
    void CreateRewards();
    void CreateRewardsRealTime();
    int whichState() override; //return 1,2,3
    std::vector<ACTION> GetValidActions() override;
    State* clone() const override {return new TerminalState(*this);}
};
    
    
class PlayState : public State{
    
public:
    PlayState(int bettingRound, int playerToMove, int lastToMove, int minRaise,
              int playersInHand,int* stacks, int* bets, std::vector<ACTION> history,
              std::vector<std::vector<int>> playerCards, std::vector<int> tableCards, std::vector<ACTION> lastActions,
              bool* isPlayerIn,bool isBettingOpen);

    void CreateChildren() override;
    int GetValidActionsCount();
    std::vector<ACTION> GetValidActions() override;// = new std::vector<ACTION>;
    bool IsPlayerTurn(int player) override;
    bool IsPlayerInHand(int player) override;
    Infoset* GetInfoset() override;
    Infoset* GetInfosetRealTime() override;
    Infoset* GetInfosetSecondary() override;
    int whichState() override;
    State* clone() const override {
        State* cloneState = new PlayState(*this);
        int* deepStacks = new int[nofPlayers];
        std::memcpy(deepStacks, stacks, sizeof(int)*nofPlayers);
        cloneState->stacks = deepStacks;
        int* deepBets = new int[nofPlayers];
        std::memcpy(deepBets, bets, sizeof(int)*nofPlayers);
        cloneState->bets = deepBets;
        int* deepRewards = new int[nofPlayers];
        std::memcpy(deepRewards, rewards, sizeof(int)*nofPlayers);
        cloneState->rewards = deepRewards;
        bool* deepPlayerIn = new bool[nofPlayers];
        std::memcpy(deepPlayerIn, isPlayerIn, sizeof(bool)*nofPlayers);
        cloneState->isPlayerIn = deepPlayerIn;
        return cloneState;
    }
    State* GetLeafState(State* gs) override;
};
    
    
class ChanceState : public State {
public:
    ~ChanceState();
    ChanceState(int mainPlayer);
    ChanceState(int bettingRound, int playersInHand,int* stacks, int* bets, std::vector<ACTION> history,
                std::vector<std::vector<int>> playerCards, std::vector<int> tableCards, std::vector<ACTION> lastActions,
                bool* isPlayerIn);
    void CreateChildren() override;
    void CreateChildrenRealTime() override;
    State* DoRandomAction() override;
    State* DoRandomActionRealTime() override;
    std::vector<PlayState*> GetFirstActionStates();// = new std::vector<PlayState>;
    bool IsPlayerInHand(int player) override;
    int whichState() override;
    std::vector<ACTION> GetValidActions() override;
    State* clone() const override {return new ChanceState(*this);}
};


class LeafState : public State {
public:
    State* passThrough;
    int playersDecided = 0;
    int totalPlayers;
    std::vector<int> contStrategies;
public:
    LeafState(State* gs, int allPlayers);
    LeafState(State* gs, int playersThatMoved, int allPlayers, int playersTurn, std::vector<int> contStrategies);
    int whichState() override; //return 1,2,3
    State* clone() const override {return new LeafState(*this);}
    State* GetNextLeafState() override;
    int GetNextPlayer() override;
    void SetStrategy(int k) override;
    Infoset* GetInfosetLeaf() override;
    State* GetSavedState() override;
    std::vector<int> GetStrategies() override;
    bool HaveAllDecided() override;
    bool IsPlayerTurn(int traverser) override;
};

#endif /* LiveState_hpp */
