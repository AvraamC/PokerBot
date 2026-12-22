//
//  EMDTable.cpp
//  PokerBot copy
//
//  Created by Avraam Chatzimichailidis on 08.11.20.
//

#include "EMDTable.hpp"
#include "GlobalsAbs.hpp"
#include "../Evaluator/PokerEvaluator.hpp"
#include <iostream>
#include <fstream>
#include <sys/stat.h>
#include <omp.h>

int *EMDTable::flopIndices;
int *EMDTable::turnIndices;


EMDTable::EMDTable()
: filenameEMDTurnTable("./EMDTurnTable.txt"), filenameEMDFlopTable("./EMDFlopTable.txt"),filenameEMDFlopHistogram("./EMDFlopHistogram.txt"),filenameEMDTurnHistogram("./EMDTurnHistogram.txt"){
    
    
    flopIndices = nullptr;
    turnIndices = nullptr;
    
    LoadFromFile();
    
    if(turnIndices == nullptr){
        if(histogramsTurn == nullptr){
            GenerateTurnHistograms();
            SaveToFile();
        }
        ClusterTurn();
        SaveToFile();
        GenerateFlopHistograms();
        SaveToFile();
        ClusterFlop();
        SaveToFile();
    }
    else if(flopIndices == nullptr){
        if(histogramsFlop == nullptr){
            GenerateFlopHistograms();
            SaveToFile();
        }
        ClusterFlop();
        SaveToFile();
    }
}

void EMDTable::GenerateTurnHistograms(){
    
    std::cout << "Generating histograms for turn hands..." << std::endl;
    
    histogramsTurn = new float*[indexer_2_4.round_size[1]];
    for(int i=0;i<indexer_2_4.round_size[1];++i)
        histogramsTurn[i] = new float[turnHistogramSize];

    for(int i=0;i<indexer_2_4.round_size[1];++i)
    for(int j=0;j<turnHistogramSize;++j)
        histogramsTurn[i][j] = 0;
    
    //for(int i=0;i<indexer_2_4.round_size[1];++i){ REAL LOOP!
    #pragma omp parallel for schedule(dynamic)
    for(int i=0;i<indexer_2_4.round_size[1];i+=100){
        
        // throttled and single-threaded: see note in OCHS::GenerateRiverHistograms
        if(omp_get_thread_num()==0 && i % 100000 == 0)
            std::cout << "EMDTable: turn histograms "<< (float(i)/indexer_2_4.round_size[1]*100) << "/100 %" << std::endl;

        uint8_t cardsTurn[6];
        int countTable[3][3];
        int cardEvalTurn[6];
        int cardOppTurn[6];
        int cardEvalRiver[7];
        int cardOppRiver[7];
        
        hand_unindex(&indexer_2_4, indexer_2_4.rounds-1, i, cardsTurn);
        
        for(int b=0;b<6;b++){
            cardEvalTurn[b] = int(cardsTurn[b]);
            cardOppTurn[b] = int(cardsTurn[b]);
            cardEvalRiver[b] = int(cardsTurn[b]);
            cardOppRiver[b] = int(cardsTurn[b]);
        }
        
        int valueTurn = Evaluator::shared_instance().Lookuphand6(cardEvalTurn);
        
        for(int cardRiver = 0;cardRiver < 52; cardRiver++){
            
            for(int ci=0;ci<3;++ci)
                for(int cj=0;cj<3;++cj)
                    countTable[ci][cj] = 0;
            
            if(std::find(std::begin(cardEvalRiver), std::end(cardEvalRiver), cardRiver) != std::end(cardEvalRiver))
                continue;
            
            cardEvalRiver[6] = cardRiver;
            cardOppRiver[6] = cardRiver;
            
            int valueRiver = Evaluator::shared_instance().Lookuphand(cardEvalRiver);
            
            for(int card1Opponent = 0;card1Opponent<51;card1Opponent++){
                
                if(std::find(std::begin(cardEvalRiver), std::end(cardEvalRiver), card1Opponent) != std::end(cardEvalRiver))
                    continue;
                
                for(int card2Opponent = card1Opponent+1;card2Opponent<52;card2Opponent++){
                    
                    if(std::find(std::begin(cardEvalRiver), std::end(cardEvalRiver), card2Opponent) != std::end(cardEvalRiver))
                        continue;
                    
                    cardOppTurn[0] = card1Opponent;
                    cardOppTurn[1] = card2Opponent;
                    cardOppRiver[0] = card1Opponent;
                    cardOppRiver[1] = card2Opponent;
                    
                    int valueOppTurn = Evaluator::shared_instance().Lookuphand6(cardOppTurn);
                    int valueOppRiver = Evaluator::shared_instance().Lookuphand(cardOppRiver);
                    
                    int indexTurn = valueTurn > valueOppTurn ? 0 : valueTurn == valueOppTurn ? 1 : 2;
                    int indexRiver = valueRiver > valueOppRiver ? 0 : valueRiver == valueOppRiver ? 1 : 2;

                    countTable[indexTurn][indexRiver] += 1;
                    
                }
            }
            
            float behindTurn = countTable[2][0] + countTable[2][1] + countTable[2][2];
            float tiedTurn = countTable[1][0] + countTable[1][1] + countTable[1][2];
            float aheadTurn = countTable[0][0] + countTable[0][1] + countTable[0][2];
            
            float handstrengthTurn = (aheadTurn + tiedTurn / 2.0f) / (aheadTurn + tiedTurn + behindTurn);
            float PpotTurn = (behindTurn + tiedTurn == 0) ? 0 : (countTable[2][0] + countTable[2][1] / 2.0f + countTable[1][0] / 2.0f) / (behindTurn + tiedTurn);
            float NPotTurn = (aheadTurn + tiedTurn == 0) ? 0 : (countTable[0][2] + countTable[1][2] / 2.0f + countTable[0][1] / 2.0f) / (aheadTurn + tiedTurn);
            
            histogramsTurn[i][std::min(turnHistogramSize -1,
                                            (int)(turnHistogramSize * (handstrengthTurn * (1 - NPotTurn) + (1 - handstrengthTurn) * PpotTurn)))] += 1;
            
        }
    }
    
    
}


void EMDTable::GenerateFlopHistograms(){
    std::cout << "Generating histograms for flop hands..." << std::endl;
    
    histogramsFlop = new float*[indexer_2_3.round_size[1]];
    
    for(int i = 0;i<indexer_2_3.round_size[1];++i)
    histogramsFlop[i] = new float[flopHistogramSize];
    
    for(int i = 0;i<indexer_2_3.round_size[1];++i)
    for(int j = 0;j<flopHistogramSize;++j)
    histogramsFlop[i][j] = 0;
    
    
    //for(int i = 0;i<indexer_2_3.round_size[1];++i){ REAL LOOP!
    #pragma omp parallel for schedule(dynamic)
    for(int i = 0;i<indexer_2_3.round_size[1];i+=10){
        // throttled and single-threaded: see note in OCHS::GenerateRiverHistograms
        if(omp_get_thread_num()==0 && i % 10000 == 0)
            std::cout << "EMDTable: flop histograms "<< (float(i)/indexer_2_3.round_size[1]*100) << "/100 %" << std::endl;

        uint8_t unindCards[5];
        int cardsFlop[5];
        int cardsOppFlop[5];
        int cardRiverArray[7] = {99,99,99,99,99,99,99};
        int cardOppRiver[7] = {99,99,99,99,99,99,99};
        int countTable[3][3];
        
        hand_unindex(&indexer_2_3, indexer_2_3.rounds-1, i, unindCards);
        
        for(int b = 0;b<5;++b){
            cardsFlop[b] = int(unindCards[b]);
            cardsOppFlop[b] = int(unindCards[b]);
            cardRiverArray[b] = int(unindCards[b]);
        }
        
        int valueFlop = Evaluator::shared_instance().Lookuphand5(cardsFlop);
        
        for(int cardTurn = 0;cardTurn < 51;cardTurn++){
            
            if(std::find(std::begin(cardsFlop), std::end(cardsFlop), cardTurn) != std::end(cardsFlop))
                continue;
            
            cardRiverArray[5] = cardTurn;
            
            for(int cardRiver = cardTurn+1;cardRiver<52;cardRiver++){
                
                if(std::find(std::begin(cardRiverArray), std::end(cardRiverArray), cardRiver) != std::end(cardRiverArray))
                    continue;
                
                for(int ci=0;ci<3;++ci)
                    for(int cj=0;cj<3;++cj)
                        countTable[ci][cj] = 0;
                
                cardRiverArray[6] = cardRiver;
                int valueRiver = Evaluator::shared_instance().Lookuphand(cardRiverArray);
                
                for(int b = 0;b<7;++b)
                    cardOppRiver[b] = cardRiverArray[b];
                
                for(int card1Opponent = 0;card1Opponent<51;card1Opponent++){
                    
                    if(std::find(std::begin(cardRiverArray), std::end(cardRiverArray), card1Opponent) != std::end(cardRiverArray))
                        continue;
                    
                    for(int card2Opponent = card1Opponent+1;card2Opponent<52;card2Opponent++){
                        
                        if(std::find(std::begin(cardRiverArray), std::end(cardRiverArray), card2Opponent) != std::end(cardRiverArray))
                            continue;
                        
                        cardsOppFlop[0] = card1Opponent;
                        cardsOppFlop[1] = card2Opponent;
                        cardOppRiver[0] = card1Opponent;
                        cardOppRiver[1] = card2Opponent;
                        
                        int valueOppFlop = Evaluator::shared_instance().Lookuphand5(cardsOppFlop);
                        int valueOppRiver = Evaluator::shared_instance().Lookuphand(cardOppRiver);
                        
                        
                        int indexFlop = valueFlop > valueOppFlop ? 0 : valueFlop == valueOppFlop ? 1 : 2;
                        int indexRiver = valueRiver > valueOppRiver ? 0 : valueRiver == valueOppRiver ? 1 : 2;

                        countTable[indexFlop][indexRiver] += 1;
                        
                        
                    }
                }
                
                float behindFlop = countTable[2][0] + countTable[2][1] + countTable[2][2];
                float tiedFlop = countTable[1][0] + countTable[1][1] + countTable[1][2];
                float aheadFlop = countTable[0][0] + countTable[0][1] + countTable[0][2];
                
                float handstrengthFlop = (aheadFlop + tiedFlop / 2.0f) / (aheadFlop + tiedFlop + behindFlop);
                float PpotFlop = (behindFlop + tiedFlop == 0) ? 0 : (countTable[2][0] + countTable[2][1] / 2.0f + countTable[1][0] / 2.0f) / (behindFlop + tiedFlop);
                float NPotFlop = (aheadFlop + tiedFlop == 0) ? 0 : (countTable[0][2] + countTable[1][2] / 2.0f + countTable[0][1] / 2.0f) / (aheadFlop + tiedFlop);

                histogramsFlop[i][std::min(flopHistogramSize - 1,
                                                    (int)(flopHistogramSize * (handstrengthFlop * (1 - NPotFlop) + (1 - handstrengthFlop) * PpotFlop)))] += 1;
                
            }
            
        }
        
    }

}


void EMDTable::ClusterTurn(){
    turnIndices = new int[indexer_2_4.round_size[1]];
    for(int l = 0;l<100;++l)
    std::cout << histogramsTurn[0][l] << " ";
    kmeans.ClusterEMD(turnIndices, histogramsTurn, nofTurnBuckets, 1, int(indexer_2_4.round_size[1]), turnHistogramSize, nullptr);
}

void EMDTable::ClusterFlop(){
    flopIndices = new int[indexer_2_3.round_size[1]];
    kmeans.ClusterEMD(flopIndices, histogramsFlop, nofFlopBuckets, 1, (int)indexer_2_3.round_size[1], flopHistogramSize, nullptr);
}

void EMDTable::SaveToFile(){
    
    if(flopIndices != nullptr){
        
        std::cout << "Saving flop cluster index to file" << std::endl;
        std::ofstream output(filenameEMDFlopTable);
        
        for (int fi=0;fi<indexer_2_3.round_size[1];fi++)
        {
            output << flopIndices[fi] << " ";
        }
        
    }
    if(turnIndices != nullptr){
        
        std::cout << "Saving turn cluster index to file" << std::endl;
        std::ofstream output(filenameEMDTurnTable);
        
        for (int fi=0;fi<indexer_2_4.round_size[1];fi++)
        {
            output << turnIndices[fi] << " ";
        }
        
    }
    if(histogramsFlop != nullptr){
        
        std::cout << "Saving flop histograms to file" << std::endl;
        std::ofstream output(filenameEMDFlopHistogram);
        
        for (int fi=0;fi<(int)indexer_2_3.round_size[1];fi++)
        {
            for (int fj=0;fj<flopHistogramSize;fj++)
            {
                output << histogramsFlop[fi][fj] << " "; // behaves like cout - cout is also a stream
            }
            output << "\n";
        }
        
    }
    if(histogramsTurn != nullptr){
        
        std::cout << "Saving turn histograms to file" << std::endl;
        std::ofstream output(filenameEMDTurnHistogram);
        
        for (int fi=0;fi<(int)indexer_2_4.round_size[1];fi++)
        {
            for (int fj=0;fj<turnHistogramSize;fj++)
            {
                output << histogramsTurn[fi][fj] << " "; // behaves like cout - cout is also a stream
            }
            output << "\n";
        }
        
    }
    
}

void EMDTable::LoadFromFile(){
    
    struct stat buffer;
    if(stat (filenameEMDFlopTable.c_str(), &buffer) == 0){
        
        std::cout << "Loading flop cluster index from file..." << std::endl;
        std::ifstream in(filenameEMDFlopTable);
        if (!in) {
            std::cout << "Cannot open file.\n";
          }
        else{
            flopIndices = new int [indexer_2_3.round_size[1]];
        for (int fy = 0; fy < indexer_2_3.round_size[1]; fy++) {
              in >> flopIndices[fy];
            }
          in.close();
        std::cout << "Loading done" << std::endl;
    
        }
        
    }
    if(stat (filenameEMDTurnTable.c_str(), &buffer) == 0){
        
        std::cout << "Loading turn cluster index from file..." << std::endl;
        std::ifstream in(filenameEMDTurnTable);
        if (!in) {
            std::cout << "Cannot open file.\n";
            }
        else{
            turnIndices = new int [indexer_2_4.round_size[1]];
            for (int fy = 0; fy < indexer_2_4.round_size[1]; fy++) {
                in >> turnIndices[fy];
                }
            in.close();
            std::cout << "Loading done" << std::endl;
        
        }
        
    }
    if(flopIndices == nullptr && stat (filenameEMDFlopHistogram.c_str(), &buffer) == 0){
        
        std::cout << "Loading flop histograms from file..." << std::endl;
        
        std::ifstream in(filenameEMDFlopHistogram);
        if (!in) {
            std::cout << "Cannot open file.\n";
          }
        else{
            histogramsFlop = new float*[indexer_2_3.round_size[1]];
        for (int fy = 0; fy < (int)indexer_2_3.round_size[1]; fy++) {
            histogramsFlop[fy] = new float[flopHistogramSize];
            for (int fz = 0; fz < flopHistogramSize; fz++) {
              in >> histogramsFlop[fy][fz];
            }
        }
          in.close();
        std::cout << "Loading done" << std::endl;
    
        }
        
    }
    if(turnIndices == nullptr && stat (filenameEMDTurnHistogram.c_str(), &buffer) == 0){
        
        std::cout << "Loading turn histograms from file..." << std::endl;
        
        std::ifstream in(filenameEMDTurnHistogram);
        if (!in) {
            std::cout << "Cannot open file.\n";
          }
        else{
            histogramsTurn = new float*[indexer_2_4.round_size[1]];
        for (int fy = 0; fy < (int)indexer_2_4.round_size[1]; fy++) {
            histogramsTurn[fy] = new float[turnHistogramSize];
            for (int fz = 0; fz < turnHistogramSize; fz++) {
              in >> histogramsTurn[fy][fz];
            }
        }
          in.close();
        std::cout << "Loading done" << std::endl;
    
        }
        
    }
    
}
