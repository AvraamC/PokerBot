//
//  State.hpp
//  PokerBot copy
//
//  Created by Maki Hatz on 15.11.20.
//

#ifndef State_hpp
#define State_hpp

#include <stdio.h>
#include <vector>
#include <string>
#include "GlobalsAbs.hpp"
#include "Infoset.hpp"
#include "OCHS.hpp"
#include "EMDTable.hpp"
#include "Deck.hpp"

class State{
public:
    
    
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
    
    void DestroyRecursive(State* node);

    virtual void CreateChildren(Deck& deckk);
    virtual bool IsPlayerInHand(int traverser);
    virtual Infoset* GetInfoset();
    virtual Infoset* GetInfosetSecondary();
    virtual bool IsPlayerTurn(int traverser);
    int BettingRound();
    virtual State* DoRandomAction(Deck& deckk);
    virtual float GetReward(int traverser);
    virtual ~State();
    virtual int whichState()=0;
};

class TerminalState : public State {
private:
    bool rewardGenerated = false;
    
public:
    TerminalState(int* stacks, int* bets, std::vector<ACTION> history,std::vector<std::vector<int>> playerCards, std::vector<int> tableCards, std::vector<ACTION> lastActions,
                  bool* isPlayerIn);
    float GetReward(int player) override;
    void CreateRewards();
    int whichState() override; //return 1,2,3
};
    
    
class PlayState : public State{
    
public:
    PlayState(int bettingRound, int playerToMove, int lastToMove, int minRaise,
              int playersInHand,int* stacks, int* bets, std::vector<ACTION> history,std::vector<std::vector<int>> playerCards, std::vector<int> tableCards, std::vector<ACTION> lastActions,bool* isPlayerIn,bool isBettingOpen);

    void CreateChildren(Deck& deckk) override;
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
    ChanceState();
    ChanceState(int bettingRound, int playersInHand,int* stacks, int* bets, std::vector<ACTION> history,
                std::vector<std::vector<int>> playerCards, std::vector<int> tableCards, std::vector<ACTION> lastActions,
                bool* isPlayerIn);
    void CreateChildren(Deck& deckk) override;
    State* DoRandomAction(Deck& deckk) override;
    std::vector<PlayState*> GetFirstActionStates();// = new std::vector<PlayState>;
    bool IsPlayerInHand(int player) override;
    int whichState() override;
};
    


#endif /* State_hpp */
