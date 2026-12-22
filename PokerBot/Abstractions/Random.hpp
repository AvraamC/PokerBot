//
//  Random.hpp
//  PokerBot copy
//
//  Created by Avraam Chatzimichailidis on 04.11.20.
//

#ifndef Random_hpp
#define Random_hpp

#include <stdio.h>
#include <random>

class RandomGen{
private:
    //std::random_device rd;     // only used once to initialise (seed) engine
     //SEED
    std::mt19937 rng{30};
public:
    static RandomGen &shared_instance() {static RandomGen randobj; return randobj;}
    int Next(int minValueInclusive,int maxValueExclusive);
    double NextDouble();
    float NextFloat();
private:
    RandomGen();
    
};

#endif /* Random_hpp */
