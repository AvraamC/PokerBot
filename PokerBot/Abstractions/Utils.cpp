//
//  Utils.cpp
//  PokerBot copy
//
//  Created by Avraam Chatzimichailidis on 29.10.20.
//

#include "Utils.hpp"
#include "GlobalsAbs.hpp"
#include "Random.hpp"
#include <fstream>

int Utils::SampleDistribution(std::vector<float> probabilities){
    //std::mt19937 rng;
    double rand = RandomGen::shared_instance().NextDouble();
    double sum = 0.0;
    
    for(int i = 0;i<probabilities.size();++i){
        sum += probabilities[i];
        if(sum>=rand)
            return i;
    }
    return probabilities.size()-1;
}

int Utils::SampleDistribution(float *probabilities, int k){
    //std::mt19937 rng;
    double rand = RandomGen::shared_instance().NextDouble();
    double sum = 0.0;
    
    for(int i = 0;i<k;++i){
        sum += probabilities[i];
        if(sum>=rand)
            return i;
    }
    return k-1;
}


int Utils::SampleDistribution(double *probabilities, int k){
    //std::mt19937 rng;
    double rand = RandomGen::shared_instance().NextDouble();
    double sum = 0.0;
    
    for(int i = 0;i<k;++i){
        sum += probabilities[i];
        if(sum>=rand)
            return i;
    }
    return k-1;
}

void Utils::SaveToFile(float **data, char *filename){
    
    const int rows = std::extent<decltype(data), 0>::value;
    const int cols = std::extent<decltype(data), 1>::value;
    
    std::fstream myfile;
    myfile.open(filename,std::fstream::out);

    for (int i=0; i< rows;i++) //This variable is for each row below the x
    {
        for (int j=0; j<cols;j++)
        {
            myfile << data[i][j] << "\t";
        }
        myfile<<std::endl;
    }
    myfile.close();
}

float** Utils::LoadFromFile(char *filename){
    std::ifstream in;
    in.open(filename,std::fstream::in);
    
    float** loadarray;

    int i = 0, j = 0;
    while (!in.eof()) {
        char next = in.get();
        if (next != '\n')
            loadarray[i][j++] = next;
        else {
            j = 0;
            i++;
        }
    }
    return loadarray;
}
