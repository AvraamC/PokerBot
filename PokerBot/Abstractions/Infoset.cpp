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
        regret = new int[actions];
        //actionCounter = new float[actions];
        actionCounter = new int[actions];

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
