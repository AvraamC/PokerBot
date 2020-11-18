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
#include "Random.hpp"
#include "GlobalsAbs.hpp"
#include "KmeansAlg.hpp"
#include "../Evaluator/PokerEvaluator.hpp"
#include <omp.h>




//float OCHSTable::histogramsPreflop[169][100];

OCHSTable::OCHSTable()
:  filenameOppClusters("OCHSOpponentClusters.txt"), filenameRiverClusters("OCHSRiverClusters.txt"), filenameRiverHistograms("OCHSRiverHistograms.txt")
{
    
    preflopIndices = nullptr;
    riverIndices = nullptr;
    histogramsRiver = nullptr;
    histogramsPreflop = nullptr;
    
    
    
    //LoadFromFile();//float **loadarray, const char *filename);
    if(riverIndices != nullptr)
        std::cout << "wazzup";//return;
    else{
    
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
}


void OCHSTable::CalculateOCHSOpponentClusters(){
    
    //std::mt19937 rng;
    //std::uniform_int_distribution<int> uni(0,52);
    
    //Evaluator::shared_instance().EnumerateAll7CardHands();
    
    //assert(hand_indexer_init(1, (uint8_t[]){2}, &indexer_2)); //put inits into own file
    
    histogramsPreflop = new float*[169];
    for(int h = 0;h<169;++h)
        histogramsPreflop[h] = new float[preflopHistogramSize];
    
    
    for(int h=0;h<169;++h){
        for(int g=0;g<preflopHistogramSize;++g)
        histogramsPreflop[h][g]=0;
    }
    
    long sharedLoopCounter = 0;
    
    #pragma omp parallel for schedule(dynamic)
    for(int i=0;i<169;++i){
        
        std::cout << omp_get_thread_num() << ": OCHSTable: Calculating Preflop Histograms "<< (float(i)/169*100) << "/100 %" << std::endl;
        
        uint8_t ind_cards[2]; //Eig als heap mit "new"
        int cards[2];
        int cardEvalArray[7] = {99,99,99,99,99,99,99};
        int cardOppArray[7] = {99,99,99,99,99,99,99};
        hand_unindex(&indexer_2, indexer_2.rounds-1, i, ind_cards);
        cardEvalArray[0] = int(ind_cards[0]);
        cardEvalArray[1] = int(ind_cards[1]);
        //long long deadCardMask = (1L << cards[0]) + (1L << cards[1]);
        //std::bitset<64> x(deadCardMask);
        //std::cout << x << '\n';
        for(int steps = 0; steps<nofMCSimsPerPreflopHand; steps++){
                        
            int cardFlop1 = RandomGen::shared_instance().Next(0,52);
            while(std::find(std::begin(cardEvalArray), std::end(cardEvalArray), cardFlop1) != std::end(cardEvalArray))
                cardFlop1 = RandomGen::shared_instance().Next(0,52);
            cardEvalArray[2] = cardFlop1;
            
            int cardFlop2 = RandomGen::shared_instance().Next(0,52);
            while(std::find(std::begin(cardEvalArray), std::end(cardEvalArray), cardFlop2) != std::end(cardEvalArray))
                cardFlop2 = RandomGen::shared_instance().Next(0,52);
            cardEvalArray[3] = cardFlop2;
            
            int cardFlop3 = RandomGen::shared_instance().Next(0,52);
            while(std::find(std::begin(cardEvalArray), std::end(cardEvalArray), cardFlop3) != std::end(cardEvalArray))
                cardFlop3 = RandomGen::shared_instance().Next(0,52);
            cardEvalArray[4] = cardFlop3;
            
            int cardTurn = RandomGen::shared_instance().Next(0,52);
            while(std::find(std::begin(cardEvalArray), std::end(cardEvalArray), cardTurn) != std::end(cardEvalArray))
                cardTurn = RandomGen::shared_instance().Next(0,52);
            cardEvalArray[5] = cardTurn;
            
            int cardRiver = RandomGen::shared_instance().Next(0,52);
            while(std::find(std::begin(cardEvalArray), std::end(cardEvalArray), cardRiver) != std::end(cardEvalArray))
                cardRiver = RandomGen::shared_instance().Next(0,52);
            cardEvalArray[6] = cardRiver;
            
            int strength[3] = {0,0,0};
            
            int valueSevenCards = Evaluator::shared_instance().Lookuphand(cardEvalArray);
            
            
            for(int mn = 2;mn<7;++mn)
                cardOppArray[mn] = cardEvalArray[mn];
            
            for(int card1Opponent = 0; card1Opponent < 51; card1Opponent++){
                if(std::find(std::begin(cardEvalArray), std::end(cardEvalArray), card1Opponent) != std::end(cardEvalArray))
                    continue;
                for(int card2Opponent = card1Opponent + 1; card2Opponent < 52;card2Opponent++){
                    if(std::find(std::begin(cardEvalArray), std::end(cardEvalArray), card2Opponent) != std::end(cardEvalArray))
                        continue;
                    
                    cardOppArray[0] = card1Opponent;
                    cardOppArray[1] = card2Opponent;
                    
                    int valueOpponentSevenCards = Evaluator::shared_instance().Lookuphand(cardOppArray);
                    
                    int index = (valueSevenCards > valueOpponentSevenCards ? 0 : valueSevenCards == valueOpponentSevenCards ? 1 : 2);

                    strength[index] += 1;
                }
            }
            float equity = (strength[0] + strength[1] / 2.0f) / (strength[0] + strength[1] + strength[2]);
            //if(valueSevenCards>0)
            //    std::cout << "got some with value: " << valueSevenCards <<std::endl;
            histogramsPreflop[i][(std::min(preflopHistogramSize-1,(int)(equity*(float)preflopHistogramSize)))] += 1;
            //deadCardMask = (1L << cards[0]) + (1L << cards[1]);
            /*
            for(int k=0;k<preflopHistogramSize;++k)
            std::cout << histogramsPreflop[i][k]<< " ";
            std::cout << std::endl;*/
        }
        
    }
}
void OCHSTable::ClusterPreflopHands(){
    //Kmeans kmeans;
    preflopIndices = new int[indexer_2.round_size[0]];
    kmeans.ClusterEMD(preflopIndices,histogramsPreflop,nofOpponentClusters,100,169,100,nullptr);
    
    /*
    for(int i = 0;i<169;++i){
        long index = hand_index_last(&indexer_2, const uint8_t *cards);
        
        std::cout << OCHSTable::preflopIndices[index] << " " <<std::endl;
    }*/
    
    
}
void OCHSTable::ClusterRiver(){
    //Kmeans kmeans;
    //int* indices;// = LoadFromFile("OCHSRiverClusters_temp.txt");
    riverIndices = new int[indexer_2_5.round_size[1]];
    kmeans.ClusterL2(riverIndices, histogramsRiver, nofRiverBuckets, 1,int(indexer_2_5.round_size[1]),nofOpponentClusters, nullptr);
    
    /*
    for(int i = 0;i<indexer_2_5.round_size[1];++i){
        uint8_t cards[7];
        hand_unindex(&indexer_2_5, indexer_2_5.rounds-1, i, cards);
    }*/
}
void OCHSTable::GenerateRiverHistograms(){
    
    std::cout << "Generating histograms for river hands..." << std::endl;
    
    histogramsRiver = new float*[indexer_2_5.round_size[1]];
    for(int row = 0;row<indexer_2_5.round_size[1];++row)
        histogramsRiver[row] = new float[nofOpponentClusters];
    
    for(int h=0;h<indexer_2_5.round_size[1];++h){
        for(int g=0;g<nofOpponentClusters;++g)
        histogramsRiver[h][g]=0;}
    
    

    
    
//    int i;
    
//#pragma omp parallel private(cardarray,cardoparray,ophand,i)
//    {
    //for(int i=0;i<indexer_2_5.round_size[1];i+=100){
    #pragma omp parallel for schedule(dynamic)
    for(int i=0;i<indexer_2_5.round_size[1];++i){// REAL LOOP!!!!
        std::cout << omp_get_thread_num() << ": OCHSTable: Calculating River Histograms "<< (float(i)/indexer_2_5.round_size[1]*100) << "/100 %" << std::endl;
        //std::cout << "calculating hand "<< (float(i)/indexer_2_5.round_size[1]*100) << "/100 %" << std::endl;
        
        int cardarray[7];
        int cardoparray[7];
        uint8_t ophand[2];
        
        uint8_t cards[7];
        hand_unindex(&indexer_2_5, indexer_2_5.rounds-1, i, cards);
        
        for(int b=0;b<7;b++){
            cardarray[b] = int(cards[b]);
            cardoparray[b] = int(cards[b]);
        }
        //long deadCardMask = (1L << cards[0]) + (1L << cards[1]) + (1L << cards[2]) + (1L << cards[3]) + (1L << cards[4])+ (1L << cards[5]) + (1L << cards[6]);
        
        int valueSevenCards = Evaluator::shared_instance().Lookuphand(cardarray);

        for (int card1Opponent = 0; card1Opponent < 51; card1Opponent++){
            
            if(std::find(std::begin(cardarray), std::end(cardarray), card1Opponent) != std::end(cardarray)){
                continue;
            }
            for (int card2Opponent = card1Opponent + 1; card2Opponent < 52; card2Opponent++){
                if(std::find(std::begin(cardarray), std::end(cardarray), card2Opponent) != std::end(cardarray)){
                    continue;
                }
                
                cardoparray[0] = card1Opponent;
                cardoparray[1] = card2Opponent;
                ophand[0] = uint8_t(card1Opponent);
                ophand[1] = uint8_t(card2Opponent);
                
                //unsigned long long handSevenCards = (1uL << cards[0]) + (1uL << cards[1]) + (1uL << cards[2]) + (1uL << cards[3]) + (1uL << cards[4]) +(1uL << cards[5]) + (1uL << cards[6]);
                //unsigned long long handOpponentSevenCards = (1uL << card1Opponent) + (1uL << card2Opponent) + (1uL << cards[2]) + (1uL << cards[3]) + (1uL << cards[4])+ (1uL << cards[5]) + (1uL << cards[6]);

                //int valueSevenCards = 0;// Evaluator::shared_instance().Lookuphand(handSevenCards);
                int valueOpponentSevenCards = Evaluator::shared_instance().Lookuphand(cardoparray);
                
                long indexPreflop = hand_index_last(&indexer_2, ophand);
                //long indexPreflop = Global.indexer_2.indexLast(new int[] { card1Opponent, card2Opponent });
                
                histogramsRiver[i][preflopIndices[indexPreflop]] += valueSevenCards > valueOpponentSevenCards ? 1 : (valueSevenCards == valueOpponentSevenCards) ? 0.5f : 0.0f;
                                     }
                                 }
    }
//}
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
    if(preflopIndices != nullptr){
        std::cout << "Saving Preflop table to file" << std::endl;
        std::ofstream output(filenameOppClusters);
        
        for (int fi=0;fi<indexer_2.round_size[0];fi++)
        {
            output << preflopIndices[fi] << " ";
        }
        //FileHandler.SaveToFile(preflopIndices,filenameOppClusters);
    }
    if(histogramsRiver != nullptr){
        std::cout << "Saving river histograms to file" << std::endl;
        std::ofstream output(filenameRiverHistograms);
        
        for (int fi=0;fi<(int)indexer_2_5.round_size[1];fi++)
        {
            for (int fj=0;fj<nofOpponentClusters;fj++)
            {
                output << histogramsRiver[fi][fj] << " "; // behaves like cout - cout is also a stream
            }
            output << "\n";
        }
        //write binary file
    }
    if(riverIndices != nullptr){
        std::cout << "Saving river cluster index to file" << std::endl;
        
        std::ofstream output(filenameRiverClusters);
        
        for (int fi=0;fi<(int)indexer_2_5.round_size[1];fi++)
        {
            output << riverIndices[fi] << " ";
        }
    }
}

//void OCHSTable::LoadFromFile(float **loadarray, const char filename[]){
void OCHSTable::LoadFromFile(){
    
    struct stat buffer;
    if(stat (filenameRiverClusters.c_str(), &buffer) == 0){
        std::cout << "Loading river cluster indices from file..." << std::endl;
        std::ifstream in(filenameRiverClusters);
        if (!in) {
            std::cout << "Cannot open file.\n";
          }
        else{
            riverIndices = new int [indexer_2_5.round_size[1]];
        for (int fy = 0; fy < indexer_2_5.round_size[1]; fy++) {
              in >> riverIndices[fy];
            }
          in.close();
        std::cout << "Loading done" << std::endl;
    
        }
        
    }
    else{
        if(stat (filenameRiverHistograms.c_str(), &buffer) == 0){
            std::cout << "Loading river histograms from file..." << std::endl;
            
            std::ifstream in(filenameRiverHistograms);
            if (!in) {
                std::cout << "Cannot open file.\n";
              }
            else{
                histogramsRiver = new float*[indexer_2_5.round_size[1]];
            for (int fy = 0; fy < (int)indexer_2_5.round_size[1]; fy++) {
                histogramsRiver[fy] = new float[nofOpponentClusters];
                for (int fz = 0; fz < nofOpponentClusters; fz++) {
                  in >> histogramsRiver[fy][fz];
                }
            }
              in.close();
            std::cout << "Loading done" << std::endl;
        
            }
            //histogramsRiver = new float*[];
        }
        if(stat (filenameOppClusters.c_str(), &buffer) == 0){
            std::cout << "Loading flop opponent clusters from file..." << std::endl;
            
            std::ifstream in(filenameOppClusters);
            if (!in) {
                std::cout << "Cannot open file.\n";
              }
            else{
                preflopIndices = new int[indexer_2.round_size[0]];
            for (int fy = 0; fy < indexer_2.round_size[0]; fy++) {
                  in >> preflopIndices[fy];
                }
              in.close();
            std::cout << "Loading done" << std::endl;
        
            }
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
