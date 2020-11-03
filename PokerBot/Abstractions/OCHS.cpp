//
//  OCHS.cpp
//  PokerBot
//
//  Created by Maki Hatz on 26.10.20.
//

#include "OCHS.hpp"
#include <random>
#include <bitset> // debugging only
#include <math.h> //also debugging only
#include <iostream>
#include <fstream>
#include <sys/stat.h>
#include <unistd.h>
#include "GlobalsAbs.hpp"
#include "KmeansAlg.hpp"




//float OCHSTable::histogramsPreflop[169][100];

OCHSTable::OCHSTable()
:  filenameOppClusters("OCHSOpponentClusters.txt"), filenameRiverClusters("OCHSRiverClusters.txt"), filenameRiverHistograms("OCHSRiverHistograms.txt")
{
    
    preflopIndices = nullptr;
    riverIndices = nullptr;
    histogramsRiver = nullptr;
    histogramsPreflop = nullptr;
    
    
    
    LoadFromFile();//float **loadarray, const char *filename);
    if(riverIndices != nullptr)
        std::cout << "wazzup";//return;
    
    if(histogramsRiver == nullptr){
        if(preflopIndices == nullptr){
            CalculateOCHSOpponentClusters();
            ClusterPreflopHands();
            SaveToFile();
        }
        GenerateRiverHistograms();
        SaveToFile();//float **savearray, int rows, int cols, const char *filename);
    }
    
    ClusterRiver();
    SaveToFile();
    
}


void OCHSTable::CalculateOCHSOpponentClusters(){
    
    std::mt19937 rng;
    std::uniform_int_distribution<int> uni(0,52);
    
    //assert(hand_indexer_init(1, (uint8_t[]){2}, &indexer_2)); //put inits into own file
    
    histogramsPreflop = new float*[169];
    for(int h = 0;h<169;++h)
        histogramsPreflop[h] = new float[preflopHistogramSize];
    
    long sharedLoopCounter = 0;
    
    for(int i=0;i<169;++i){
        uint8_t ind_cards[2]; //Eig als heap mit "new"
        int cards[2];
        int cardEvalArray[7];
        hand_unindex(&indexer_2, indexer_2.rounds-1, i, ind_cards);
        cards[0] = int(ind_cards[0]);
        cards[1] = int(ind_cards[1]);
        long long deadCardMask = (1L << cards[0]) + (1L << cards[1]);
        std::bitset<64> x(deadCardMask);
        std::cout << x << '\n';
        for(int steps = 0; steps<nofMCSimsPerPreflopHand; steps++){
                        
            int cardFlop1 = uni(rng);
            while(((1L << cardFlop1) & deadCardMask) != 0)
                cardFlop1 = uni(rng);
            deadCardMask |= (1L << cardFlop1);
            
            
            int cardFlop2 = uni(rng);
            while(((1L << cardFlop2) & deadCardMask) != 0)
                cardFlop2 = uni(rng);
            deadCardMask |= (1L << cardFlop2);
            
            int cardFlop3 = uni(rng);
            while(((1L << cardFlop3) & deadCardMask) != 0)
                cardFlop3 = uni(rng);
            deadCardMask |= (1L << cardFlop3);
            
            int cardTurn = uni(rng);
            while(((1L << cardTurn) & deadCardMask) != 0)
                cardTurn = uni(rng);
            deadCardMask |= (1L << cardTurn);
            
            int cardRiver = uni(rng);
            while(((1L << cardRiver) & deadCardMask) != 0)
                cardRiver = uni(rng);
            deadCardMask |= (1L << cardRiver);
            
            int strength[3];
            
            for(int card1Opponent = 0; card1Opponent < 51; card1Opponent++){
                if(((1L << card1Opponent) & deadCardMask) != 0)
                    continue;
                for(int card2Opponent = card1Opponent + 1; card2Opponent < 52;card2Opponent++){
                    if(((1L << card2Opponent) & deadCardMask) != 0)
                        continue;
                    unsigned long long handSevenCards = (1uL << cards[0]) + (1uL << cards[1]) + (1uL << cardFlop1) + (1uL << cardFlop2) + (1uL << cardFlop3) + (1uL << cardTurn) + (1uL << cardRiver);
                    unsigned long long handOpponentSevenCards = (1uL << cardFlop1) + (1uL << cardFlop2) + (1uL << cardFlop3) + (1uL << cardTurn) + (1uL << cardRiver) + (1uL << card1Opponent) + (1uL << card2Opponent);
                    
                    
                    for(int l=0;l<7;l++){
                        cardEvalArray[l] = log2(handSevenCards & -handSevenCards);
                        handSevenCards &= handSevenCards-1;
                    }
                    
                    int valueSevenCards = LookupHand(cardEvalArray);
                    
                    for(int l=0;l<7;l++){
                        cardEvalArray[l] = log2(handOpponentSevenCards & -handOpponentSevenCards);
                        handOpponentSevenCards &= handOpponentSevenCards-1;
                    }
                    
                    int valueOpponentSevenCards = LookupHand(cardEvalArray);
                    
                    int index = (valueSevenCards > valueOpponentSevenCards ? 0 : valueSevenCards == valueOpponentSevenCards ? 1 : 2);

                    strength[index] += 1;
                }
            }
            float equity = (strength[0] + strength[1] / 2.0f) / (strength[0] + strength[1] + strength[2]);
            histogramsPreflop[i][(std::min(preflopHistogramSize-1,(int)(equity*(float)preflopHistogramSize)))] += 1;
            deadCardMask = (1L << cards[0]) + (1L << cards[1]);
        }
    }
}
void OCHSTable::ClusterPreflopHands(){
    Kmeans kmeans;
    preflopIndices = kmeans.ClusterEMD(histogramsPreflop,nofOpponentClusters,100,nullptr);
    
    /*
    for(int i = 0;i<169;++i){
        long index = hand_index_last(&indexer_2, const uint8_t *cards);
        
        std::cout << OCHSTable::preflopIndices[index] << " " <<std::endl;
    }*/
    
    
}
void OCHSTable::ClusterRiver(){
    Kmeans kmeans;
    int* indices;// = LoadFromFile("OCHSRiverClusters_temp.txt");
    riverIndices = kmeans.ClusterL2(histogramsRiver, nofRiverBuckets, 1, indices);
    
    /*
    for(int i = 0;i<indexer_2_5.round_size[1];++i){
        uint8_t cards[7];
        hand_unindex(&indexer_2_5, indexer_2_5.rounds-1, i, cards);
    }*/
}
void OCHSTable::GenerateRiverHistograms(){
    
    histogramsRiver = new float*[indexer_2_5.round_size[1]];
    for(int row = 0;row<indexer_2_5.round_size[1];++row)
        histogramsRiver[row] = new float[nofOpponentClusters];
    
    for(int i=0;i<indexer_2_5.round_size[1];++i){
        uint8_t cards[7];
        hand_unindex(&indexer_2_5, indexer_2_5.rounds-1, i, cards);
        long deadCardMask = (1L << cards[0]) + (1L << cards[1]) + (1L << cards[2]) + (1L << cards[3]) + (1L << cards[4])+ (1L << cards[5]) + (1L << cards[6]);

        for (int card1Opponent = 0; card1Opponent < 51; card1Opponent++){
            
            if (((1L << card1Opponent) & deadCardMask) != 0){
                continue;
            }
            for (int card2Opponent = card1Opponent + 1; card2Opponent < 52; card2Opponent++){
                if (((1L << card2Opponent) & deadCardMask) != 0){
                    continue;
                }

                unsigned long long handSevenCards = (1uL << cards[0]) + (1uL << cards[1]) + (1uL << cards[2]) + (1uL << cards[3]) + (1uL << cards[4]) +(1uL << cards[5]) + (1uL << cards[6]);
                unsigned long long handOpponentSevenCards = (1uL << card1Opponent) + (1uL << card2Opponent) + (1uL << cards[2]) + (1uL << cards[3]) + (1uL << cards[4])
                                         + (1uL << cards[5]) + (1uL << cards[6]);

                int valueSevenCards = 0;//LookupHand(handSevenCards);
                int valueOpponentSevenCards = 0;//LookupHand(handOpponentSevenCards);

                //long indexPreflop = hand_index_last(&indexer_2, [card1Opponent,card2Opponent]);
                //long indexPreflop = Global.indexer_2.indexLast(new int[] { card1Opponent, card2Opponent });
                
                //histogramsRiver[i][preflopIndices[indexPreflop]] += valueSevenCards > valueOpponentSevenCards ? 1 : (valueSevenCards == valueOpponentSevenCards) ? 0.5f : 0.0f;
                                     }
                                 }
    }
}
//void OCHSTable::SaveToFile(float **savearray, int rows, int cols, const char filename[]){
void OCHSTable::SaveToFile(){
    /*
    std::fstream myfile;
    myfile.open(filename,std::fstream::out);

    for (int i=0; i< rows;i++) //This variable is for each row below the x
    {
        for (int j=0; j<cols;j++)
        {
            myfile << savearray[i][j] << "\t";
        }
        myfile<<std::endl;
    }
    myfile.close();*/
}

//void OCHSTable::LoadFromFile(float **loadarray, const char filename[]){
void OCHSTable::LoadFromFile(){
    
    struct stat buffer;
    if(stat (filenameRiverClusters.c_str(), &buffer) == 0){
        //FileHandler.LoadFileFromIndex(riverIndices,filenameRiverClusters);
    }
    else{
        if(stat (filenameRiverHistograms.c_str(), &buffer) == 0){
            std::cout << "Loading river histograms from file..." << std::endl;
            //histogramsRiver = new float*[];
        }
        if(stat (filenameOppClusters.c_str(), &buffer) == 0){
            std::cout << "Loading flop opponent clusters from file..." << std::endl;
        }
    }
    
    
    /*
    std::ifstream in;
    in.open(filename,std::fstream::in);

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
     */
    
}


/*

int main(int argc, char** argv){
    OCHSTable tablo = OCHSTable();
}
*/
