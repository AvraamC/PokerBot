//
//  Infoset.cpp
//  PokerBot copy
//
//  Created by Maki Hatz on 15.11.20.
//

#include "Infoset.hpp"
#include <math.h>
#include <iostream>

Infoset::Infoset(){};

Infoset::Infoset(int actions){
    
    this->len_regret = actions;
    if (actions != 0){
        // chance node
        regret = new float[actions];
        actionCounter = new float[actions];
    }
    
};

float* Infoset::CalculateStrategy(){
    
    if(len_regret==-1){
        std::cout <<"error during Infoset len_regret==-1"<<std::endl;
    }
    
    float sum = 0;
    float* moveProbs = new float[len_regret];
    for (int a = 0; a < len_regret; ++a){
        sum += fmax(0, regret[a]);
        }
    for (int a = 0; a < len_regret; ++a){
        if (sum > 0){
            moveProbs[a] = fmax(0, regret[a]) / sum;
        }
        else{
            moveProbs[a] = 1.0f / len_regret;
        }
    
    }
    return moveProbs;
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
