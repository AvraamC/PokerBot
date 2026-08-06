//
//  StartLive.cpp
//  PokerBot Single
//
//  Created by Avraam Chatzimichailidis on 12.12.20.
//

#include "StartLive.hpp"
#include <iostream>
#include <fstream>
#include "LiveTrainer.hpp"
#include "../Abstractions/GlobalsAbs.hpp"
#include "../Abstractions/OCHS.hpp"
#include "../Abstractions/EMDTable.hpp"
#include "../Abstractions/Random.hpp"
#include "Bayesian.hpp"

void LoadFromFile(){
  
    std::cout <<"Loading Dawg! " <<std::endl;
  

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
        infile.read((char *)infoset->regret, sizeof(int)*lenact);
        infile.read((char *)infoset->actionCounter, sizeof(int)*lenact);
        nodeMap[str] = infoset;

        
    }
    std::cout << "Number of elements stored: " << nodeMap.size() <<std::endl;
}



void CreateIndexers(){
    
    std::cout << "Creating 2 card index... " << std::endl;
    assert(hand_indexer_init(1, (uint8_t[]){2}, &indexer_2));
    std::cout << indexer_2.round_size[0] << " non-isomorphic hands found" << std::endl;
    
    std::cout << "Creating 2 & 3 card index... " << std::endl;
    assert(hand_indexer_init(2, (uint8_t[]){2,3}, &indexer_2_3));
    std::cout << indexer_2_3.round_size[1] << " non-isomorphic hands found" << std::endl;
    
    std::cout << "Creating 2 & 4 card index... " << std::endl;
    assert(hand_indexer_init(2, (uint8_t[]){2,4}, &indexer_2_4));
    std::cout << indexer_2_4.round_size[1] << " non-isomorphic hands found" << std::endl;
    
    std::cout << "Creating 2 & 5 card index... " << std::endl;
    assert(hand_indexer_init(2, (uint8_t[]){2,5}, &indexer_2_5));
    std::cout << indexer_2_5.round_size[1] << " non-isomorphic hands found" << std::endl;
    
    std::cout << "Creating 2 & 5 & 2 card index... " << std::endl;
    assert(hand_indexer_init(3, (uint8_t[]){2,5,2}, &indexer_2_5_2));
    std::cout << indexer_2_5_2.round_size[2] << " non-isomorphic hands found" << std::endl;
    
    std::cout << "Creating 2 & 3 & 1 card index... " << std::endl;
    assert(hand_indexer_init(3, (uint8_t[]){2,3,1}, &indexer_2_3_1));
    std::cout << indexer_2_3_1.round_size[2] << " non-isomorphic hands found" << std::endl;
    
    std::cout << "Creating 2 & 3 & 1 & 1 card index... " << std::endl;
    assert(hand_indexer_init(4, (uint8_t[]){2,3,1,1}, &indexer_2_3_1_1));
    std::cout << indexer_2_3_1_1.round_size[3] << " non-isomorphic hands found" << std::endl;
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
