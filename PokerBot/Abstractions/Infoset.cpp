//
//  Infoset.cpp
//  PokerBot copy
//
//  Created by Avraam Chatzimichailidis on 15.11.20.
//

#include "Infoset.hpp"
#include <math.h>
#include <iostream>

Infoset::Infoset(){};

Infoset::Infoset(int actions){
    
    this->len_regret = actions;
    if (actions != 0){
        // chance node
        // value-initialised: a fresh infoset must start at zero regret, and
        // plain new float[n] leaves the contents indeterminate
        regret = new float[actions]();
        actionCounter = new float[actions]();
    }
    
};

float* Infoset::CalculateStrategy(){
    
    if(len_regret==-1){
        std::cout <<"error during Infoset len_regret==-1"<<std::endl;
    }
    
    float sum = 0;
    float* moveProbs = new float[len_regret];
    for (int a = 0; a < len_regret; ++a){
        sum += fmax(0, float(regret[a]));
        }
    for (int a = 0; a < len_regret; ++a){
        if (sum > 0){
            moveProbs[a] = fmax(0, float(regret[a])) / sum;
        }
        else{
            moveProbs[a] = 1.0f / len_regret;
        }
    
    }
    return moveProbs; //check this and maybe delete afterwards
};

float* Infoset::CalculateBiasedStrategy(int strategy){
    
    if(len_regret==-1){
        std::cout <<"error during Infoset len_regret==-1"<<std::endl;
    }
    
    INFOACTION strategyBias;
    if(strategy==1){
        strategyBias = INFOACTION::FOLD;
    }
    else if (strategy==2){
        strategyBias = INFOACTION::CALL;
    }
    else if (strategy==3){
        strategyBias = INFOACTION::RAISE;
    }
    
    float regrettmp[infoAll.size()];
    int tmpind = 0;
    for (auto elem : infoAll){
        if(elem.first==strategyBias){
            regrettmp[tmpind] = 5*elem.second.first;
        }
        else{
            regrettmp[tmpind] = elem.second.first;
        }
        tmpind++;
    }
    
    float sum = 0;
    float* moveProbs = new float[infoAll.size()];
    for (int a = 0; a < infoAll.size();++a){
        sum += fmax(0, float(regrettmp[a]));
        }
    for (int a = 0; a < infoAll.size(); ++a){
        if (sum > 0){
            moveProbs[a] = fmax(0, float(regrettmp[a])) / sum;
        }
        else{
            moveProbs[a] = 1.0f / len_regret;
        }
    
    }
    return moveProbs; //check this and maybe delete afterwards
};
    
float* Infoset::GetFinalStrategy(){
    
    if(len_regret==-1){
        std::cout <<"error during Infoset len_regret==-1"<<std::endl;
    }
    
    float sum = 0;
    float* moveProbs = new float[len_regret];
    for (int a = 0; a < len_regret; ++a)
    {
        sum += actionCounter[a];
    }
    for (int a = 0; a < len_regret; ++a)
    {
        if (sum > 0)
        {
            moveProbs[a] = actionCounter[a] / sum;
        }
        else
        {
            moveProbs[a] = 1.0f / len_regret;
        }
    }
    return moveProbs;
};
