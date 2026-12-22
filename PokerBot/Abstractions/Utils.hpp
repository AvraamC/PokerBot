//
//  Utils.hpp
//  PokerBot copy
//
//  Created by Avraam Chatzimichailidis on 29.10.20.
//

#ifndef Utils_hpp
#define Utils_hpp

#include <stdio.h>
#include <vector>

class Utils{
public:
    int SampleDistribution(std::vector<float> probabilities);
    int SampleDistribution(float *probabilities, int k);
    int SampleDistribution(double *probabilities, int k);
    void SaveToFile(float **data, char *filename);
    float** LoadFromFile(char *filename);
};

#endif /* Utils_hpp */
