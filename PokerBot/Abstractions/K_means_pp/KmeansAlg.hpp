//
//  KmeansAlg.hpp
//  PokerBot copy
//
//  Created by Maki Hatz on 27.10.20.
//

#ifndef KmeansAlg_hpp
#define KmeansAlg_hpp

#include <stdio.h>
#include <vector>

class Kmeans{
public:
    Kmeans();
    int* ClusterEMD(float **data, int k, int nofRuns, int* _bestCenters); //almost done
    int* ClusterL2(float **data, int k, int nofRuns, int* _bestCenters); //also almost done
    static double AddDouble(double *location1, double value); //done
private:
    void CalculateNewCenters(float **data, int* bestCenters, int k, float **centers); //done
    void CalculateClusterDistancesL2(float **distances, float **clusterCenters); //later
    void CalculateClusterDistancesEMD(float **distances, float **clusterCenters); //done
    void GetUniqueRandomNumbers(float **data, int nofSamples, float **dataTemp);
    void FindStartingCentersL2(float **data, int k, float **centers); //done
    void FindStartingCentersEMD(float **data, int k, float **centers); //done
    static void SquareArray(float *a, int len_a); //done
    void CopyArray(float **dataSource, float **dataDestination, int indexSource, int indexDestination); //done
    float GetEarthMoverDistance(float **data, float **centers, int index1, int index2); //done
    double GetL2DistanceSquared(float **data, float **centers, int index1, int index2, int col_len); //done
    
};

#endif /* KmeansAlg_hpp */
