//
//  State.cpp
//  PokerBot copy
//
//  Created by Maki Hatz on 15.11.20.
//

#include "State.hpp"

int State::GetNextPlayer()
{
    return GetNextPlayer(lastPlayer);
}

int State::GetNextPlayer(int lastToMoveTemp)
{
    for (int i = (playerToMove + 1) % nofPlayers; i != (lastToMoveTemp + 1) % nofPlayers;
        i = (i + 1) % nofPlayers)
    {
        if (isPlayerIn[i] && lastActions[i] != ACTION.ALLIN)
        {
            return i;
        }
    }
    return -1;
}

int State::GetLastPlayer(int playerThatRaised)
{
    int last = -1;
    for (int i = (playerThatRaised + 1) % nofPlayers; i != (playerThatRaised) % nofPlayers;
        i = (i + 1) % nofPlayers)
    {
        if (isPlayerIn[i] && lastActions[i] != ACTION.ALLIN)
        {
            last = i;
        }
    }
    return last;
}


int State::GetNumberOfPlayersThatNeedToAct()
{
    // does not include all-in players
    int count = 0;
    for (int i = 0; i < nofPlayers; i++)
    {
        if (isPlayerIn[i] == true && lastActions[i] != ACTION.ALLIN)
            count++;
    }
    return count;
}



TerminalState::TerminalState(int* stacks, int* bets, std::vector<ACTION> history,
                             std::vector<int> playerCards, std::vector<int> tableCards, ACTION* lastActions,
                              bool* isPlayerIn)
{
            this->stacks = stacks;
            this->playerCards = playerCards;
            this->tableCards = tableCards;
            this->lastActions = lastActions;
            this->isPlayerIn = isPlayerIn;
            this->bets = bets;
            this->stacks = stacks;
            this->history = history;
            rewardGenerated = false;
        }

float TerminalState::GetReward(int player)
{
    if (!rewardGenerated)
        CreateRewards();
    if (rewards.Sum() != 0)
        throw new Exception("Wrong reward calculation");
    return rewards[player];
}


void TerminalState::CreateRewards()
{
        for (int i = 0; i < nofPlayers; ++i)
        {
            rewards[i] -= bets[i]; // the bet amounts are considered lost
        }
        playersInHand = isPlayerIn.Where(c => c).Count();

        if (playersInHand == 1)
        {
            for (int i = 0; i < Global.nofPlayers; ++i)
            {
                if (isPlayerIn[i])
                {
                    rewards[i] += bets.Sum();
                }
            }
        }
        else
        {
            // at least 2 players are in
            std::vector<int>* handValues = new std::vector<int>(nofPlayers);
            for (int i = 0; i < Global.nofPlayers; ++i)
            {
                if (isPlayerIn[i])
                {
                    ulong cardsBitmask = playerCards[i].Item1 + playerCards[i].Item2;
                    for (int k = 0; k < tableCards.Count; ++k)
                    {
                        cardsBitmask |= tableCards[k];
                    }
                    handValues.Add(Global.handEvaluator.Evaluate(cardsBitmask));
                }
            }
            // temphandval contains values of each players hand who is in
            List<int> indicesWithBestHands = new List<int>();
            int maxVal = handValues.Max();

            var maxIndex = handValues.IndexOf(maxVal);
            while (maxIndex != -1)
            {
                indicesWithBestHands.Add(maxIndex);
                handValues[maxIndex] = 0;
                maxIndex = handValues.IndexOf(maxVal);
            }
            for (int i = 0; i < indicesWithBestHands.Count(); ++i)
            {
                rewards[indicesWithBestHands[i]] += bets.Sum() / indicesWithBestHands.Count();
            }
        }
        rewardGenerated = true;
    }
}






ChanceState::ChanceState()
{
    for (int i = 0; i < nofPlayers; ++i)
    {
        isPlayerIn[i] = true;
        stacks[i] = Global.buyIn;
        lastActions[i] = ACTION.NONE;
    }
    bets[0] = SB;
    bets[1] = BB;
    stacks[0] = buyIn - SB;
    stacks[1] = buyIn - BB;
    bettingRound = 0;
    lastPlayer = 1; // initially the BB player is last to act
    minRaise = BB;
    playersInHand = nofPlayers;
}

ChanceState::ChanceState(int bettingRound, int playersInHand,int* stacks, int* bets, std::vector<ACTION> history,
              std::vector<int> playerCards, std::vector<int> tableCards, ACTION* lastActions,
                         bool* isPlayerIn){
    
    
    this.stacks = stacks;
    this.playerCards = playerCards;
    this.tableCards = tableCards;
    this.lastActions = lastActions;
    this.isPlayerIn = isPlayerIn;
    this.bets = bets;
    this.stacks = stacks;
    this.history = history;
    this.playersInHand = playersInHand;
    this.bettingRound = bettingRound;
    
    
};
