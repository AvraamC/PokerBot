//
//  OCHS.hpp
//  PokerBot
//
//  Created by Avraam Chatzimichailidis on 26.10.20.
//

#ifndef OCHS_hpp
#define OCHS_hpp

#include <stdio.h>
#include <iostream>
#include <random>
#include "GlobalsAbs.hpp"
#include "KmeansAlg.hpp"


class OCHSTable
{
public:
    //const int local_preflopHistogramSize;
    int *preflopIndices;
    static int *riverIndices;
    float **histogramsPreflop;//[169][100];
    float **histogramsRiver;//[1][1];
    const std::string filenameOppClusters;
    const std::string filenameRiverClusters;
    const std::string filenameRiverHistograms;
private:
    Kmeans kmeans;
public:
    OCHSTable();

private:
  // Disallow creating an instance of this object
    //
    void CalculateOCHSOpponentClusters();
    void ClusterPreflopHands();
    void ClusterRiver();
    void GenerateRiverHistograms();
    void SaveToFile();//float **savearray, int rows, int cols, const char filename[]);
    void LoadFromFile();//float **loadarray, const char filename[]);
};


#endif /* OCHS_hpp */
