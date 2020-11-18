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

class State{
public:
    std::vector<int>* PlayerCards = new std::vector<int>;
    std::vector<int>* TableCards = new std::vector<int>;
    int* stacks = new int[nofPlayers];
    int* bets = new int[nofPlayers];
    int* rewards = new int[nofPlayers];
    int* isPlayerIn = new int[nofPlayers];
    

    std::vector<State> children;
    int playerToMove = 2 % nofPlayers;
    int bettingRound = 0; // 0, 1, 2, 3 (0 deal player cards, 1 first betting round, 1 deal flop)
    int playersInHand = 0;
    int lastPlayer = 1;
    int minRaise = BB; // see https://poker.stackexchange.com/questions/2729/what-is-the-min-raise-and-min-reraise-in-holdem-no-limit#targetText=The%20minimum%20raise%20is%20going,blind%20and%20then%20raising%20%242.
    bool isBettingOpen = false;
    int actionCount = -1;
    std::string infosetString;
    bool infosetStringGenerated = false;
    std::vector<ACTION>* history = new std::vector<ACTION>;

    ACTION* lastActions;// = new ACTION[Global.nofPlayers];
    
public:
    int GetNextPlayer();
    int GetNextPlayer(int lastToMoveTemp);
    int GetLastPlayer(int playerThatRaised);
    int GetNumberOfPlayersThatNeedToAct();
    int GetActivePlayers(bool* newIsPlayerIn);
    int GetNumberOfAllInPlayers();
    void CreateChildren();
    bool IsPlayerInHand(int traverser):
    Infoset GetInfoset();
    Infoset GetInfosetSecondary();
    bool IsPlayerTurn(int traverser);
    int BettingRound();
    State DoRandomAction();
    float GetReward(int traverser);
    
    virtual int whichState()=0;
};

class TerminalState : public State {
private:
    bool rewardGenerated = false;
    
public:
    TerminalState(int* stacks, int* bets, std::vector<ACTION> history,
                 std::vector<int> playerCards, std::vector<int> tableCards, ACTION* lastActions,
                  bool* isPlayerIn);
    
    float GetReward(int player);
    void CreateRewards();
    int whichState(); //return 1,2,3
    
};
    
    
class PlayState : public State{
    
public:
    PlayState(int bettingRound, int playerToMove, int lastToMove, int minRaise,
              int playersInHand,int* stacks, int* bets, std::vector<ACTION> history,
              std::vector<int> playerCards, std::vector<int> tableCards, ACTION* lastActions,
              bool* isPlayerIn);
    
    void CreateChildren();
    int GetValidActionsCount();
    std::vector<ACTION>* GetValidActions = new std::vector<ACTION>;
    bool IsPlayerTurn(int player);
    bool IsPlayerInHand(int player);
    Infoset GetInfoset();
    Infoset GetInfosetSecondary();
    int whichState();
};
    
    
class ChanceState : public State {
public:
    ChanceState();
    ChanceState(int bettingRound, int playersInHand,int* stacks, int* bets, std::vector<ACTION> history,
                std::vector<int> playerCards, std::vector<int> tableCards, ACTION* lastActions,
                bool* isPlayerIn);
    void CreateChildren();
    State DoRandomAction();
    std::vector<PlayState>* GetFirstActionStates = new std::vector<PlayState>;
    bool IsPlayerInHand(int player);
    int whichState();
};
    


#endif /* State_hpp */
