//
//  KmeansAlg.hpp
//  PokerBot copy
//
//  Created by Avraam Chatzimichailidis on 27.10.20.
//

#ifndef KmeansAlg_hpp
#define KmeansAlg_hpp

#include <stdio.h>
#include <vector>

class Kmeans{
public:
    Kmeans();
    void ClusterEMD(int* clusterIndices, float **data, int k, int nofRuns, const int rows_data, const int cols_data, int* _bestCenters); //almost done
    void ClusterL2(int* clusterIndices, float **data, int k, int nofRuns, const int rows_data, const int cols_data, int* _bestCenters); //also almost done
    static double AddDouble(double *location1, double value); //done
private:
    void CalculateNewCenters(float **data, int* bestCenters, int k, float **centers,const int rows_data, const int cols_data); //done
    void CalculateClusterDistancesL2(float **distances, float **clusterCenters, const int rows_clusterCenters, const int cols_clusterCenters); //later
    void CalculateClusterDistancesEMD(float **distances, float **clusterCenters,const int rows_clusterCenters, const int cols_clusterCenters); //done
    void GetUniqueRandomNumbers(float **data, int nofSamples, float **dataTemp, const int rows_data,const int cols_data);
    void FindStartingCentersL2(float **data, int k, float **centers, const int rows_data, const int cols_data); //done
    void FindStartingCentersEMD(float **data, int k, float **centers, const int rows_data, const int cols_data); //done
    static void SquareArray(float *a, int len_a); //done
    void CopyArray(float **dataSource, float **dataDestination, int indexSource, int indexDestination, const int cols_dataSource); //done
    float GetEarthMoverDistance(float **data, float **centers, int index1, int index2, const int cols_data); //done
    double GetL2DistanceSquared(float **data, float **centers, int index1, int index2, int col_len); //done
    
};

#endif /* KmeansAlg_hpp */
