//
//  KmeansAlg.cpp
//  PokerBot copy
//
//  Created by Avraam Chatzimichailidis on 27.10.20.
//

#include "KmeansAlg.hpp"
#include "Utils.hpp"
#include "Random.hpp"
#include <type_traits>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iostream> //only debug
#include <omp.h>

// k-means++ picks each new centre by sampling proportional to the squared distance from
// the nearest existing centre, rejecting indices that are already centres. If those
// distances all collapse to zero - which happens as soon as the sampled rows are
// identical to each other - the normalised probabilities are all zero, SampleDistribution
// falls through to "return k-1" and hands back the same index forever. The original
// rejection loop had no bound and simply hung. Cap the retries, then take any free index.
template <typename T>
static int PickUnusedIndex(Utils& util, T* probs, int maxSamples, const std::vector<int>& used){

    for(int attempt = 0; attempt < 100; ++attempt){
        int s = util.SampleDistribution(probs, maxSamples);
        if(std::find(used.begin(), used.end(), s) == used.end())
            return s;
    }
    for(int s = 0; s < maxSamples; ++s)
        if(std::find(used.begin(), used.end(), s) == used.end())
            return s;
    return maxSamples - 1; // caller asked for more centres than there are samples
}

// True if the row holds an actual histogram rather than all zeros.
static bool RowHasData(float **data, int row, const int cols){
    for(int c = 0; c < cols; ++c)
        if(data[row][c] != 0.f) return true;
    return false;
}


void Kmeans::ClusterEMD(int *recordCenters, float **data, int k, int nofRuns, const int rows, const int cols, int* _bestCenters=nullptr){
    // ...
    //const int rows = std::extent<decltype(data), 0>::value;
    //const int cols = std::extent<decltype(data), 1>::value;
    int *bestCenters = new int[rows];
    //int recordCenters[rows];
    
    for(int p=0;p<rows;++p){
        bestCenters[p]=0;
        recordCenters[p] = 0;
    }
    
    bool skipInit = false;
    if(_bestCenters != nullptr){
        skipInit=true;
        for(int z = 0;z < rows;z++){
            bestCenters[z] = _bestCenters[z];
            recordCenters[z] = _bestCenters[z];
        }
    }
    
    double recordDistance = __DBL_MAX__; //double.MaxValue
    
    float **centers = new float*[k];
    for(int row =0;row<k;++row)
        centers[row] = new float[cols];
    
    for(int run=0; run < nofRuns; ++run){
        std::cout << "Clustering run "<< run <<"/"<< nofRuns<< std::endl;
        //float centers[k][cols];
        
        
        for(int row = 0;row<k;++row){
            for(int col = 0;col<cols;++col){
                centers[row][col] = 0;
            }
        }
        
        
        double lastDistance = __DBL_MAX__;
        bool distanceChanged = true;
        
        if(!skipInit){
            bestCenters[rows];
            FindStartingCentersEMD(data, k,centers, rows, cols);
            std::cout << "Found starting centers!" << std::endl;
        }
        else{
            //float **centers = new float*[rows];
            
            //for(int row =0;row<rows;++row)
            //    centers[row] = new float[cols];
            
            CalculateNewCenters(data, bestCenters, k, centers,rows,cols);
            skipInit = false;
        };
        float **centerCenterDistances = new float*[k];
        for(int ini = 0;ini<k;++ini)
        centerCenterDistances[ini] = new float[k];
        
        while(distanceChanged){
            CalculateClusterDistancesEMD(centerCenterDistances, centers,k,cols);
            
            double totalDistance = 0;
            #pragma omp parallel for 
            for(int j=0;j<rows;++j){
                double distance = GetEarthMoverDistance(data, centers, j, bestCenters[j],cols);
                int bestIndex = bestCenters[j];
                
                for(int m = 0;m<k;m++){
                    if(centerCenterDistances[bestIndex][m]<2.f*distance && bestIndex != m){
                        //std::cout << "Im in!!" << std::endl;
                        double tempDistance = GetEarthMoverDistance(data, centers, j, m,cols);
                        if(tempDistance < distance){
                            distance = tempDistance;
                            bestIndex = m;
                        }
                    }
                }
                bestCenters[j] = bestIndex;
            }
            CalculateNewCenters(data, bestCenters, k, centers,rows,cols);
            totalDistance /= rows;
            distanceChanged = !(totalDistance == lastDistance);
            
            double diff = lastDistance - totalDistance;
            
            if(totalDistance < recordDistance){
                recordDistance = totalDistance;
                std::copy(bestCenters,bestCenters+rows,recordCenters);//copy bestCenters to recordCenters
                //recordCenters = bestCenters;
            }
            
            lastDistance = totalDistance;
            
        }
        for(int i = 0; i < k; ++i) {
                delete[] centerCenterDistances[i];
            }
            delete[] centerCenterDistances;
    }
    
    for(int i = 0; i < k; ++i) {
            delete[] centers[i];
        }
        delete[] centers;
    
};



void Kmeans::ClusterL2(int *recordCenters, float **data, int k, int nofRuns, const int rows, const int cols, int* _bestCenters=nullptr){
    // ...
    //const int rows = std::extent<decltype(data), 0>::value;
    //const int cols = std::extent<decltype(data), 1>::value;
    std::cout << "I live!!" << std::endl;
    int *bestCenters = new int[rows];
    //int recordCenters[rows];
    
    bool skipInit = false;
    if(_bestCenters != nullptr){
        skipInit=true;
        for(int z = 0;z < rows;z++){
            bestCenters[z] = _bestCenters[z];
            recordCenters[z] = _bestCenters[z];
        }
    }
    
    double recordDistance = __DBL_MAX__; //double.MaxValue
    
    for(int run=0; run < nofRuns; ++run){
        //float centers[k][cols];
        float **centers = new float*[k];
        for(int row =0;row<k;++row)
            centers[row] = new float[cols];
        
        double lastDistance = __DBL_MAX__;
        bool distanceChanged = true;
        
        if(!skipInit){
            bestCenters[rows];
            FindStartingCentersL2(data, k,centers, rows, cols);
        }
        else{
            //float **centers = new float*[rows];
            
            //for(int row =0;row<rows;++row)
            //    centers[row] = new float[cols];
            
            CalculateNewCenters(data, bestCenters, k, centers,rows,cols);
            skipInit = false;
        };
        float **centerCenterDistances = new float*[k];
        for(int ini = 0;ini<k;++ini)
        centerCenterDistances[ini] = new float[k];
        
        while(distanceChanged){
            CalculateClusterDistancesL2(centerCenterDistances, centers,k,cols);
            
            double totalDistance = 0;
            #pragma omp parallel for
            for(int j=0;j<rows;++j){
                double distance = GetL2DistanceSquared(data, centers, j, bestCenters[j],cols);
                int bestIndex = bestCenters[j];
                
                for(int m = 0;m<k;m++){
                    if(centerCenterDistances[bestIndex][m]<2.f*std::sqrt(distance) && bestIndex != m){
                        double tempDistance = GetL2DistanceSquared(data, centers, j, m,cols);
                        if(tempDistance < distance){
                            distance = tempDistance;
                            bestIndex = m;
                        }
                    }
                }
                bestCenters[j] = bestIndex;
            }
            
            
            CalculateNewCenters(data, bestCenters, k, centers,rows,cols);
            totalDistance /= (rows*cols);
            distanceChanged = !(totalDistance == lastDistance);
            
            double diff = lastDistance - totalDistance;
            
            if(totalDistance < recordDistance){
                recordDistance = totalDistance;
                std::copy(bestCenters,bestCenters+rows,recordCenters);//copy bestCenters to recordCenters
                //recordCenters = bestCenters;
            }
            
            lastDistance = totalDistance;
            
        }
    }
    
    
    //return recordCenters;
};




void Kmeans::CalculateNewCenters(float **data, int *bestCenters, int k, float **centers, const int rows, const int cols){
    //int rows = std::extent<decltype(data), 0>::value;
    //int cols = std::extent<decltype(data), 1>::value;
    //float centers[k][cols];
    int occurences[k];
    
    for(int j=0;j<rows;j++){
        for(int m=0;m<cols;++m){
            centers[bestCenters[j]][m] += data[j][m];
        }
        occurences[bestCenters[j]]++;
    }
    for(int n=0;n<k;++n){
        for(int m=0;m<cols;++m){
            if(occurences[n] != 0)
                centers[n][m] /= occurences[n];
            else
                break;
        }
    }
    //return centers;
};

void Kmeans::CalculateClusterDistancesEMD(float **distances, float **clusterCenters,const int rows, const int cols){
    
    //const int rows = std::extent<decltype(clusterCenters), 0>::value;
    //const int cols = std::extent<decltype(clusterCenters), 1>::value;
    #pragma omp parallel for
    for(int j=0;j<rows;++j){
        for(int m=0;m<j;++m){
            distances[m][j] = GetEarthMoverDistance(clusterCenters, clusterCenters, j, m,cols);
        }
        
    }
    
    for(int j=0;j<rows;++j){
        for(int m=0;m<j;++m){
            distances[m][j] = distances[j][m];
        }
    }
    
};


void Kmeans::FindStartingCentersEMD(float **data, int k, float **centers, const int rows, const int cols){
    
    Utils util;
    
    /*
    for(int drow = 0;drow<cols;drow++)
    std::cout << data[0][drow]<< " ";*/
    //const int rows = std::extent<decltype(data), 0>::value;
    //const int cols = std::extent<decltype(data), 1>::value;
    
    const int maxSamples = std::min(k*20,rows);
    
    float **dataTemp = new float*[maxSamples];
    for(int row=0;row<maxSamples;++row){
        dataTemp[row] = new float[cols];
    }
    
    
    GetUniqueRandomNumbers(data, maxSamples,dataTemp, rows,cols);
    
    //List(int) centerIndices = new List(int);
    std::vector<int> centerIndices;
    
    int index = -1;
    
    for(int c=0;c<k;++c){
        std::cout << "StartingCenter "<< c << "/" << k<<std::endl;
        float distancesToBestCenter[maxSamples];// = Enumerable.Repeat(__DBL_MAX__,maxSamples);//do this
        
        for(int fill=0;fill<maxSamples;fill++)
        distancesToBestCenter[fill] = __DBL_MAX__;
        
        if(c == 0){
            index = RandomGen::shared_instance().Next(0, maxSamples);
            centerIndices.push_back(index);
            CopyArray(dataTemp,centers,index,c,cols);
        }
        else{
            #pragma omp parallel for 
            for(int j = 0;j<maxSamples;++j){
                for(int m = 0;m<c;++m){
                    float tempDistance = GetEarthMoverDistance(dataTemp, centers, j, m,cols);
                    //std::cout << tempDistance << " ";
                    if(tempDistance < distancesToBestCenter[j]){
                        //std::cout << "Here! ";
                        distancesToBestCenter[j] = tempDistance;
                    }
                }
            }
            SquareArray(distancesToBestCenter,maxSamples);
            float sum = 0;
            
            for(int s_ind=0;s_ind<maxSamples;++s_ind)
                sum += distancesToBestCenter[s_ind];
            
            for(int p = 0;p<maxSamples;++p){
                distancesToBestCenter[p] /= (sum+1e-8);
            }
            int centerIndexSample = PickUnusedIndex(util, distancesToBestCenter, maxSamples, centerIndices);
            CopyArray(dataTemp, centers, centerIndexSample, c, cols);
            centerIndices.push_back(centerIndexSample);
            
        }
    }
    
    for(int i = 0; i < maxSamples; ++i) {
            delete[] dataTemp[i];
        }
        delete[] dataTemp;
    
}

void Kmeans::FindStartingCentersL2(float **data, int k, float **centers, const int rows, const int cols){
    
    Utils util;
    
    //const int rows = std::extent<decltype(data), 0>::value;
    //const int cols = std::extent<decltype(data), 1>::value;
    
    const int maxSamples = std::min(k*100,rows*cols);
    
    float **dataTemp = new float*[maxSamples];
    for(int row=0;row<maxSamples;++row){
        dataTemp[row] = new float[cols];
    }
    
    
    GetUniqueRandomNumbers(data, maxSamples,dataTemp, rows,cols);
    
    //List(int) centerIndices = new List(int);
    std::vector<int> centerIndices;
    
    int index = -1;
    
    for(int c=0;c<k;++c){
        std::cout << "StartingCenterL2 "<< c << "/" << k<<std::endl;
        double distancesToBestCenter[maxSamples];// = Enumerable.Repeat(__DBL_MAX__,maxSamples);//do this
        for(int fill=0;fill<maxSamples;fill++)
            distancesToBestCenter[fill] = __DBL_MAX__;
        
        if(c == 0){
            
            //RandomGen.Next(0,maxSamples);
            index = RandomGen::shared_instance().Next(0,maxSamples);//util.SampleNext(0,maxSamples);
            centerIndices.push_back(index);
            CopyArray(dataTemp,centers,index,c,cols);
        }
        else{
            #pragma omp parallel for
            for(int j = 0;j<maxSamples;++j){
                for(int m = 0;m<c;++m){
                    double tempDistance = GetL2DistanceSquared(dataTemp, centers, j, m,cols);
                    
                    if(tempDistance < distancesToBestCenter[j]){
                        distancesToBestCenter[j] = tempDistance;
                    }
                }
            }
            //SquareArray(distancesToBestCenter);
            float sum = 0;
            for(int sum_ind=0;sum_ind<maxSamples;++sum_ind)
                sum += distancesToBestCenter[sum_ind]; //auch machen
            
            for(int p = 0;p<maxSamples;++p){
                distancesToBestCenter[p] /= (sum+1e-8);
            }
            int centerIndexSample = PickUnusedIndex(util, distancesToBestCenter, maxSamples, centerIndices);
            CopyArray(dataTemp, centers, centerIndexSample, c,cols);
            centerIndices.push_back(centerIndexSample);
            
        }
    }
    
    for(int i = 0; i < maxSamples; ++i) {
            delete[] dataTemp[i];
        }
        delete[] dataTemp;
}


void Kmeans::SquareArray(float *a, int len_a){
    
    for(int i =0;i<len_a;++i){
        a[i] = a[i]*a[i];
    }
    
    
}

void Kmeans::CopyArray(float **dataSource, float **dataDestination, int indexSource, int indexDestination, const int cols){
    
    //const int cols = std::extent<decltype(dataSource), 1>::value;
    
    for(int i=0;i<cols;++i){
        dataDestination[indexDestination][i] = dataSource[indexSource][i];
    }
}

float Kmeans::GetEarthMoverDistance(float **data, float **centers, int index1, int index2, const int cols){
    
    //const int cols = std::extent<decltype(data), 1>::value;
    float emd = 0;
    float totalDistance = 0;
    
    for(int i=0;i<cols;i++){
        emd = (data[index1][i] + emd) - centers[index2][i];
        //std::cout << totalDistance << " ";
        totalDistance += std::abs(emd);
    }
    //std::cout << std::endl;
    
    return totalDistance;
}

double Kmeans::GetL2DistanceSquared(float **data, float **centers, int index1, int index2, int col_len){
    
    double totalDistance = 0;
    double diff = 0;
    for(int i = 0;i<col_len;++i){
        diff = data[index1][i]-centers[index2][i];
        totalDistance+= diff*diff;
    }
    return totalDistance;
}


double Kmeans::AddDouble(double *location1, double value){
    
    double newCurrentValue = *location1;
    while (true) {
        double currentValue = newCurrentValue;
        double newValue = currentValue+value;
        
        if(*location1 == currentValue){
            newCurrentValue = *location1;
            *location1 = newValue;
        }
        //newCurrentValue = Interlocked.CompareExchange(ref location1,newValue,currentValue); //??
        if(newCurrentValue == currentValue)
            return newValue;
    }
}


void Kmeans::GetUniqueRandomNumbers(float **data, int nofSamples, float **dataTemp, const int rows, const int cols){

    // Rows are only populated where the histogram generator actually ran. While the
    // generation loops are subsampled (i+=100 / i+=10) roughly 99% of rows are all
    // zeros, and seeding k-means++ from those makes every pairwise distance 0, which
    // leaves it with no way to tell candidate centres apart. So prefer populated rows.
    // If there are not enough of them, fall back to taking anything rather than spin.
    const long maxDraws = long(nofSamples) * 2000L;

    int destinationIndex = 0;
    long draws = 0;
    bool requireData = true;
    std::vector<int> numbercontainer;

    while(destinationIndex < nofSamples){

        if(requireData && draws > maxDraws){
            requireData = false;
            std::cout << "GetUniqueRandomNumbers: could not find " << nofSamples
                      << " populated rows in " << draws
                      << " draws, taking empty ones too - the abstraction will be poor"
                      << std::endl;
        }
        ++draws;

        int rand = RandomGen::shared_instance().Next(0,rows);

        if(std::find(numbercontainer.begin(), numbercontainer.end(), rand) != numbercontainer.end())
            continue;
        if(requireData && !RowHasData(data, rand, cols))
            continue;

        numbercontainer.push_back(rand);
        CopyArray(data, dataTemp, rand, destinationIndex, cols);
        ++destinationIndex;

        if(destinationIndex % 100 == 0 || destinationIndex == nofSamples)
            std::cout << "  sampled " << destinationIndex << "/" << nofSamples
                      << " rows (" << draws << " draws)" << std::endl;
    }
}

void Kmeans::CalculateClusterDistancesL2(float **distances, float **clusterCenters, const int rows, const int cols){
    #pragma omp parallel for
    for(int j=0;j<rows;++j){
        for(int m = 0;m<j;++m){
            distances[j][m] = std::sqrt(GetL2DistanceSquared(clusterCenters, clusterCenters, j, m, cols));
            distances[m][j] = distances[j][m];
        }
    }
    
}

Kmeans::Kmeans(){};
