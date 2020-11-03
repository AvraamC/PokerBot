//
//  Utils.hpp
//  PokerBot copy
//
//  Created by Maki Hatz on 29.10.20.
//

#ifndef Utils_hpp
#define Utils_hpp

#include <stdio.h>

class Utils{
public:
    int SampleDistribution(float *probabilities, int k);
    int SampleDistribution(double *probabilities, int k);
    int SampleNext(int minInclusve, int maxInclusive);
    void SaveToFile(float **data, char *filename);
    float** LoadFromFile(char *filename);
};

#endif /* Utils_hpp */
