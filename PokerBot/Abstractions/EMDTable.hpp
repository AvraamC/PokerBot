//
//  EMDTable.hpp
//  PokerBot copy
//
//  Created by Avraam Chatzimichailidis on 08.11.20.
//

#ifndef EMDTable_hpp
#define EMDTable_hpp

#include "KmeansAlg.hpp"
#include <stdio.h>
#include <string>

class EMDTable{
public:
    static int *flopIndices;// = nullptr;
    static int *turnIndices;// = nullptr;
    
    float **histogramsFlop = nullptr;
    float **histogramsTurn = nullptr;
    
    std::string filenameEMDTurnTable;
    std::string filenameEMDFlopTable;
    std::string filenameEMDFlopHistogram;
    std::string filenameEMDTurnHistogram;
private:
    Kmeans kmeans;
public:
    EMDTable();
private:
    void GenerateTurnHistograms();
    void GenerateFlopHistograms();
    void ClusterTurn();
    void ClusterFlop();
    void SaveToFile();
    void LoadFromFile();
};

#endif /* EMDTable_hpp */
