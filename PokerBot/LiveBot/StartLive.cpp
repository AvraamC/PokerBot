//
//  StartLive.cpp
//  PokerBot Single
//
//  Created by Avraam Chatzimichailidis on 12.12.20.
//

#include "StartLive.hpp"
#include <iostream>
#include <fstream>
#include <cassert>
#include <cstdlib>
#include "LiveTrainer.hpp"
#include "../Abstractions/GlobalsAbs.hpp"
#include "../Abstractions/OCHS.hpp"
#include "../Abstractions/EMDTable.hpp"
#include "../Abstractions/Random.hpp"
#include "Bayesian.hpp"

void LoadFromFile(){
  
    std::cout <<"Loading File! " <<std::endl;
  

    std::ifstream infile("myfile.binary", std::ifstream::binary);
  
  
    std::string str;
    size_t size;
    int lenact;
    
    while(infile.peek()!=EOF){
        
        infile.read(reinterpret_cast<char *>(&size), sizeof(size));
        str.resize(size);
        //infile.read(&str[0], size);
        infile.read(reinterpret_cast<char *>(&str[0]), size);
        infile.read(reinterpret_cast<char *>(&lenact), sizeof(lenact));
        
        Infoset* infoset = new Infoset(lenact);
        infile.read((char *)infoset->regret, sizeof(float)*lenact);
        infile.read((char *)infoset->actionCounter, sizeof(float)*lenact);
        nodeMap[str] = infoset;

        
    }
    std::cout << "Number of elements stored: " << nodeMap.size() <<std::endl;
}



// Must not be wrapped in assert(): NDEBUG would compile the initialisation away.
static void InitIndexer(const char* what, hand_indexer_t* indexer,
                        uint_fast32_t rounds, const uint8_t cards_per_round[]){
    std::cout << "Creating " << what << " index... " << std::endl;
    if(!hand_indexer_init(rounds, cards_per_round, indexer)){
        std::cout << "hand_indexer_init failed for " << what << std::endl;
        std::exit(EXIT_FAILURE);
    }
    std::cout << indexer->round_size[rounds-1] << " non-isomorphic hands found" << std::endl;
}

void CreateIndexers(){

    InitIndexer("2 card",         &indexer_2,       1, (uint8_t[]){2});
    InitIndexer("2 & 3 card",     &indexer_2_3,     2, (uint8_t[]){2,3});
    InitIndexer("2 & 4 card",     &indexer_2_4,     2, (uint8_t[]){2,4});
    InitIndexer("2 & 5 card",     &indexer_2_5,     2, (uint8_t[]){2,5});
    InitIndexer("2 & 5 & 2 card", &indexer_2_5_2,   3, (uint8_t[]){2,5,2});
    InitIndexer("2 & 3 & 1 card", &indexer_2_3_1,   3, (uint8_t[]){2,3,1});
    InitIndexer("2 & 3 & 1 & 1 card", &indexer_2_3_1_1, 4, (uint8_t[]){2,3,1,1});
};

void CalculateInformationAbstraction(){
    
    OCHSTable ochs;
    EMDTable emd;
}

void LivePlay(){
    
    LoadFromFile();
    Trainer* trainer = new Trainer(0);
    int starting_player = 0; //we are 0
    while(true){
        std::cout << "Starting Player is: "<< starting_player%2 <<std::endl;
        trainer->PlayOneGame_d(starting_player%2,true);
        starting_player += 1;
    }
}

int main(int argc, char** argv){
    //BayesDistr bay;
    //bay.IndexConflicts();
    //std::cout << (14&3) << std::endl;
    //std::cout << (14>>2) << std::endl;
    //std::cout << (3<<2 | 2) << std::endl;
    CreateIndexers();
    
    CalculateInformationAbstraction();
    LivePlay();
}
