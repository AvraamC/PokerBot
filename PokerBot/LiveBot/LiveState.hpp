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
    
    
public:
    //(const OCHSTable &ochstable,const EMDTable &emdtable);
    int GetNextPlayer();
    int GetNextPlayer(int lastToMoveTemp);
    int GetLastPlayer(int playerThatRaised);
    int GetNumberOfPlayersThatNeedToAct();
    int GetActivePlayers(bool* newIsPlayerIn);
    int GetNumberOfAllInPlayers();
    virtual void CreateChildren();
    virtual bool IsPlayerInHand(int traverser);
    virtual Infoset* GetInfoset();
    virtual Infoset* GetInfosetSecondary();
    virtual bool IsPlayerTurn(int traverser);
    int BettingRound();
    virtual State* DoRandomAction();
    virtual float GetReward(int traverser);
    virtual ~State();
    virtual int whichState()=0;
    virtual std::vector<ACTION> GetValidActions();
};

class TerminalState : public State {
private:
    bool rewardGenerated = false;
    
public:
    TerminalState(int* stacks, int* bets, std::vector<ACTION> history,
                 std::vector<std::vector<int>> playerCards, std::vector<int> tableCards, std::vector<ACTION> lastActions,
                  bool* isPlayerIn);
    float GetReward(int player) override;
    void CreateRewards();
    int whichState() override; //return 1,2,3
    std::vector<ACTION> GetValidActions();
};
    
    
class PlayState : public State{
    
public:
    PlayState(int bettingRound, int playerToMove, int lastToMove, int minRaise,
              int playersInHand,int* stacks, int* bets, std::vector<ACTION> history,
              std::vector<std::vector<int>> playerCards, std::vector<int> tableCards, std::vector<ACTION> lastActions,
              bool* isPlayerIn,bool isBettingOpen);

    void CreateChildren() override;
    int GetValidActionsCount();
    std::vector<ACTION> GetValidActions();// = new std::vector<ACTION>;
    bool IsPlayerTurn(int player) override;
    bool IsPlayerInHand(int player) override;
    Infoset* GetInfoset() override;
    Infoset* GetInfosetSecondary() override;
    int whichState() override;
};
    
    
class ChanceState : public State {
public:
    ~ChanceState();
    ChanceState(int mainPlayer);
    ChanceState(int bettingRound, int playersInHand,int* stacks, int* bets, std::vector<ACTION> history,
                std::vector<std::vector<int>> playerCards, std::vector<int> tableCards, std::vector<ACTION> lastActions,
                bool* isPlayerIn);
    void CreateChildren() override;
    State* DoRandomAction() override;
    std::vector<PlayState*> GetFirstActionStates();// = new std::vector<PlayState>;
    bool IsPlayerInHand(int player) override;
    int whichState() override;
    std::vector<ACTION> GetValidActions();
};
#endif /* LiveState_hpp */
