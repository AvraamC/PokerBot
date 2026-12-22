//
//  Random.cpp
//  PokerBot copy
//
//  Created by Avraam Chatzimichailidis on 04.11.20.
//

//#include <random>
#include "Random.hpp"

RandomGen::RandomGen(){
    
}

int RandomGen::Next(int min_inc,int max_exc){
    std::uniform_int_distribution<int> uni(min_inc,max_exc-1);
    return uni(rng);
}

double RandomGen::NextDouble(){
    std::uniform_real_distribution<double> uni(0,1);
    return uni(rng);
}

float RandomGen::NextFloat(){
    std::uniform_real_distribution<float> uni(0,1);
    return uni(rng);
}
