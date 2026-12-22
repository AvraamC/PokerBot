//
//  Trainer.cpp
//  PokerBot copy
//
//  Created by Avraam Chatzimichailidis on 15.11.20.
//

#include "Trainer.hpp"
#include <iostream>
#include <algorithm>
#include "Infoset.hpp"
#include "Deck.hpp"
#include "Utils.hpp"


Trainer::Trainer(int threadIndex){
    
    //Deck::shared_instance().newInit(); //implement (if needed)
    rootState = new ChanceState();
    this -> threadIndex = threadIndex;
};

void Trainer::ResetGame(){
    delete rootState;
    rootState = new ChanceState();
}

void Trainer::UpdateStrategy(State& gs, int traverser){
    Utils util;
    
    if (gs.BettingRound() > 1 || (gs.whichState() == 2) || !gs.IsPlayerInHand(traverser))
    {
        return;
    }
    else if (gs.whichState() == 1)
    {
        // Recurse into the child object. "gs = *gs.DoRandomAction()" slices the
        // PlayState down to its State base and leaves gs a ChanceState, so this
        // branch re-entered itself until bettingRound ran out and the
        // actionCounter++ below was never reached at all.
        UpdateStrategy(*gs.DoRandomAction(), traverser);
    }
    else if (gs.IsPlayerTurn(traverser))
    {
        Infoset* infoset = gs.GetInfoset();
        float* sigma = infoset->CalculateStrategy(); //change 3 to len_sigma
        int randomIndex = util.SampleDistribution(sigma,infoset->len_regret); //change 3 to len_sigma
        delete []sigma;
        gs.CreateChildren();

        if(randomIndex < 0 || randomIndex >= int(gs.children.size()))
            return; // infoset width and child count disagree, nothing sensible to do

        infoset->actionCounter[randomIndex]++;

        UpdateStrategy(*gs.children.at(randomIndex), traverser);
    }
    else{
        gs.CreateChildren();
        for(State* state : gs.children){
            UpdateStrategy(*state, traverser);
            }
    }
}

void Trainer::UpdateStrategy(int traverser){
    
    ResetGame();
    if(rootState->bettingRound > 0){
        std::cout << "DAFUQ" << std::endl;
        return;
        //throw std::exception("DAFUQ");
    }
    UpdateStrategy(*rootState, traverser);
}

float Trainer::TraverseMCCFRPruned(int traverser){
    
    ResetGame();
    return TraverseMCCFRPruned(*rootState, traverser);
}


float Trainer::TraverseMCCFR(int traverser, int iteration){
    
    ResetGame();
    return TraverseMCCFR(*rootState, traverser, iteration);
}


float Trainer::TraverseMCCFRPruned(State& gs, int traverser){
    Utils util;
    
    if (gs.whichState() == 2){
        return gs.GetReward(traverser);
        }
        else if (!gs.IsPlayerInHand(traverser)) // we cant get the reward because this function is not implemented
        {
            return -gs.bets[traverser]; // correct?
        }
        else if (gs.whichState() == 1)
        {
            // sample a from chance. The return value has to be used: recursing on gs
            // itself just re-enters this branch on the same ChanceState forever.
            return TraverseMCCFRPruned(*gs.DoRandomAction(), traverser);
        }
        else if (gs.IsPlayerTurn(traverser))
        {
            // according to supp. mat. page 3, we do full MCCFR on the last betting round, otherwise skip low regret
            if (gs.bettingRound != 4)
            {
                //Infoset of player i that corresponds to h
                Infoset* infoset = gs.GetInfoset();
                float* sigma = infoset->CalculateStrategy(); //replace 3 with len_regrets
                float expectedVal = 0.0f;

                gs.CreateChildren();
                std::vector<float>* expectedValsChildren = new std::vector<float>;
                std::vector<bool>* explored = new std::vector<bool>;
                
                for (int i = 0; i < gs.children.size(); ++i)
                {
                    if (infoset->regret[i] > C)
                    {
                        expectedValsChildren->push_back(TraverseMCCFRPruned(*gs.children.at(i), traverser));
                        explored->push_back(true);
                        expectedVal += sigma[i] * expectedValsChildren->back();
                    }
                    else
                    {
                        explored->push_back(false);
                    }
                }
                
                for (int i = 0; i < gs.children.size(); ++i)
                {
                    if (explored->at(i))
                    {
                        infoset->regret[i] += expectedValsChildren->at(i) - expectedVal;
                        infoset->regret[i] = std::max(regretFloor, infoset->regret[i]);
                    }
                }
                delete []sigma;
                return expectedVal;
                
                
            }
            else
            {
                // do the same as in normal MCCFR
                //Infoset of player i that corresponds to h
                Infoset* infoset = gs.GetInfoset();
                float* sigma = infoset->CalculateStrategy(); //change to len_regret!!!
                float expectedVal = 0.0f;

                gs.CreateChildren();
                std::vector<float>* expectedValsChildren = new std::vector<float>();
                for (int i = 0; i < gs.children.size(); ++i)
                {
                    expectedValsChildren->push_back(TraverseMCCFRPruned(*gs.children.at(i), traverser));
                    expectedVal += sigma[i] * expectedValsChildren->back();
                }
                for (int i = 0; i < gs.children.size(); ++i)
                {
                    infoset->regret[i] += expectedValsChildren->at(i) - expectedVal;
                    infoset->regret[i] = std::max(regretFloor, infoset->regret[i]);
                }
                delete []sigma;
                return expectedVal;
            }
        }
        else
        {
            Infoset* infoset = gs.GetInfoset();
            float* sigma = infoset->CalculateStrategy(); //specify length

            int randomIndex = util.SampleDistribution(sigma,infoset->len_regret); //specify length
            gs.CreateChildren();
            
            delete []sigma;
            return TraverseMCCFRPruned(*gs.children.at(randomIndex), traverser);
        }
}

void Trainer::PlayOneGame(){
    Utils util;
    
    ResetGame();
    State* gs = rootState;
    bool first = true;
    
    while (!(gs->whichState() == 2))
    {
        if (gs->whichState() == 1)
        {
            // sample a from chance
            gs = gs->DoRandomAction();

            //Console.WriteLine();

            if(first)
            {
                //std::cout << "Full Game: Player Cards: ";//Console.Write("Player Cards: ");
                for (int i = 0; i < nofPlayers; ++i)
                {
                    std::vector<int> playerCards;// = new std::vector<int>;
                    playerCards.push_back(gs->playerCards[i][0]);
                    playerCards.push_back(gs->playerCards[i][1]);
                    //std::cout << playerCards[0] << ","<<playerCards[1]<<" ";
                }
                first = false;
            }
            else
            {
                //if (gs->tableCards.size() != 0)
                    //std::cout<<"Table Cards: "<<std::endl;
                for (int i = 0; i < gs->tableCards.size(); ++i)
                {
                    //new Card(gs.tableCards[i]).PrintBeautifulString();
                    //std::cout << gs->tableCards.at(i)<<",";
                }
                //std::cout<< std::endl;
            }
        }
        else if(gs->whichState() == 0)
        {
            //Console.WriteLine();
            //std::cout << "Turn of Player : "<< gs->playerToMove << std::endl;//Console.Write("Player {0}'s turn : ", gs.playerToMove);
            Infoset* infoset = gs->GetInfoset();
            float* sigma = infoset->CalculateStrategy(); //len regret

            int randomIndex = util.SampleDistribution(sigma,infoset->len_regret); //len regret
            delete []sigma;
            gs->CreateChildren();
            gs = gs->children.at(randomIndex);
            //Console.Write(gs.history[gs.history.Count - 1]);
        }
    }
};


float Trainer::PlayOneGame_d(int mainPlayer, bool display){
    
    //std::cout << "Main Player is: "<<mainPlayer<<std::endl;
    Utils util;
    
    ResetGame();
    State* gs = rootState;
    bool first = true;
    
    while (!(gs->whichState() == 2))
    {
        if (gs->whichState() == 1)
        {
            // sample a from chance
            gs = gs->DoRandomAction();

            if (first)
            {
                //std::cout << "One Game: Player Cards: ";
                for (int i = 0; i < nofPlayers; ++i)
                {
                    //just return int that is cards and pass them no need for cards class
                    std::vector<int> playerCards;// = new std::vector<int>;
                    playerCards.push_back(gs->playerCards[i][0]);
                    playerCards.push_back(gs->playerCards[i][1]);
                    //std::cout << playerCards.at(0) << ","<<playerCards.at(1)<<" ";
                }
                first = false;
            }
            else
            {
                
            }
        }
        else if (gs->whichState() == 0)
        {
            
            //std::cout << "Turn of Player : "<< gs->playerToMove << std::endl;

            Infoset infoset;
            infoset = *gs->GetInfoset();
            /*if (mainPlayer == gs->playerToMove)
            {
                infoset = *gs->GetInfoset();
            }
            else
            {
                infoset = *gs->GetInfosetSecondary();
            }*/

            float* sigma = infoset.CalculateStrategy(); //len_regret missing

            int randomIndex = util.SampleDistribution(sigma,infoset.len_regret); //len_regret missing
            delete []sigma;
            gs->CreateChildren();
            gs = gs->children.at(randomIndex);

        }
    }

    return gs->GetReward(mainPlayer);
    
}

float Trainer::TraverseMCCFR(State& gs, int traverser, int iteration)
{
    Utils util;
    
    if (gs.whichState() == 2)
    {
        //std::cout<<"On the comeup Terminal"<<std::endl;
        return gs.GetReward(traverser);
    }
    else if (!gs.IsPlayerInHand(traverser)) // we cant get the reward because this function is not implemented
    {
        //std::cout<<"Return Bets"<<std::endl;
        return -gs.bets[traverser]; // correct?
    }
    else if (gs.whichState() == 1)
    {
        //std::cout<<"Random Action boyssss"<<std::endl;
        // sample a from chance
        return TraverseMCCFR(*gs.DoRandomAction(), traverser, iteration);
    }
    else if (gs.IsPlayerTurn(traverser))
    {
        //Infoset of player i that corresponds to h
        Infoset infoset = *gs.GetInfoset();
        float* sigma = infoset.CalculateStrategy(); //len_regret noch
        float expectedVal = 0.0f;

        gs.CreateChildren();
        std::vector<float> expectedValsChildren;
        for (int i = 0; i < gs.children.size(); ++i)
        {
            expectedValsChildren.push_back(TraverseMCCFR(*gs.children.at(i), traverser, iteration));
            expectedVal += sigma[i] * expectedValsChildren.back();
        }
        for (int i = 0; i < gs.children.size(); ++i)
        {
            infoset.regret[i] += expectedValsChildren.at(i) - expectedVal;
            infoset.regret[i] = std::max(regretFloor, infoset.regret[i]);
        }
        //std::cout<<"On the comeup"<<std::endl;
        delete []sigma;
        return expectedVal;
    }
    else
    {
        //std::cout<<"Gotta traverse soon"<<std::endl;
        //std::cout <<"Getting this Infoset!!!!!!!!!!!! " <<std::endl;
        Infoset infoset = *gs.GetInfoset();
        float* sigma = infoset.CalculateStrategy(); //len_regret

        int randomIndex = util.SampleDistribution(sigma,infoset.len_regret); //len_regret
        delete []sigma;
        //std::cout <<"Creating those children!!!!!!!!!!!! " <<std::endl;
        gs.CreateChildren();
        //std::cout <<"DONE with those children!!!!!!!!!!!! " <<std::endl;
        //std::cout <<"Switching it up!!" <<std::endl;
        //std::cout<<"please god"<<std::endl;
        //std::cout<<"Still traversing yo"<<std::endl;
        return TraverseMCCFR(*gs.children.at(randomIndex), traverser, iteration);
    }
}


void Trainer::DiscountInfosets(float d)
{
    for(auto& element : nodeMap)
    {
        Infoset* infoset = element.second;
        for (int i = 0; i < infoset->len_regret; ++i)
        {
            infoset->regret[i] *= d;
            infoset->actionCounter[i] *= d;
        }
    }
}



void Trainer::EnumerateActionSpace(State& gs)
{
    if (gs.whichState()==2)
    {
        //std::cout<<"replace all words with those symbols"<<std::endl;
        /*
        using (StreamWriter writer = File.AppendText("actionSpace.txt"))
        {
            string outstring = string.Join("", gs.history);
            outstring= outstring.Replace("RAISE1", "R0");
            outstring = outstring.Replace("RAISE2", "R1");
            outstring = outstring.Replace("RAISE3", "R2");
            outstring = outstring.Replace("ALLIN", "A");
            outstring = outstring.Replace("CALL", "C");
            outstring = outstring.Replace("CHECK", "C");
            outstring = outstring.Replace("FOLD", "F");
            writer.WriteLine(outstring);
        }
         */
    }
    else
    {
        gs.CreateChildren();

        for (int i = 0; i < gs.children.size(); ++i)
        {
            EnumerateActionSpace(*gs.children.at(i));
        }
    }
}

void Trainer::EnumerateActionSpace(){
    EnumerateActionSpace(*rootState);
}

void Trainer::PrintStatistics(long iterations){
    
    ResetGame();
    std::vector<PlayState*> gs = dynamic_cast<ChanceState*>(rootState)->GetFirstActionStates();
    std::cout << "Printing Statistics: "<<std::endl;
    int maxOutput = -1; // todo
    for(PlayState* ps : gs)
    {
        if (maxOutput < 0)
            break;
        
        maxOutput--;

        Infoset* infoset = ps->GetInfoset();

//        Hand hand = new Hand();
//        hand.Cards.Add(new Card(ps.playerCards[ps.playerToMove].Item1));
//        hand.Cards.Add(new Card(ps.playerCards[ps.playerToMove].Item2));
//        hand.PrintColoredCards("\n");
        std::vector<ACTION> actions = ps->GetValidActions();

        for (int j = 0; j < actions.size(); ++j)
        {
            if (actions[j] == ACTION::FOLD)
            {
                std::cout <<"FOLD: "<<std::endl;
            }
            if (actions[j] == ACTION::CALL)
            {
                std::cout <<"CALL: "<<std::endl;
            }
            if (actions[j] == ACTION::RAISE1)
            {
                std::cout <<raises[0] << "*POT "<<std::endl;
            }
            if (actions[j] == ACTION::RAISE2)
            {
                std::cout <<raises[1] << "*POT "<<std::endl;
            }
            if (actions[j] == ACTION::RAISE3)
            {
                std::cout <<raises[2] << "*POT "<<std::endl;
            }
            if (actions[j] == ACTION::ALLIN)
            {
                std::cout << "ALLIN: " <<std::endl;
            }
            std::cout <<"Regret: " << infoset->regret[j] << " "<<std::endl;
            std::cout <<"ActionCounter: " << infoset->actionCounter[j] << " "<<std::endl;
        }
        std::cout <<std::endl;
    }
    std::cout <<"Number of infosets: " << nodeMap.size()<<std::endl;
    std::cout <<"Number of training iterations: " << iterations<<std::endl;

    for(auto states : gs)
        delete states;
    gs.clear();
}
/*
void Trainer::ComputeNERec(State& gs){
    
    if gs is TerminalState:
        return;
    
    i = gs.infoset;
    
    if gs is ChanceState
        nash_equilibrium[i] =
    
}*/
