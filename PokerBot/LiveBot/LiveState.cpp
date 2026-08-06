//
//  LiveState.cpp
//  PokerBot live
//
//  Created by Avraam Chatzimichailidis on 12.12.20.
//

#include "LiveState.hpp"
#include <iostream>
#include <string>
#include "../Evaluator/PokerEvaluator.hpp"
#include "../Abstractions/Deck.hpp"
#include "../Abstractions/EMDTable.hpp"
#include "../Abstractions/OCHS.hpp"
#include <map>
#include <regex>
#include "CardTranslation.hpp"
#include <sstream>
/*
State::State(const OCHSTable &ochstable,const EMDTable &emdtable){
    flopIndices = emdtable.flopIndices;
    turnIndices = emdtable.turnIndices;
    riverIndices = ochstable.riverIndices;
}*/

State::~State(){
    //std::cout << "State del" <<std::endl;
    delete []stacks;
    delete []bets;
    delete []rewards;
    delete []isPlayerIn;
    
    for(auto child : children)
        delete child;
    
    children.clear();
    playerCards.clear();
    tableCards.clear();
    history.clear();
    lastActions.clear();
}

int State::GetNextPlayer()
{
    return GetNextPlayer(lastPlayer);
}

int State::GetNextPlayer(int lastToMoveTemp)
{
    //Do check if two check or if enough have raised etc. Check rules boi!!!
    //std::cout << "last Action is "<< MapAction[lastActions[0]]<< ", " <<MapAction[lastActions[1]] << std::endl;
    //std::cout << "Playertomove is "<< playerToMove<< ", lastToMoveTemp is: " <<lastToMoveTemp << std::endl;
    for (int i = (playerToMove + 1) % nofPlayers; i != (lastToMoveTemp + 1) % nofPlayers;
        i = (i + 1) % nofPlayers)
    {
        if (isPlayerIn[i] && (lastActions[i] != ACTION::ALLIN))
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
        if (isPlayerIn[i] && (lastActions[i] != ACTION::ALLIN))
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
        if (isPlayerIn[i] == true && (lastActions[i] != ACTION::ALLIN))
            count++;
    }
    return count;
}

int State::GetActivePlayers(bool *newIsPlayerIn){
    
    int numRemaining = 0;
    for(int i =0;i<nofPlayers;++i){
        if(newIsPlayerIn[i])
            numRemaining+=1;
    }
    
    return numRemaining;
}

int State::GetNumberOfAllInPlayers(){
    
    int numAllIn = 0;
    for(int i =0;i<nofPlayers;++i){
        if(lastActions[i]==ACTION::ALLIN)
            numAllIn+=1;
    }
    
    return numAllIn;
}

void State::CreateChildren(){}

bool State::IsPlayerInHand(int traverser){return 0;}

Infoset* State::GetInfoset(){return nullptr;}

Infoset* State::GetInfosetRealTime(){return nullptr;}

Infoset* State::GetInfosetLeaf(){return nullptr;}

Infoset* State::GetInfosetSecondary(){return nullptr;}

void State::SetStrategy(int k){};

bool State::IsPlayerTurn(int traverser){return 0;}

int State::BettingRound(){
    
    return bettingRound;
}

State* State::DoRandomAction(){return nullptr;}

State* State::GetLeafState(State* gs){return nullptr;}

float State::GetReward(int traverser){return 0;}
float State::GetRewardRealTime(int traverser){return 0;}

State* State::GetNextLeafState(){return nullptr;}

TerminalState::TerminalState(int* stacks, int* bets, std::vector<ACTION> history, std::vector<std::vector<int>> playerCards, std::vector<int> tableCards, std::vector<ACTION> lastActions,bool* isPlayerIn)
{
    //std::cout<<"Terminal state has isPlayerIn: "<<isPlayerIn[0]<<isPlayerIn[1]<<std::endl;
    //this->stacks = stacks;
    this->playerCards = playerCards;
    this->tableCards = tableCards;
    //this->lastActions = lastActions;
    this->lastActions = lastActions;
    
    this->isPlayerIn[0] = isPlayerIn[0];
    this->isPlayerIn[1] = isPlayerIn[1];
    this->bets[0] = bets[0];
    this->bets[1] = bets[1];
    this->stacks[0] = stacks[0];
    this->stacks[1] = stacks[1];
    this->history = history;
    rewardGenerated = false;
    
    //std::cout << "This Terminal State has bets: "<< bets[0] <<", " << bets[1] <<std::endl;
}

int TerminalState::whichState(){return 2;}


float TerminalState::GetReward(int player)
{
    if (!rewardGenerated)
        CreateRewards();
    //std::cout<<"Rewards created!"<<std::endl;
    int tmpsum = 0;
    for(int k=0;k<nofPlayers;++k)
        tmpsum+=rewards[k];
    if (tmpsum != 0){
        std::cout<<"Fix unlimited Calling!!"<<std::endl;
        std::cout<<"Wrong reward calculation"<<std::endl;
        std::cout << "Stacks: "<<this->stacks[0]<<","<<this->stacks[1]<<std::endl;
        std::cout << "Bets: "<<this->bets[0]<<","<<this->bets[1]<<std::endl;
        std::cout << "Rewards: "<<this->rewards[0]<<","<<this->rewards[1]<<std::endl;
    } //Reopen this!!!
    return rewards[player];
}

float TerminalState::GetRewardRealTime(int player)
{
    
    if (!rewardGenerated)
        CreateRewardsRealTime();
    //std::cout<<"Rewards created!"<<std::endl;
    int tmpsum = 0;
    for(int k=0;k<nofPlayers;++k)
        tmpsum+=rewards[k];
    if (tmpsum != 0){
        std::cout<<"Fix unlimited Calling!!"<<std::endl;
        std::cout<<"Wrong reward calculation"<<std::endl;
        std::cout << "Stacks: "<<this->stacks[0]<<","<<this->stacks[1]<<std::endl;
        std::cout << "Bets: "<<this->bets[0]<<","<<this->bets[1]<<std::endl;
        std::cout << "Rewards: "<<this->rewards[0]<<","<<this->rewards[1]<<std::endl;
    } //Reopen this!!!
    return rewards[player];
}


void TerminalState::CreateRewards()
{
    rewards[0]=0;
    rewards[1]=0;
    int betssum = 0;
    for (int i = 0; i < nofPlayers; ++i)
    {
        rewards[i] -= bets[i]; // the bet amounts are considered lost
        betssum+=bets[i];
    }
    playersInHand = 0;
    for(int l=0;l<nofPlayers;++l){
        if(isPlayerIn[l])
            playersInHand+=1;
    }


    if (playersInHand == 1)
    {
        for (int i = 0; i < nofPlayers; ++i)
        {
            if (isPlayerIn[i])
            {
                rewards[i] += betssum;
            }
        }
    }
    else
    {
        char card1char[2];
        std::cout << "Insert Opponent card 1: "<<std::endl;
        std::cin >> card1char;
        Card card1class(card1char);
        int card1 = card1class.cardindex;
        char card2char[2];
        std::cout << "Insert Opponent card 2: "<<std::endl;
        std::cin >> card2char;
        Card card2class(card2char);
        int card2 = card2class.cardindex;
        std::vector<int> tmp{card1,card2};
        playerCards.push_back(tmp);
        // at least 2 players are in
        std::vector<int> handValues(nofPlayers);
        //int* allcards;
        int total_cardnum = 2+tableCards.size();
        //std::cout <<"history_len is "<<this->history.size()<<std::endl;
        //std::cout <<"history is "<<this->history[0]<<std::endl;
        int allcards[total_cardnum]; //=new int[total_cardnum];
        for (int i = 0; i < nofPlayers; ++i)
        {
            //std::cout<<"is player in?"<<isPlayerIn[i]<<std::endl;
            if (isPlayerIn[i])
            {
                //ulong cardsBitmask = playerCards[i].Item1 + playerCards[i].Item2;
                allcards[0] = playerCards[i][0];
                allcards[1] = playerCards[i][1];
                for (int k = 0; k < tableCards.size(); ++k)
                {
                    allcards[k+2] = tableCards.at(k);
                }
                //handValues.Add(Global.handEvaluator.Evaluate(cardsBitmask));
                handValues.at(i) = Evaluator::shared_instance().Lookuphand(allcards);
                //handValues.push_back(Evaluator::shared_instance().Lookuphand(allcards));
            }
        }
        // temphandval contains values of each players hand who is in
        std::vector<int> indicesWithBestHands;
        int maxVal = *max_element(handValues.begin(), handValues.end());//handValues.Max();

        std::vector<int>::iterator it = std::find(handValues.begin(), handValues.end(), maxVal);
        auto maxIndex = std::distance(handValues.begin(), it);//.IndexOf(maxVal);
        //while (maxIndex != -1)
        while (maxIndex < handValues.size())
        {
            indicesWithBestHands.push_back(maxIndex);
            handValues.at(maxIndex) = -1;
            //maxIndex = handValues.IndexOf(maxVal);
            std::vector<int>::iterator it = std::find(handValues.begin(), handValues.end(), maxVal);
            maxIndex = std::distance(handValues.begin(), it);
        }
        
        for (int i = 0; i < indicesWithBestHands.size(); ++i)
        {
            std::cout <<"Player that won: "<< indicesWithBestHands.at(i) <<std::endl;
            rewards[indicesWithBestHands.at(i)] += betssum / indicesWithBestHands.size();
        }
    }
    rewardGenerated = true;
}

void TerminalState::CreateRewardsRealTime()
{
    rewards[0]=0;
    rewards[1]=0;
    int betssum = 0;
    for (int i = 0; i < nofPlayers; ++i)
    {
        rewards[i] -= bets[i]; // the bet amounts are considered lost
        betssum+=bets[i];
    }
    playersInHand = 0;
    for(int l=0;l<nofPlayers;++l){
        if(isPlayerIn[l])
            playersInHand+=1;
    }


    if (playersInHand == 1)
    {
        for (int i = 0; i < nofPlayers; ++i)
        {
            if (isPlayerIn[i])
            {
                rewards[i] += betssum;
            }
        }
    }
    else
    {
        std::vector<int> handValues(nofPlayers);
        //int* allcards;
        int total_cardnum = 2+tableCards.size();
        //std::cout <<"history_len is "<<this->history.size()<<std::endl;
        //std::cout <<"history is "<<this->history[0]<<std::endl;
        int allcards[total_cardnum]; //=new int[total_cardnum];
        for (int i = 0; i < nofPlayers; ++i)
        {
            //std::cout<<"is player in?"<<isPlayerIn[i]<<std::endl;
            if (isPlayerIn[i])
            {
                //ulong cardsBitmask = playerCards[i].Item1 + playerCards[i].Item2;
                allcards[0] = playerCards[i][0];
                allcards[1] = playerCards[i][1];
                for (int k = 0; k < tableCards.size(); ++k)
                {
                    allcards[k+2] = tableCards.at(k);
                }
                //handValues.Add(Global.handEvaluator.Evaluate(cardsBitmask));
                handValues.at(i) = Evaluator::shared_instance().Lookuphand(allcards);
                //handValues.push_back(Evaluator::shared_instance().Lookuphand(allcards));
            }
        }
        // temphandval contains values of each players hand who is in
        std::vector<int> indicesWithBestHands;
        int maxVal = *max_element(handValues.begin(), handValues.end());//handValues.Max();

        std::vector<int>::iterator it = std::find(handValues.begin(), handValues.end(), maxVal);
        auto maxIndex = std::distance(handValues.begin(), it);//.IndexOf(maxVal);
        //while (maxIndex != -1)
        while (maxIndex < handValues.size())
        {
            indicesWithBestHands.push_back(maxIndex);
            handValues.at(maxIndex) = -1;
            //maxIndex = handValues.IndexOf(maxVal);
            std::vector<int>::iterator it = std::find(handValues.begin(), handValues.end(), maxVal);
            maxIndex = std::distance(handValues.begin(), it);
        }
        
        for (int i = 0; i < indicesWithBestHands.size(); ++i)
        {
            //std::cout <<"Player that won: "<< i <<std::endl;
            rewards[indicesWithBestHands.at(i)] += betssum / indicesWithBestHands.size();
        }
    }
    rewardGenerated = true;
}



ChanceState::~ChanceState(){
    
    //std::cout << "Boyyy I was called " <<std::endl;
    
    //delete []stacks;
    //delete []bets;
    
}


ChanceState::ChanceState(int mainPlayer)
{
    for (int i = 0; i < nofPlayers; ++i)
    {
        isPlayerIn[i] = true;
        stacks[i] = buyIn;
        lastActions[i] = ACTION::NONE;
    }
    bets[0] = SB;
    bets[1] = BB;
    stacks[0] = buyIn - SB;
    stacks[1] = buyIn - BB;
    bettingRound = 0;
    lastPlayer = 1; // initially the BB player is last to act
    minRaise = BB;
    playersInHand = nofPlayers;
    mainPlayer = mainPlayer;
}

ChanceState::ChanceState(int bettingRound, int playersInHand,int* stacks, int* bets, std::vector<ACTION> history,
              std::vector<std::vector<int>> playerCards, std::vector<int> tableCards, std::vector<ACTION> lastActions,
                         bool* isPlayerIn){
    
    
    //this->stacks = stacks;
    this->playerCards = playerCards;
    this->tableCards = tableCards;
    this->lastActions = lastActions;
    this->isPlayerIn[0] = isPlayerIn[0];
    this->isPlayerIn[1] = isPlayerIn[1];
    this->bets[0] = bets[0];
    this->bets[1] = bets[1];
    this->stacks[0] = stacks[0];
    this->stacks[1] = stacks[1];
    this->history = history;
    this->playersInHand = playersInHand;
    this->bettingRound = bettingRound;
    
    //std::cout << "This Chance State has bets: "<< bets[0] <<", " << bets[1] <<std::endl;
    
};

int ChanceState::whichState(){return 1;}

void ChanceState::CreateChildren(){
    
    if(children.size() != 0)
        return;
    
    int lastToMoveTemp = -1;
    int minRaiseTemp = BB;
    int newBettingRound = bettingRound + 1;

    if(bettingRound == 0){
        
        for(int i = 2 % nofPlayers;;i = (i+1)%nofPlayers){
            
            if(isPlayerIn[i] && (lastActions[i] != ACTION::ALLIN))
                lastToMoveTemp = i;
            
            if(i==1)
                break;
            
        }
    }
    else if (bettingRound > 0){
        
        for(int i = 0;i<nofPlayers;++i){
            
            if(isPlayerIn[i] && (stacks[i] != 0))
                lastToMoveTemp = i;
            
        }
        //playerToMove = (mainPlayer + 1)%2; //NEW
        //lastToMoveTemp = mainPlayer; //NEW
        lastToMoveTemp = playerToMove;//NEW
        playerToMove = (playerToMove + 1)%2; //NEW
         
    }
    
    std::vector<std::vector<int>> playerCardsNew(playerCards);
    std::vector<int> tableCardsNew(tableCards);
    
    switch (bettingRound) {
        case 0: {
            Deck::shared_instance().Shuffle();
            /*std::string card1;
            std::cin >> card1;
            std::string card2;
            std::cin >> card2;*/
            char card1char[2];
            char card2char[2];
            std::cout << "Insert card1: "<<std::endl;
            std::cin >> card1char;
            Card card1class(card1char);
            int card1 = card1class.cardindex;
            std::cout << "Insert card2: "<<std::endl;
            std::cin >> card2char;
            Card card2class(card2char);
            int card2 = card2class.cardindex;
            std::vector<int> tmp{card1,card2};
            playerCardsNew.push_back(tmp);
        }break;
            
        case 1: {
            /*playerToMove+=1;
            playerToMove = playerToMove%nofPlayers;
            lastPlayer +=1;
            lastPlayer = lastPlayer%nofPlayers;
            lastToMoveTemp = lastPlayer;*/
            char fcard1char[2];
            char fcard2char[2];
            char fcard3char[2];
            std::cout << "Insert Flop card 1: "<<std::endl;
            std::cin.clear();
            std::cin >> fcard1char;
            //std::getline(std::cin,fcard1char);
            Card fcard1class(fcard1char);
            int fcard1 = fcard1class.cardindex;
            std::cout << "Insert Flop card 2: "<<std::endl;
            std::cin.clear();
            std::cin >> fcard2char;
            Card fcard2class(fcard2char);
            int fcard2 = fcard2class.cardindex;
            std::cout << "Insert Flop card 3: "<<std::endl;
            std::cin.clear();
            std::cin >> fcard3char;
            Card fcard3class(fcard3char);
            int fcard3 = fcard3class.cardindex;
            tableCardsNew.push_back(fcard1);
            tableCardsNew.push_back(fcard2);
            tableCardsNew.push_back(fcard3);
        }break;
            
        case 2: {
            //int tcard1;
            char tcard1char[2];
            std::cout << "Insert Turn card: "<<std::endl;
            std::cin.clear();
            std::cin >> tcard1char;
            Card tcard1class(tcard1char);
            //int fcard2 = tcard1class.cardindex;
            tableCardsNew.push_back(tcard1class.cardindex);
        }break;
            
        case 3: {
            //int rcard1;
            char rcard1char[2];
            std::cout << "Insert River card: "<<std::endl;
            std::cin.clear();
            std::cin >> rcard1char;
            Card rcard1class(rcard1char);
            tableCardsNew.push_back(rcard1class.cardindex);
        }break;
    }
    
    if((GetNumberOfPlayersThatNeedToAct() >= 2) && (bettingRound < 4)){
        
        //std::cout << "Chance into new Playstate "<< bets[0] <<", " << bets[1] <<std::endl;
        children.push_back(new PlayState(newBettingRound, playerToMove, lastToMoveTemp, minRaiseTemp, playersInHand, stacks, bets, history, playerCardsNew, tableCardsNew, lastActions, isPlayerIn, true));
    }
    else{
        
        if(GetNumberOfPlayersThatNeedToAct() == 1){
            
            std::cout << "We just dealt new cards but only 1 player has any actions left" << std::endl;
            return;
        }
        if(bettingRound<3 && (GetNumberOfAllInPlayers()>=2)){
            
            children.push_back(new ChanceState(newBettingRound, GetNumberOfAllInPlayers(), stacks, bets, history, playerCardsNew, tableCardsNew, lastActions, isPlayerIn));
            
        }
        else{
            //std::cout << "Terminal from Chance" << std::endl;
            children.push_back(new TerminalState(stacks, bets, history, playerCardsNew, tableCardsNew, lastActions, isPlayerIn));
        }
        
    }
    
}
/*
void ChanceState::CreateChildrenRealTime(){
    
    if(children.size() != 0)
        return;
    
    int lastToMoveTemp = -1;
    int minRaiseTemp = BB;
    int newBettingRound = bettingRound + 1;

    if(bettingRound == 0){
        
        for(int i = 2 % nofPlayers;;i = (i+1)%nofPlayers){
            
            if(isPlayerIn[i] && (lastActions[i] != ACTION::ALLIN))
                lastToMoveTemp = i;
            
            if(i==1)
                break;
            
        }
    }
    else if (bettingRound > 0){
        
        for(int i = 0;i<nofPlayers;++i){
            
            if(isPlayerIn[i] && (stacks[i] != 0))
                lastToMoveTemp = i;
            
        }
        //playerToMove = (mainPlayer + 1)%2; //NEW
        //lastToMoveTemp = mainPlayer; //NEW
        lastToMoveTemp = playerToMove;//NEW
        playerToMove = (playerToMove + 1)%2; //NEW
         
    }
    
    std::vector<std::vector<int>> playerCardsNew(playerCards);
    std::vector<int> tableCardsNew(tableCards);
    
    switch (bettingRound) {
        case 0: {
            Deck::shared_instance().Shuffle();
            
            char card1char[2];
            char card2char[2];
            std::cout << "Insert card1: "<<std::endl;
            std::cin >> card1char;
            Card card1class(card1char);
            int card1 = card1class.cardindex;
            std::cout << "Insert card2: "<<std::endl;
            std::cin >> card2char;
            Card card2class(card2char);
            int card2 = card2class.cardindex;
            std::vector<int> tmp{card1,card2};
            playerCardsNew.push_back(tmp);
        }break;
            
        case 1: {
            
            char fcard1char[2];
            char fcard2char[2];
            char fcard3char[2];
            std::cout << "Insert Flop card 1: "<<std::endl;
            std::cin.clear();
            std::cin >> fcard1char;
            //std::getline(std::cin,fcard1char);
            Card fcard1class(fcard1char);
            int fcard1 = fcard1class.cardindex;
            std::cout << "Insert Flop card 2: "<<std::endl;
            std::cin.clear();
            std::cin >> fcard2char;
            Card fcard2class(fcard2char);
            int fcard2 = fcard2class.cardindex;
            std::cout << "Insert Flop card 3: "<<std::endl;
            std::cin.clear();
            std::cin >> fcard3char;
            Card fcard3class(fcard3char);
            int fcard3 = fcard3class.cardindex;
            tableCardsNew.push_back(fcard1);
            tableCardsNew.push_back(fcard2);
            tableCardsNew.push_back(fcard3);
        }break;
            
        case 2: {
            //int tcard1;
            char tcard1char[2];
            std::cout << "Insert Turn card: "<<std::endl;
            std::cin.clear();
            std::cin >> tcard1char;
            Card tcard1class(tcard1char);
            //int fcard2 = tcard1class.cardindex;
            tableCardsNew.push_back(tcard1class.cardindex);
        }break;
            
        case 3: {
            //int rcard1;
            char rcard1char[2];
            std::cout << "Insert River card: "<<std::endl;
            std::cin.clear();
            std::cin >> rcard1char;
            Card rcard1class(rcard1char);
            tableCardsNew.push_back(rcard1class.cardindex);
        }break;
    }
    
    if((GetNumberOfPlayersThatNeedToAct() >= 2) && (bettingRound < 4)){
        
        //std::cout << "Chance into new Playstate "<< bets[0] <<", " << bets[1] <<std::endl;
        children.push_back(new PlayState(newBettingRound, playerToMove, lastToMoveTemp, minRaiseTemp, playersInHand, stacks, bets, history, playerCardsNew, tableCardsNew, lastActions, isPlayerIn, true));
    }
    else{
        
        if(GetNumberOfPlayersThatNeedToAct() == 1){
            
            std::cout << "We just dealt new cards but only 1 player has any actions left" << std::endl;
            return;
        }
        if(bettingRound<3 && (GetNumberOfAllInPlayers()>=2)){
            
            children.push_back(new ChanceState(newBettingRound, GetNumberOfAllInPlayers(), stacks, bets, history, playerCardsNew, tableCardsNew, lastActions, isPlayerIn));
            
        }
        else{
            //std::cout << "Terminal from Chance" << std::endl;
            children.push_back(new TerminalState(stacks, bets, history, playerCardsNew, tableCardsNew, lastActions, isPlayerIn));
        }
        
    }
    
}
*/

void ChanceState::CreateChildrenRealTime(){
    
    
    
    if(children.size() != 0)
        children.clear(); //topanga
    
    int lastToMoveTemp = -1;
    int minRaiseTemp = BB;
    int newBettingRound = bettingRound + 1;
    int playerToMoveReset = playerToMove;

    if(bettingRound == 0){
        
        for(int i = 2 % nofPlayers;;i = (i+1)%nofPlayers){
            
            if(isPlayerIn[i] && (lastActions[i] != ACTION::ALLIN))
                lastToMoveTemp = i;
            
            if(i==1)
                break;
            
        }
    }
    else if (bettingRound > 0){
        
        for(int i = 0;i<nofPlayers;++i){
            
            if(isPlayerIn[i] && (stacks[i] != 0))
                lastToMoveTemp = i;
            
        }
        lastToMoveTemp = playerToMove;//NEW
        //playerToMove = (playerToMove + 1)%2; //NEW
        playerToMoveReset = (playerToMove + 1)%2;
    }
    
    std::vector<std::vector<int>> playerCardsNew(playerCards);
    std::vector<int> tableCardsNew(tableCards);
    
    std::vector<int> allCardVec;
    for(int l = 0; l<nofPlayers;++l){
        allCardVec.push_back(playerCardsNew[l][0]);
        allCardVec.push_back(playerCardsNew[l][1]);
    }
    for(int l = 0; l<tableCardsNew.size();++l){
        allCardVec.push_back(tableCardsNew[l]);
    }
    Deck newDeck(allCardVec);
    
    switch (bettingRound) {
        case 0: {
            //Deck::shared_instance().Shuffle();
            for(int i = 0;i<nofPlayers;++i){
                std::vector<int> tmp{Deck::shared_instance().Draw(i*2),Deck::shared_instance().Draw(i*2+1)};
                playerCardsNew.push_back(tmp);
                //playerCardsNew.push_back(Deck::shared_instance().Draw(i*2+1));
                
            }
        }break;
            
        case 1: {
            
            tableCardsNew.push_back(Deck::shared_instance().Draw(nofPlayers*2 + 0));
            tableCardsNew.push_back(Deck::shared_instance().Draw(nofPlayers*2 + 1));
            tableCardsNew.push_back(Deck::shared_instance().Draw(nofPlayers*2 + 2));
        }break;
            
        case 2: {
            //Deck::shared_instance().Shuffle(nofPlayers*2+3);
            newDeck.ShuffleVec();
            tableCardsNew.push_back(newDeck.DrawVec());
        }break;
        case 3: {
            //Deck::shared_instance().Shuffle(nofPlayers*2+4);
            //tableCardsNew.push_back(Deck::shared_instance().Draw(nofPlayers*2 + 4));
            newDeck.ShuffleVec();
            tableCardsNew.push_back(newDeck.DrawVec());
        }break;
    }
    
    if((GetNumberOfPlayersThatNeedToAct() >= 2) && (bettingRound < 4)){
        
        //std::cout << "Chance into new Playstate "<< bets[0] <<", " << bets[1] <<std::endl;
        children.push_back(new PlayState(newBettingRound, playerToMoveReset, lastToMoveTemp, minRaiseTemp, playersInHand, stacks, bets, history, playerCardsNew, tableCardsNew, lastActions, isPlayerIn, true));
    }
    else{
        
        if(GetNumberOfPlayersThatNeedToAct() == 1){
            
            std::cout << "We just dealt new cards but only 1 player has any actions left" << std::endl;
            return;
        }
        if(bettingRound<3 && (GetNumberOfAllInPlayers()>=2)){
            
            children.push_back(new ChanceState(newBettingRound, GetNumberOfAllInPlayers(), stacks, bets, history, playerCardsNew, tableCardsNew, lastActions, isPlayerIn));
            
        }
        else{
            //std::cout << "Terminal from Chance" << std::endl;
            children.push_back(new TerminalState(stacks, bets, history, playerCardsNew, tableCardsNew, lastActions, isPlayerIn));
        }
        
    }
    
}

State* ChanceState::DoRandomAction(){
    
    CreateChildren();
    return children.at(0);
    
}

State* ChanceState::DoRandomActionRealTime(){
    
    CreateChildrenRealTime();
    return children.at(0);
    
}
std::vector<PlayState*> ChanceState::GetFirstActionStates(){
    
    std::vector<PlayState*> gameStates ;
    
    int lastToMoveTemp = -1;
    int minRaiseTemp = BB;
    int newBettingRound = bettingRound + 1;
    
    if(bettingRound == 0){
        
        for(int i = 2 % nofPlayers;;i=(i+1)%nofPlayers){
            
            if(isPlayerIn[i] && (lastActions[i] != ACTION::ALLIN))
                lastToMoveTemp = i;
            
            if(i==1)
                break;
        }
    }
    else if (bettingRound>0){
        
        for(int i = 0;i<nofPlayers;++i){
            
            if(isPlayerIn[i] && stacks[i] != 0)
                lastToMoveTemp = i;
            
        }
        
    }
    //braucht auch kein Hand des nimmt der nur um strengh zu bestimmen
    //kann man hier einfach unindexen die hand für die 169 fälle??
//    std::vector<Hand> startingHands;
//    startingHands.push_back(Util.GetStartingHandChart()); //all starting hands and then start building tree somehow right??
    
    uint8_t cards[2];
    
    
    for(int i = 0;i<169;++i){
        
        std::vector<std::vector<int>> playerCardsNew;
        std::vector<int> tableCardsNew;
        
        hand_unindex(&indexer_2, 0, i, cards);
        std::vector<int> tmp{int(cards[0]),int(cards[1])};
        playerCardsNew.push_back(tmp);
//        playerCardsNew.push_back(tmp);
//        playerCardsNew[0].push_back(int(cards[1]));
//        playerCardsNew[0].push_back(cari);
//        playerCardsNew[0].push_back(cari);
        
        //std::cout << "Chance GetFirstActionStates into new Playstate "<< bets[0] <<", " << bets[1] <<std::endl;
        gameStates.push_back(new PlayState(newBettingRound, playerToMove, lastToMoveTemp, minRaiseTemp, playersInHand, stacks, bets, history, playerCardsNew, tableCardsNew, lastActions, isPlayerIn, true));
        
        
    }
    
    return gameStates;
    
}

bool ChanceState::IsPlayerInHand(int player){
    
    return isPlayerIn[player];
    
}

LeafState::LeafState(State* gs, int allPlayers){
    passThrough = gs;
    playersDecided = 0;
    totalPlayers = allPlayers;
    playerToMove = 0;
    contStrategies.resize(nofPlayers);
    
    this->playerCards = gs->playerCards;
    this->tableCards = gs->tableCards;
    this->lastActions = gs->lastActions;
    this->isPlayerIn[0] = gs->isPlayerIn[0];
    this->isPlayerIn[1] = gs->isPlayerIn[1];
    this->bets[0] = gs->bets[0];
    this->bets[1] = gs->bets[1];
    this->stacks[0] = gs->stacks[0];
    this->stacks[1] = gs->stacks[1];
    this->history = gs->history;
    this->playersInHand = gs->playersInHand;
    this->bettingRound = gs->bettingRound;
}


LeafState::LeafState(State* gs, int playersThatMoved, int allPlayers, int playersTurn, std::vector<int> tmpcontStrategies){
    passThrough = gs;
    playersDecided = playersThatMoved;
    totalPlayers = allPlayers;
    playerToMove = playersTurn;
    contStrategies = tmpcontStrategies;
    
    this->playerCards = gs->playerCards;
    this->tableCards = gs->tableCards;
    this->lastActions = gs->lastActions;
    this->isPlayerIn[0] = gs->isPlayerIn[0];
    this->isPlayerIn[1] = gs->isPlayerIn[1];
    this->bets[0] = gs->bets[0];
    this->bets[1] = gs->bets[1];
    this->stacks[0] = gs->stacks[0];
    this->stacks[1] = gs->stacks[1];
    this->history = gs->history;
    this->playersInHand = gs->playersInHand;
    this->bettingRound = gs->bettingRound;
}

int LeafState::whichState(){return 4;}

State* LeafState::GetNextLeafState(){
    return new LeafState(passThrough,playersDecided+1,totalPlayers, GetNextPlayer(), contStrategies);
}

void LeafState::SetStrategy(int k){
    contStrategies[playerToMove] = k;
}

int LeafState::GetNextPlayer(){
    
    for(int i = (playerToMove+1)%nofPlayers;i!=playerToMove;i=(i+1)%nofPlayers){
        if(isPlayerIn[i])
            return i;
    }
    return -1;
}

State* LeafState::GetSavedState(){
    return passThrough;
}

bool LeafState::IsPlayerTurn(int player){
    return playerToMove==player;
}

std::vector<int> LeafState::GetStrategies(){
    return contStrategies;
}

bool LeafState::HaveAllDecided(){
    return !(playersDecided<totalPlayers);
}

Infoset* LeafState::GetInfosetLeaf(){
    
    if(infosetStringGenerated == false){
        std::string historyString;// = "";//+history;
        
        for(ACTION acti : history){
            historyString += MapAction[acti];
        }
        
        int tableCardsSize = tableCards.size();
        uint8_t cardarray[tableCardsSize+2];
        
        //cardarray[0]=tempPlayerCards[playerToMove][0];
        //cardarray[1]=tempPlayerCards[playerToMove][1];
        cardarray[0]=playerCards[playerToMove][0];
        cardarray[1]=playerCards[playerToMove][1];
        
        for(int i = 0;i<tableCardsSize;++i){
            cardarray[2+i] = tableCards.at(i);
        }
        
        std::string cardString = "L";
        //change to no abstraction! (still lossless applies???)
        if (tableCardsSize == 0)
        {
            
            unsigned long long index = hand_index_last(&indexer_2, cardarray);
            //std::cout <<"Index Preflop: "<<index<<std::endl;
            cardString += "P" + std::to_string(index);;
        }
        else if (tableCardsSize == 3)
        {
            long index = hand_index_last(&indexer_2_3, cardarray);
            //std::cout <<"Index Flop: "<<index<<std::endl;
            cardString += "F" + std::to_string(index);
        }
        else if (tableCardsSize == 4)
        {
            //std::cout << "fucin index dawg " << hand_index_last(&indexer_2_4, cardarray) <<std::endl;
            long index = hand_index_last(&indexer_2_4, cardarray);
            //std::cout <<"Index Turn: "<<index<<std::endl;
            cardString += "T" + std::to_string(index);
        }
        else
        {
            long index = hand_index_last(&indexer_2_5, cardarray);
            //std::cout <<"Index River: "<<index<<std::endl;
            cardString += "R" + std::to_string(index);
        }
        infosetString = historyString + cardString;
        infosetStringGenerated = true;
        
    }
    
//    Global.nodeMap.TryGetValue(infosetString, out Infoset infoset);
    //std::cout << "Infoset String is: " << infosetString << std::endl;
    std::map<std::string,Infoset*>::iterator mit = nodeMap.find(infosetString);
    if(mit != nodeMap.end()){
        //std::cout << "Already have this mf: " << GetValidActionsCount() << std::endl;
        return mit->second;
        //return infoset;
    }
    else
    {
        //std::cout << "Had to create this mf: " <<  GetValidActionsCount() << std::endl;
        Infoset* infoset = new Infoset(4); //4 verschiedene optionen oder???
//        Infoset infosetRet = Global.nodeMap.GetOrAdd(infosetString, infoset);
        nodeMap[infosetString] = infoset;
        return infoset;
    }
}


PlayState::PlayState(int bettingRound, int playerToMove, int lastToMove, int minRaise,
                     int playersInHand,int* stacks, int* bets, std::vector<ACTION> history,
                     std::vector<std::vector<int>> playerCards, std::vector<int> tableCards, std::vector<ACTION> lastActions,
                     bool* isPlayerIn,bool isBettingOpen){
    
    this->lastPlayer = lastToMove;
    this->minRaise = minRaise;
    //this->stacks = stacks;
    this->playerCards = playerCards;
    this->tableCards = tableCards;
    this->lastActions = lastActions;
    this->isPlayerIn[0] = isPlayerIn[0];
    this->isPlayerIn[1] = isPlayerIn[1];
    //std::cout << "This Play State before has bets: "<< this->bets[0] <<", " << this->bets[1] <<std::endl;
    this->bets[0] = bets[0];
    this->bets[1] = bets[1];
    this->stacks[0] = stacks[0];
    this->stacks[1] = stacks[1];
    this->history = history;
    this->playerToMove = playerToMove;
    this->bettingRound = bettingRound;
    this->playersInHand = playersInHand;
    this->isBettingOpen = isBettingOpen;
    
    //std::cout <<"mainplayer is: " <<mainPlayer<<std::endl;
    //std::cout << "This Play State has bets: "<< this->bets[0] <<", " << this->bets[1] <<std::endl;
    //std::cout << &(this->bets)<<" old address is: " << &bets<<std::endl;
}


int PlayState::whichState(){return 0;}

State* PlayState::GetLeafState(State* gs){
    
    int playersIn = gs->playersInHand;
    return new LeafState(gs,playersIn);//passThrough,playersDecided+1,totalPlayers, GetNextPlayer(), contStrategies <- des kommt noch rein hier
}

void PlayState::CreateChildren(){
    
    if(children.size() != 0)
        return;
    
    int pot=0;
    for(int l=0;l<nofPlayers;++l)
        pot += bets[l];
    
    int currentCall = *std::max_element(bets, bets+nofPlayers);
    //std::cout<< "Create Children: Bets are: " << bets[0] << ", "<<bets[1] <<" currentCall: " << currentCall <<std::endl;
    
    /*if(playerToMove!=mainPlayer){
        std::string oppAct;
        std::cout << "Opponents action: "<<std::endl;
        std::cin >> oppAct;
        
        
        std::vector<ACTION> newHistory(history);
        std::vector<ACTION> newLastActions(lastActions);
        
        int newStacks[nofPlayers];
        int newBets[nofPlayers];
        bool newIsPlayerIn[nofPlayers];
        
        for(int l =0 ;l<nofPlayers;++l){
            newStacks[l] = stacks[l];
            newBets[l] = bets[l];
            newIsPlayerIn[l] = isPlayerIn[l];
        }
        
        if (oppAct.find("Raise") != std::string::npos) {
            std::cout << "found Raise!" << '\n';
            
            std::string output = std::regex_replace(
                    oppAct,
                    std::regex("[^0-9]*([0-9]+).*"),
                    std::string("$1")
                    );
            std::cout <<"Raise size is: " << std::stoi(output) <<std::endl;
            int raise = std::stoi(output);
            
            //int raise = (int)(raises[i]*pot);
            int actualRaise = (raise + bets[playerToMove]) - currentCall;
            
            float raises_frac = raise/pot; // Now use pseudo harmonic eig
            if(raises_frac<raises[0]){
                newHistory.push_back(ACTION::RAISE1);
            }
            else if (raises[0]<=raises_frac<raises[1]){
                newHistory.push_back(ACTION::RAISE2);
            }
            else if (raises[1]<=raises_frac){
                newHistory.push_back(ACTION::RAISE3);
            }
            newStacks[playerToMove] -= raise;
            newBets[playerToMove] += raise;
            newLastActions[playerToMove] = ACTION::RAISE;
            
            int newLastPlayer = GetLastPlayer(playerToMove);
            int nextPlayer = GetNextPlayer(newLastPlayer);
            
            if(nextPlayer != -1){
                children.push_back(new PlayState(bettingRound, nextPlayer, newLastPlayer,actualRaise, playersInHand, newStacks, newBets, newHistory,playerCards, tableCards, newLastActions, newIsPlayerIn, true));

            }
        }
        else if (oppAct.find("Allin") != std::string::npos) {
            std::cout << "found Allin!" << '\n';
            
            int raise = stacks[playerToMove];
            int actualRaise = (raise + bets[playerToMove]) - currentCall;
            
            newHistory.push_back(ACTION::ALLIN);
            newLastActions[playerToMove] = ACTION::ALLIN;
            
            newBets[playerToMove] += raise;
            newStacks[playerToMove] = 0;
            
            //std::cout << "All in bets after: "<< newBets[0] <<", " << newBets[1] <<std::endl;
            
            int newLastPlayer = GetLastPlayer(playerToMove);
            int nextPlayer = GetNextPlayer(newLastPlayer);
            
            if(nextPlayer != -1){
                
                //std::cout << "Playstate idk into new Playstate "<< newBets[0] <<", " << newBets[1] <<std::endl;
                children.push_back(new PlayState(bettingRound, nextPlayer, newLastPlayer,actualRaise, playersInHand, newStacks, newBets, newHistory,playerCards, tableCards, newLastActions, newIsPlayerIn, true));
                
            }
            else{
                //otherwise go to chance
                if(bettingRound != 4){
                    //std::cout << "Cahncessss from Playstate" << std::endl;
                    children.push_back(new ChanceState(bettingRound, GetActivePlayers(newIsPlayerIn), newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn));
                    
                }
                else{
                    //std::cout << "Terminal from Playstate 1" << std::endl;
                    children.push_back(new TerminalState(newStacks, newBets, newHistory,playerCards, tableCards, newLastActions, newIsPlayerIn));
                    
                }
                
            }
        }
        else if (oppAct.find("Call") != std::string::npos) {
            std::cout << "found Call!" << '\n';
            
            newHistory.push_back(ACTION::CALL);
            newLastActions[playerToMove] = ACTION::CALL;
            
            newBets[playerToMove] += currentCall - bets[playerToMove];
            newStacks[playerToMove] -= currentCall - bets[playerToMove];
            
            //std::cout << "Whatsthis bets after "<< newBets[0] <<", " << newBets[1] <<std::endl;
            
            int nextPlayer = GetNextPlayer();
            
            if(nextPlayer != -1){
                
                //std::cout << "Whatsthis bets into new Playstate "<< newBets[0] <<", " << newBets[1] <<std::endl;
                children.push_back(new PlayState(bettingRound, nextPlayer, lastPlayer, minRaise, playersInHand, newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn, isBettingOpen));
                
            }
            else{
                
                //all players have moved
                if(bettingRound < 4){
                    //some cards are still missing, chance
                    children.push_back(new ChanceState(bettingRound, GetActivePlayers(newIsPlayerIn), newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn));
                    
                }
                else if(bettingRound == 4){
                    // terminal, all cards are already dealt
                    //std::cout << "Terminal from Playstate 5" << std::endl;
                    children.push_back(new TerminalState(newStacks, newBets, newHistory, playerCards, tableCards, lastActions, isPlayerIn));
                    
                }
                
            }
        }
        else if (oppAct.find("Fold") != std::string::npos) {
            std::cout << "found Fold!" << '\n';
        
            newHistory.push_back(ACTION::FOLD);
            newLastActions[playerToMove] = ACTION::FOLD;
            newIsPlayerIn[playerToMove] = false;
            
            int nextPlayer = GetNextPlayer();
            
            if(GetActivePlayers(newIsPlayerIn) == 1){
                //std::cout << "Terminal from Playstate 3 with get next player: " << newIsPlayerIn[0]<<","<<newIsPlayerIn[1]<<std::endl;
                children.push_back(new TerminalState(newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn));
                
            }
            else if(nextPlayer != -1){
                //std::cout << "Playstate idk 50:50 into new Playstate "<< newBets[0] <<", " << newBets[1] <<std::endl;
                children.push_back(new PlayState(bettingRound, nextPlayer, lastPlayer, minRaise, playersInHand, newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn, isBettingOpen));
                
            }
            else{
                //here the betting round is over, there is more than 1 player left
                if(bettingRound != 4){
                    //std::cout << "Chance from Playstate betting ungleich 4" << std::endl;
                    children.push_back(new ChanceState(bettingRound, GetActivePlayers(newIsPlayerIn), newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn));
                    
                }
                else{
                    //std::cout << "Terminal from Playstate 4" << std::endl;
                    children.push_back(new TerminalState(newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn));
                    
                }
                
            }
        }
    }*/
    //else{
        if(isBettingOpen){
        
        for(int i = 0; i<3 ;++i){
            
            std::vector<ACTION> newHistory(history);
            std::vector<ACTION> newLastActions(lastActions);
            //std::cout << newHistory.max_size()<<std::endl;
            //std::cout<<history.size()<<std::endl;
            //newHistory = history;
            
            //for(auto action : *history)
            //    newHistory.push_back(action);
            
            int newStacks[nofPlayers];
            int newBets[nofPlayers];
            //ACTION newLastActions[nofPlayers];
            bool newIsPlayerIn[nofPlayers];
            
            
            for(int l =0 ;l<nofPlayers;++l){
                newStacks[l] = stacks[l];
                newBets[l] = bets[l];
                //newLastActions[l] = lastActions[l];
                newIsPlayerIn[l] = isPlayerIn[l];
            }
            
            int raise = (int)(raises[i]*pot);
            int actualRaise = (raise + bets[playerToMove]) - currentCall;
            
            //std::cout << "First Cond: " << (actualRaise < minRaise) <<" Second Cond: " << (raise >= stacks[playerToMove])<<std::endl;
            //std::cout << "raise: "<<raise <<"stacks "<<stacks[playerToMove] <<std::endl;
            //std::cout << "Stack0: " << stacks[0] <<" Stack1: " << stacks[1] <<" Bets0: " << bets[0] <<" Bets1: " <<bets[1] <<" Raise: " << raise<<" Pot: " << pot <<" currentCall: " << currentCall<<" actualRaise: " << actualRaise<< " PlayerToMove: "<< playerToMove<<std::endl;
            if((actualRaise < minRaise) || (raise >= stacks[playerToMove]))
                continue;
            
            if(i == 0)
                newHistory.push_back(ACTION::RAISE1);
            else if(i == 1){
                newHistory.push_back(ACTION::RAISE2);
                
            }
            else if(i == 2)
                newHistory.push_back(ACTION::RAISE3);
            
            newStacks[playerToMove] -= raise;
            newBets[playerToMove] += raise;
            newLastActions[playerToMove] = ACTION::RAISE;
            
            int newLastPlayer = GetLastPlayer(playerToMove);
            int nextPlayer = GetNextPlayer(newLastPlayer);
            
            if(nextPlayer != -1){
                
                //std::cout<< "Create Children afterwards: Bets are: " << newBets[0] << ", "<<newBets[1] << " loop ind is: "<< i<<std::endl;
                
                children.push_back(new PlayState(bettingRound, nextPlayer, newLastPlayer,actualRaise, playersInHand, newStacks, newBets, newHistory,playerCards, tableCards, newLastActions, newIsPlayerIn, true));

            }
            else{
                
                std::cout << "Someone raised but there is noone left to play next" <<std::endl;
                return;
                
            }
            
        }
        //all-in
        if(stacks[playerToMove]>0){
            //std::cout << "all_in!";
            
            int raise = stacks[playerToMove];
            int actualRaise = (raise + bets[playerToMove]) - currentCall;
            
            std::vector<ACTION> newHistory(history);
            std::vector<ACTION> newLastActions(lastActions);
            
            int newStacks[nofPlayers];
            int newBets[nofPlayers];
            //ACTION newLastActions[nofPlayers];
            bool newIsPlayerIn[nofPlayers];
            
            
            for(int l =0 ;l<nofPlayers;++l){
                newStacks[l] = stacks[l];
                newBets[l] = bets[l];
                //newLastActions[l] = lastActions[l];
                newIsPlayerIn[l] = isPlayerIn[l];
            }
            
            //std::cout << "All in bets before: "<< newBets[0] <<", " << newBets[1] <<std::endl;
            
            if(actualRaise >= minRaise){
                
                newHistory.push_back(ACTION::ALLIN);
                newLastActions[playerToMove] = ACTION::ALLIN;
                
                newBets[playerToMove] += raise;
                newStacks[playerToMove] = 0;
                
                //std::cout << "All in bets after: "<< newBets[0] <<", " << newBets[1] <<std::endl;
                
                int newLastPlayer = GetLastPlayer(playerToMove);
                int nextPlayer = GetNextPlayer(newLastPlayer);
                
                if(nextPlayer != -1){
                    
                    //std::cout << "Playstate idk into new Playstate "<< newBets[0] <<", " << newBets[1] <<std::endl;
                    children.push_back(new PlayState(bettingRound, nextPlayer, newLastPlayer,actualRaise, playersInHand, newStacks, newBets, newHistory,playerCards, tableCards, newLastActions, newIsPlayerIn, true));
                    
                }
                else{
                    //otherwise go to chance
                    if(bettingRound != 4){
                        //std::cout << "Cahncessss from Playstate" << std::endl;
                        children.push_back(new ChanceState(bettingRound, GetActivePlayers(newIsPlayerIn), newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn));
                        
                    }
                    else{
                        //std::cout << "Terminal from Playstate 1" << std::endl;
                        children.push_back(new TerminalState(newStacks, newBets, newHistory,playerCards, tableCards, newLastActions, newIsPlayerIn));
                        
                    }
                    
                }
                
            }
            else{
                //all in possible but not re-open betting
                newHistory.push_back(ACTION::ALLIN);
                newLastActions[playerToMove] = ACTION::ALLIN;

                newBets[playerToMove] += raise;
                newStacks[playerToMove] = 0;
                
                //std::cout << "All in bets after: "<< newBets[0] <<", " << newBets[1] <<std::endl;

                int newLastPlayer = GetLastPlayer(playerToMove);
                int nextPlayer = GetNextPlayer(newLastPlayer);
                
                if(nextPlayer != -1){
                    
                    //std::cout << "Playstate idk all in?? into new Playstate "<< newBets[0] <<", " << newBets[1] <<std::endl;
                    children.push_back(new PlayState(bettingRound, nextPlayer, newLastPlayer, minRaise, playersInHand, newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn, isBettingOpen));
                }
                else{
                    
                    if(bettingRound!=4){
                        //std::cout << "Chance from Playstate pischki" << std::endl;
                        children.push_back(new ChanceState(bettingRound, GetActivePlayers(newIsPlayerIn), newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn));
                        
                    }
                    else{
                        //std::cout << "Terminal from Playstate 2" << std::endl;
                        children.push_back(new TerminalState(newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn));
                        
                    }
                    
                }
                
            }
            
        }
        
    }
        if(currentCall > bets[playerToMove]){
        //fold
        //std::cout << "fold!"<<std::endl;
        std::vector<ACTION> newHistory(history);
        std::vector<ACTION> newLastActions(lastActions);
        
        int newStacks[nofPlayers];
        int newBets[nofPlayers];
        //ACTION newLastActions[nofPlayers];
        bool newIsPlayerIn[nofPlayers];
        
        
        for(int l =0 ;l<nofPlayers;++l){
            newStacks[l] = stacks[l];
            newBets[l] = bets[l];
            //newLastActions[l] = lastActions[l];
            newIsPlayerIn[l] = isPlayerIn[l];
        }
        
        //std::cout << "Fold bets: "<< newBets[0] <<", " << newBets[1] <<std::endl;
        
        newHistory.push_back(ACTION::FOLD);
        newLastActions[playerToMove] = ACTION::FOLD;
        newIsPlayerIn[playerToMove] = false;
        
        int nextPlayer = GetNextPlayer();
        
        if(GetActivePlayers(newIsPlayerIn) == 1){
            //std::cout << "Terminal from Playstate 3 with get next player: " << newIsPlayerIn[0]<<","<<newIsPlayerIn[1]<<std::endl;
            children.push_back(new TerminalState(newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn));
            
        }
        else if(nextPlayer != -1){
            //std::cout << "Playstate idk 50:50 into new Playstate "<< newBets[0] <<", " << newBets[1] <<std::endl;
            children.push_back(new PlayState(bettingRound, nextPlayer, lastPlayer, minRaise, playersInHand, newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn, isBettingOpen));
            
        }
        else{
            //here the betting round is over, there is more than 1 player left
            if(bettingRound != 4){
                //std::cout << "Chance from Playstate betting ungleich 4" << std::endl;
                children.push_back(new ChanceState(bettingRound, GetActivePlayers(newIsPlayerIn), newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn));
                
            }
            else{
                //std::cout << "Terminal from Playstate 4" << std::endl;
                children.push_back(new TerminalState(newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn));
                
            }
            
        }
        
    }
        if((currentCall - bets[playerToMove]) < stacks[playerToMove]){
        
        //std::cout << "whats this!"<<std::endl;
        std::vector<ACTION> newHistory(history);
        std::vector<ACTION> newLastActions(lastActions);
        
        int newStacks[nofPlayers];
        int newBets[nofPlayers];
        //ACTION newLastActions[nofPlayers];
        bool newIsPlayerIn[nofPlayers];
        
        
        for(int l =0 ;l<nofPlayers;++l){
            newStacks[l] = stacks[l];
            newBets[l] = bets[l];
            //newLastActions[l] = lastActions[l];
            newIsPlayerIn[l] = isPlayerIn[l];
        }
        
        //std::cout << "Whatsthis bets before "<< bets[0] <<", " << bets[1] <<std::endl;
        
        newHistory.push_back(ACTION::CALL);
        newLastActions[playerToMove] = ACTION::CALL;
        
        newBets[playerToMove] += currentCall - bets[playerToMove];
        newStacks[playerToMove] -= currentCall - bets[playerToMove];
        
        //std::cout << "Whatsthis bets after "<< newBets[0] <<", " << newBets[1] <<std::endl;
        
        int nextPlayer = GetNextPlayer();
        
        if(nextPlayer != -1){
            
            //std::cout << "Whatsthis bets into new Playstate "<< newBets[0] <<", " << newBets[1] <<std::endl;
            children.push_back(new PlayState(bettingRound, nextPlayer, lastPlayer, minRaise, playersInHand, newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn, isBettingOpen));
            
        }
        else{
            
            //all players have moved
            if(bettingRound < 4){
                //some cards are still missing, chance
                children.push_back(new ChanceState(bettingRound, GetActivePlayers(newIsPlayerIn), newStacks, newBets, newHistory, playerCards, tableCards, newLastActions, newIsPlayerIn));
                
            }
            else if(bettingRound == 4){
                // terminal, all cards are already dealt
                //std::cout << "Terminal from Playstate 5" << std::endl;
                children.push_back(new TerminalState(newStacks, newBets, newHistory, playerCards, tableCards, lastActions, isPlayerIn));
                
            }
            
        }
        
    }
        
    //}
    int all_money = 0;
    for(int l =0;l<nofPlayers;++l){
        //std::cout <<"Stacks: "<<stacks[l]<<" Bets: "<<bets[l]<<std::endl;
        all_money += stacks[l]+bets[l];
    }
    if(all_money != buyIn*nofPlayers){
        std::cout <<"Impossible chip counts"<< std::endl;
        return;
    }
    
}


int PlayState::GetValidActionsCount(){
    
    if(actionCount != -1)
        return actionCount;
    
    if(children.size() != 0)
        actionCount = children.size();
    else
        actionCount = GetValidActions().size();
    
    return actionCount;
}

std::vector<ACTION> PlayState::GetValidActions(){
    
    std::vector<ACTION> validActions;
    
    int pot = 0;
    for(int l =0;l<nofPlayers;++l){
        pot += bets[l];
    }
    int currentCall = *std::max_element(bets, bets+nofPlayers);
    //std::cout<< "GetValidActions: Bets are: " << bets[0] << ", "<<bets[1] <<" currentCall: " << currentCall <<std::endl;
    
    if(playersInHand == 0){
        
        std::cout << "There must always be >= one player in hand" <<std::endl;
        return validActions;
    }
    if(playersInHand == 1)
        return validActions; //no valid actions
    
    //raises
    if(isBettingOpen){
        
        int raise;
        for(int i = 0;i<3;++i){
            
            raise = int(raises[i]*pot);
            int actualRaise = raise - (currentCall - bets[playerToMove]);
            
            if ((actualRaise < minRaise) || (raise >= stacks[playerToMove]))
                continue;

            // valid raise, if stack is equal it would be an all in
            if (i == 0)
                validActions.push_back(ACTION::RAISE1);
            else if (i == 1)
                validActions.push_back(ACTION::RAISE2);
            else if (i == 2)
                validActions.push_back(ACTION::RAISE3);
            
        }
        
        raise = stacks[playerToMove];
        //all-in
        if(raise > 0)
            validActions.push_back(ACTION::ALLIN);
        
    }
    if(currentCall > bets[playerToMove])
        validActions.push_back(ACTION::FOLD);
    
    if((currentCall - bets[playerToMove]) < stacks[playerToMove])
        validActions.push_back(ACTION::CALL);
    
    return validActions;
    
}

bool PlayState::IsPlayerTurn(int player){
    
    return playerToMove==player;
    
}

bool PlayState::IsPlayerInHand(int player){
    
    return isPlayerIn[player];
    
}

Infoset* PlayState::GetInfoset(){

    
    if(infosetStringGenerated == false){
        std::string historyString;// = "";//+history;
        
        for(ACTION acti : history){
            historyString += MapAction[acti];
        }
        
        int tableCardsSize = tableCards.size();
        uint8_t cardarray[tableCardsSize+2];
        
        cardarray[0]=playerCards[0][0];
        cardarray[1]=playerCards[0][1];
        //cardarray[0]=playerCards[playerToMove][0];
        //cardarray[1]=playerCards[playerToMove][1];
        
        for(int i = 0;i<tableCardsSize;++i){
            cardarray[2+i] = tableCards.at(i);
        }
        
        std::string cardString = "";
        if (tableCardsSize == 0)
        {
            
            unsigned long long index = hand_index_last(&indexer_2, cardarray);
            //std::cout <<"Index Preflop: "<<index<<std::endl;
            cardString += "P" + std::to_string(index);;
        }
        else if (tableCardsSize == 3)
        {
            long index = EMDTable::flopIndices[hand_index_last(&indexer_2_3, cardarray)];
            //std::cout <<"Index Flop: "<<index<<std::endl;
            cardString += "F" + std::to_string(index);
        }
        else if (tableCardsSize == 4)
        {
            //std::cout << "fucin index dawg " << hand_index_last(&indexer_2_4, cardarray) <<std::endl;
            long index = EMDTable::turnIndices[hand_index_last(&indexer_2_4, cardarray)];
            //std::cout <<"Index Turn: "<<index<<std::endl;
            cardString += "T" + std::to_string(index);
        }
        else
        {
            long index = OCHSTable::riverIndices[hand_index_last(&indexer_2_5, cardarray)];
            //std::cout <<"Index River: "<<index<<std::endl;
            cardString += "R" + std::to_string(index);
        }
        infosetString = historyString + cardString;
        infosetStringGenerated = true;
        
    }
    
//    Global.nodeMap.TryGetValue(infosetString, out Infoset infoset);
    //std::cout << "Infoset String is: " << infosetString << std::endl;
    std::map<std::string,Infoset*>::iterator mit = nodeMap.find(infosetString);
    if(mit != nodeMap.end()){
        //std::cout << "Already have this mf: " << GetValidActionsCount() << std::endl;
        return mit->second;
        //return infoset;
    }
    /*
    Infoset* infoset = nodeMap[infosetString];
    if (infoset != nullptr)
    {
        return infoset;
    }*/
    else
    {
        //std::cout << "Had to create this mf: " <<  GetValidActionsCount() << std::endl;
        Infoset* infoset = new Infoset(GetValidActionsCount());
//        Infoset infosetRet = Global.nodeMap.GetOrAdd(infosetString, infoset);
        nodeMap[infosetString] = infoset;
        return infoset;
    }
}


Infoset* PlayState::GetInfosetRealTime(){
    
    if(infosetStringGenerated == false){
        std::string historyString;// = "";//+history;
        
        for(ACTION acti : history){
            historyString += MapAction[acti];
        }
        
        int tableCardsSize = tableCards.size();
        uint8_t cardarray[tableCardsSize+2];
        
        //cardarray[0]=tempPlayerCards[playerToMove][0];
        //cardarray[1]=tempPlayerCards[playerToMove][1];
        //cardarray[0]=playerCards[playerToMove][0];
        //cardarray[1]=playerCards[playerToMove][1];
        cardarray[0]=playerCards[0][0];
        cardarray[1]=playerCards[0][1];
        
        for(int i = 0;i<tableCardsSize;++i){
            cardarray[2+i] = tableCards.at(i);
        }
        
        std::string cardString = "S";
        //change to no abstraction! (still lossless applies???)
        if (tableCardsSize == 0)
        {
            
            unsigned long long index = hand_index_last(&indexer_2, cardarray);
            //std::cout <<"Index Preflop: "<<index<<std::endl;
            cardString += "P" + std::to_string(index);;
        }
        else if (tableCardsSize == 3)
        {
            long index = hand_index_last(&indexer_2_3, cardarray);
            //std::cout <<"Index Flop: "<<index<<std::endl;
            cardString += "F" + std::to_string(index);
        }
        else if (tableCardsSize == 4)
        {
            //std::cout << "fucin index dawg " << hand_index_last(&indexer_2_4, cardarray) <<std::endl;
            long index = hand_index_last(&indexer_2_4, cardarray);
            //std::cout <<"Index Turn: "<<index<<std::endl;
            cardString += "T" + std::to_string(index);
        }
        else
        {
            long index = hand_index_last(&indexer_2_5, cardarray);
            //std::cout <<"Index River: "<<index<<std::endl;
            cardString += "R" + std::to_string(index);
        }
        infosetString = historyString + cardString;
        infosetStringGenerated = true;
        
    }
    
//    Global.nodeMap.TryGetValue(infosetString, out Infoset infoset);
    //std::cout << "Infoset String is: " << infosetString << std::endl;
    std::map<std::string,Infoset*>::iterator mit = nodeMap.find(infosetString);
    if(mit != nodeMap.end()){
        //std::cout << "Already have this mf: " << GetValidActionsCount() << std::endl;
        return mit->second;
        //return infoset;
    }
    else
    {
        //std::cout << "Had to create this mf: " <<  GetValidActionsCount() << std::endl;
        Infoset* infoset = new Infoset(GetValidActionsCount());
//        Infoset infosetRet = Global.nodeMap.GetOrAdd(infosetString, infoset);
        nodeMap[infosetString] = infoset;
        return infoset;
    }
}


Infoset* PlayState::GetInfosetSecondary(){
    if(infosetStringGenerated==false){
        std::string historyString = "";//+history;
        
        for(ACTION acti : history){
            historyString += MapAction[acti];
        }
        
        int tableCardsSize = tableCards.size();
        uint8_t cardarray[tableCardsSize+2];
        
        cardarray[0]=playerCards[playerToMove][0];
        cardarray[1]=playerCards[playerToMove][1];
        
        for(int i = 0;i<tableCardsSize;++i){
            cardarray[2+i] = tableCards.at(i);
        }
        
        std::string cardString = "";
        if (tableCardsSize == 0)
        {
            
            unsigned long long index = hand_index_last(&indexer_2, cardarray);
            
            cardString += "Preflop" + std::to_string(index);
        }
        else if (tableCardsSize == 3)
        { //load flopindices etc again for trainer and delete the OCHS and EMDTable
            long index = EMDTable::flopIndices[hand_index_last(&indexer_2_3, cardarray)];
            cardString += "Flop" + std::to_string(index);
        }
        else if (tableCardsSize == 4)
        {
            long index = EMDTable::turnIndices[hand_index_last(&indexer_2_4, cardarray)];
            cardString += "Turn" + std::to_string(index);
        }
        else
        {
            long index = OCHSTable::riverIndices[hand_index_last(&indexer_2_5, cardarray)];
            cardString += "River" + std::to_string(index);
        }
        infosetString = historyString + cardString;
    }
    //std::cout << "Infoset String is: " << infosetString << std::endl;
//    Global.nodeMap.TryGetValue(infosetString, out Infoset infoset);
    std::map<std::string,Infoset*>::iterator mit = nodeMap.find(infosetString);
    if(mit != nodeMap.end()){
        //std::cout << "Already have this mf: " << GetValidActionsCount() << std::endl;
        return mit->second;
        //return infoset;
    }
    /*
    Infoset* infoset = nodeMap[infosetString];
    if (infoset != nullptr)
    {
        return infoset;
    }*/
    else
    {
        //std::cout << "Had to create this mf: " <<  GetValidActionsCount() << std::endl;
        Infoset* infoset = new Infoset(GetValidActionsCount());
//        Infoset infosetRet = Global.nodeMap.GetOrAdd(infosetString, infoset);
        nodeMap[infosetString] = infoset;
        return infoset;
    }
}

std::vector<ACTION> TerminalState::GetValidActions(){return std::vector<ACTION>(0);}
std::vector<ACTION> ChanceState::GetValidActions(){return std::vector<ACTION>(0);}
std::vector<ACTION> State::GetValidActions(){return std::vector<ACTION>(0);}
