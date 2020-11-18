//
//  Trainer.cpp
//  PokerBot copy
//
//  Created by Maki Hatz on 15.11.20.
//

#include "Trainer.hpp"
#include <iostream>
#include "Infoset.hpp"

Trainer::Trainer(int threadIndex){
    
    Deck.Value = new Deck();
    rootState = new ChanceState();
    this -> threadIndex = threadIndex;
};

void Trainer::ResetGame(){
    
        rootState = new ChanceState();
}

void Trainer::UpdateStrategy(State& gs, int traverser){
    
    if (gs.BettingRound() > 1 || (gs.whichState() == 1) || !gs.IsPlayerInHand(traverser))
                {
                    return;
                }
    else if (gs.whichState() == 2)
                {
                    gs = gs.DoRandomAction();
                    UpdateStrategy(gs, traverser);
                }
                else if (gs.IsPlayerTurn(traverser))
                {
                    Infoset infoset = gs.GetInfoset();
                    float* sigma = infoset.CalculateStrategy();
                    int randomIndex = Util.SampleDistribution(sigma);
                    gs.CreateChildren();
                    gs = gs.children[randomIndex];
                    infoset.actionCounter[randomIndex]++;

                    UpdateStrategy(gs, traverser);
                }

    else{
        gs.CreateChildren();
        for(State& state : gs.children){
            UpdateStrategy(state, traverser);
            }
        }
}

void Trainer::UpdateStrategy(int traverser){
    
    ResetGame();
    if(rootState.bettingRound > 0){
        std::cout << "DAFUQ" << std::endl;
        return;
        //throw std::exception("DAFUQ");
    }
    UpdateStrategy(rootState, traverser);
}

float Trainer::TraverseMCCFRPruned(int traverser){
    
    ResetGame();
    return TraverseMCCFRPruned(rootState, traverser);
}


float Trainer::TraverseMCCFR(int traverser, int iteration){
    
    ResetGame();
    return TraverseMCCFRPruned(rootState, traverser, iteration);
}


float Trainer::TraverseMCCFRPruned(State& gs, int traverser){
    
    if (gs.whichState() == 1){
        return gs.GetReward(traverser);
        }
        else if (!gs.IsPlayerInHand(traverser)) // we cant get the reward because this function is not implemented
        {
            return -gs.bets[traverser]; // correct?
        }
        else if (gs.whichState() == 2)
        {
            // sample a from chance
            gs.DoRandomAction();
            return TraverseMCCFRPruned(gs, traverser);
        }
        else if (gs.IsPlayerTurn(traverser))
        {
            // according to supp. mat. page 3, we do full MCCFR on the last betting round, otherwise skip low regret
            if (gs.bettingRound != 4)
            {
                //Infoset of player i that corresponds to h
                Infoset infoset = gs.GetInfoset();
                float* sigma = infoset.CalculateStrategy();
                float expectedVal = 0.0f;

                gs.CreateChildren();
                std::vector<float>* expectedValsChildren = new std::vector<float>;
                std::vector<bool>* explored = new std::vector<bool>;
                
                for (int i = 0; i < gs.children.size(); ++i)
                {
                    if (infoset.regret[i] > C)
                    {
                        expectedValsChildren.Add(TraverseMCCFRPruned(gs.children[i], traverser));
                        explored.Add(true);
                        expectedVal += sigma[i] * expectedValsChildren.Last();
                    }
                    else
                    {
                        explored.Add(false);
                    }
                }
                
                for (int i = 0; i < gs.children.size(); ++i)
                {
                    if (explored[i])
                    {
                        infoset.regret[i] += expectedValsChildren[i] - expectedVal;
                        infoset.regret[i] = Math.Max(Global.regretFloor, infoset.regret[i]);
                    }
                }
                return expectedVal;
                
                
            }
            else
            {
                // do the same as in normal MCCFR
                //Infoset of player i that corresponds to h
                Infoset infoset = gs.GetInfoset();
                float* sigma = infoset.CalculateStrategy();
                float expectedVal = 0.0f;

                gs.CreateChildren();
                std::vector<float>* expectedValsChildren = new std::vector<float>();
                for (int i = 0; i < gs.children.size(); ++i)
                {
                    expectedValsChildren.Add(TraverseMCCFRPruned(gs.children[i], traverser));
                    expectedVal += sigma[i] * expectedValsChildren.Last();
                }
                for (int i = 0; i < gs.children.size(); ++i)
                {
                    infoset.regret[i] += expectedValsChildren[i] - expectedVal;
                    infoset.regret[i] = Math.Max(Global.regretFloor, infoset.regret[i]);
                }
                return expectedVal;
            }
        }
        else
        {
            Infoset infoset = gs.GetInfoset();
            float* sigma = infoset.CalculateStrategy();

            int randomIndex = Util.SampleDistribution(sigma);
            gs.CreateChildren();

            return TraverseMCCFRPruned(gs.children[randomIndex], traverser);
        }
}

void Trainer::PlayOneGame(){
    
    ResetGame();
    State gs = rootState;
    bool first = true;
    
    while (!(gs.whichState() == 1))
    {
        if (gs is ChanceState)
        {
            // sample a from chance
            gs = gs.DoRandomAction();

            //Console.WriteLine();

            if(first)
            {
                std::cout << "Player Cards: ";//Console.Write("Player Cards: ");
                for (int i = 0; i < Global.nofPlayers; ++i)
                {
                    std::vector<Card>* playerCards = new std::vector<Card>();
                    playerCards.Add(new Card(gs.playerCards[i].Item1));
                    playerCards.Add(new Card(gs.playerCards[i].Item2));
                    playerCards[0].PrintBeautifulString();
                    playerCards[1].PrintBeautifulString(" ");
                    std::cout << playerCards[0] << " "<<playerCards[1]<< std::endl;
                }
                first = false;
            }
            else
            {
                if (gs.tableCards.Count != 0)
                    Console.Write("Table Cards: ");
                for (int i = 0; i < gs.tableCards.Count; ++i)
                {
                    new Card(gs.tableCards[i]).PrintBeautifulString();
                }
            }
            else if (gs is PlayState)
            {
                //Console.WriteLine();
                std::cout << "Turn of Player : "<< gs.playerToMove << std::endl;//Console.Write("Player {0}'s turn : ", gs.playerToMove);
                Infoset infoset = gs.GetInfoset();
                float* sigma = infoset.CalculateStrategy();

                int randomIndex = Util.SampleDistribution(sigma);
                gs.CreateChildren();
                gs = gs.children[randomIndex];
                //Console.Write(gs.history[gs.history.Count - 1]);
            }
        }
        
    }
    
};

float Trainer::PlayOneGame_d(int mainPlayer, bool display){
    
    ResetGame();
    State gs = rootState;
    bool first = true;
    
    while (!(gs.whichState() == 1))
    {
        if (gs.whichState() == 2)
        {
            // sample a from chance
            gs = gs.DoRandomAction();

            if (first)
            {
                for (int i = 0; i < Global.nofPlayers; ++i)
                {
                    std::vector<Card>* playerCards = new std::vector<Card>();
                    playerCards.Add(new Card(gs.playerCards[i].Item1));
                    playerCards.Add(new Card(gs.playerCards[i].Item2));
                }
                first = false;
            }
            else
            {
                
            }
        }
        else if (gs.whichState() == 3)
        {

            Infoset infoset;
            if (mainPlayer == gs.playerToMove)
            {
                infoset = gs.GetInfoset();
            }
            else
            {
                infoset = gs.GetInfosetSecondary();
            }

            float* sigma = infoset.CalculateStrategy();

            int randomIndex = Util.SampleDistribution(sigma);
            gs.CreateChildren();
            gs = gs.children[randomIndex];

        }
    }

    return gs.GetReward(mainPlayer);
    
}

float Trainer::TraverseMCCFR(State& gs, int traverser, int iteration)
{
    if (gs.whichState() == 1)
    {
        return gs.GetReward(traverser);
    }
    else if (!gs.IsPlayerInHand(traverser)) // we cant get the reward because this function is not implemented
    {
        return -gs.bets[traverser]; // correct?
    }
    else if (gs.whichState() == 2)
    {
        // sample a from chance
        return TraverseMCCFR(gs.DoRandomAction(), traverser, iteration);
    }
    else if (gs.IsPlayerTurn(traverser))
    {
        //Infoset of player i that corresponds to h
        Infoset infoset = gs.GetInfoset();
        float* sigma = infoset.CalculateStrategy();
        float expectedVal = 0.0f;

        gs.CreateChildren();
        std::vector<float>* expectedValsChildren = new std::vector<float>();
        for (int i = 0; i < gs.children.size(); ++i)
        {
            expectedValsChildren.Add(TraverseMCCFR(gs.children[i], traverser, iteration));
            expectedVal += sigma[i] * expectedValsChildren.Last();
        }
        for (int i = 0; i < gs.children.size(); ++i)
        {
            infoset.regret[i] += expectedValsChildren[i] - expectedVal;
            infoset.regret[i] = Math.Max(Global.regretFloor, infoset.regret[i]);
        }
        return expectedVal;
    }
    else
    {
        Infoset infoset = gs.GetInfoset();
        float* sigma = infoset.CalculateStrategy();

        int randomIndex = Util.SampleDistribution(sigma);
        gs.CreateChildren();

        return TraverseMCCFR(gs.children[randomIndex], traverser, iteration);
    }
}


void Trainer::DiscountInfosets(float d)
{
    for(Infoset infoset : nodeMap.Values)
    {
        for (int i = 0; i < infoset.regret.Count(); ++i)
        {
            infoset.regret[i] *= d;
            infoset.actionCounter[i] *= d;
        }
    }
}
