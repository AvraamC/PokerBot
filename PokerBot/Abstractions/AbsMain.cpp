//
//  AbsMain.cpp
//  PokerBot copy
//
//  Created by Maki Hatz on 01.11.20.
//

#include "AbsMain.hpp"
#include <iostream>
#include <cassert>
#include "GlobalsAbs.hpp"
#include "OCHS.hpp"
#include "EMDTable.hpp"
#include "omp.h"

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

int main(int argc, char** argv){
    
    #pragma omp parallel
    #pragma omp critical
    std::cout << "Greetings from thread "<< omp_get_thread_num()<<"/"<< omp_get_num_threads()<<std::endl;
    
    omp_set_num_threads(3);
    
    #pragma omp parallel
    #pragma omp critical
    std::cout << "Greetings from thread "<< omp_get_thread_num()<<std::endl;
    #pragma omp parallel
    std::cout << omp_get_num_threads();
    
    CreateIndexers();
    CalculateInformationAbstraction();
    //Train();
    std::cout << "DONE!" << std::endl;
};
