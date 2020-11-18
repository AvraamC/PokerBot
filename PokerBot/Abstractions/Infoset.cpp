//
//  Infoset.cpp
//  PokerBot copy
//
//  Created by Maki Hatz on 15.11.20.
//

#include "Infoset.hpp"
#include <math.h>

Infoset::Infoset(){};

Infoset::Infoset(int actions){
    
    if (actions != 0){
        // chance node
        regret = new float[actions];
        actionCounter = new float[actions];
    }
    
};

float* Infoset::CalculateStrategy(int len_regret){
    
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
    
float* Infoset::GetFinalStrategy(int len_regret){
    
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
