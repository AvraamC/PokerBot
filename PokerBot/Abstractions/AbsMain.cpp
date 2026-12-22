//
//  AbsMain.cpp
//  PokerBot copy
//
//  Created by Avraam Chatzimichailidis on 01.11.20.
//

#include "AbsMain.hpp"
#include <iostream>
#include <cassert>
#include "GlobalsAbs.hpp"
#include "OCHS.hpp"
#include "EMDTable.hpp"
#include "Trainer.hpp"
#include "Random.hpp"
#include <stdio.h>
#include <fstream>
#include "omp.h"
#include <chrono>

void SaveToFile(){
    
    std::cout <<"Saving you Dawg! " <<std::endl;
    
    std::ofstream outfile("myfile.binary", std::ofstream::binary);
    
    for(auto& element : nodeMap){
        std::string keyMap = element.first;
        Infoset* infoset = element.second;
        
        if(infoset->regret == nullptr)
            continue;
        
        size_t size = keyMap.size();
        
        outfile.write(reinterpret_cast<char *>(&size),sizeof(size));
        outfile.write(reinterpret_cast<const char*>(keyMap.c_str()),size);
        int lenreg = infoset->len_regret;
        outfile.write(reinterpret_cast<const char *>(&lenreg),sizeof(lenreg));
        outfile.write((char *)infoset->regret,sizeof(int)*lenreg);
        outfile.write((char *)infoset->actionCounter,sizeof(int)*lenreg);
    }

    outfile.close();

}

                  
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


void Train()
{
    std::cout << "Starting Monte Carlo Counterfactual Regret Minimization (MCCFRM)..."<<std::endl;

    long StrategyInterval = std::max(1, 1000 / NOF_THREADS); // bb rounds before updating player strategy (recursive through tree) 10k
    long PruneThreshold = 20000000/ NOF_THREADS; // bb rounds after this time we stop checking all actions, 200 minutes
    long LCFRThreshold = 20000000/ NOF_THREADS; // bb rounds when to stop discounting old regrets, no clue what it should be
    long DiscountInterval = 100000/ NOF_THREADS; // bb rounds, discount values periodically but not every round, 10 minutes
    long SaveToDiskInterval = 100000/NOF_THREADS;
    long testGamesInterval = 100000/ NOF_THREADS;

    long sharedLoopCounter = 0;

    //LoadFromFile();
    //LoadFromFile_d();
    LoadFromFile();
    
    //Trainer* trainer = new Trainer(0);
    //trainer->EnumerateActionSpace();
    
    #pragma omp parallel shared(sharedLoopCounter)//default(shared)
    {

    Trainer* trainer = new Trainer(omp_get_thread_num());
    //trainer->EnumerateActionSpace();
    
    std::cout<<"One step"<<std::endl;
    
    
        
    //Stopwatch stopwatch = new Stopwatch();
    //stopwatch.Start();
    auto t1 = std::chrono::high_resolution_clock::now();
    #pragma omp for //private(trainer)
    for (int t = 1; t<100000000 ; t++) // bb rounds
    {
        ++sharedLoopCounter;
        //std::cout <<omp_get_thread_num() <<": I'm hitting run: "<< t << std::endl;
        if(sharedLoopCounter%1000==0)
        std::cout<<"Currently: "<<sharedLoopCounter <<std::endl;

        if (t % testGamesInterval == 0 && omp_get_thread_num()==0) // implement progress bar later
        {

            //std::cout<<"Sample games (against self)"<<std::endl;
            trainer->PrintStatistics((long)t);
            for (int z = 0; z < 20; z++)
            {
                trainer->PlayOneGame();
            }

            //Console.WriteLine("Sample games (against baseline)");
            //std::cout << "Sample games (against baseline)" <<std::endl;
            float mainScore = 0.0f;
            for (int x = 0; x < 100; x++) // 100 games not statistically significant
            {
                mainScore += trainer->PlayOneGame_d(x % 2, false);
            }
            //WritePlotStatistics((mainScore / 10000) / Global.BB)
            std::cout <<"BBs per hand: "<<(mainScore/100)/BB*100<<std::endl;
            //Console.WriteLine("BBs per hand: {0}", (mainScore / 10000) / Global.BB);

            //Console.WriteLine("Iterations per second: {0}", 1000 * sharedLoopCounter / (stopwatch.ElapsedMilliseconds + 1));
            //Console.WriteLine();
            auto t2 = std::chrono::high_resolution_clock::now();

            auto duration = std::chrono::duration_cast<std::chrono::seconds>( t2 - t1 ).count();

            std::cout << "Took total of: " << duration;
        }
        for (int traverser = 0; traverser < nofPlayers; traverser++) // traverser
        {
            if (t % StrategyInterval == 0 && omp_get_thread_num()==0)
            {
                //std::cout<<"UpdateStrategy(traverser)"<<std::endl;
                trainer->UpdateStrategy(traverser);
            }
            if (sharedLoopCounter > PruneThreshold)
            {
                float q = RandomGen::shared_instance().NextFloat();
                if (q < 0.05)
                {
                    std::cout<<"First TraverseMCCFR(traverser, t)"<<std::endl;
                    trainer->TraverseMCCFR(traverser, t);
                }
                else
                {
                    std::cout<<"TraverseMCCFRPruned(traverser)"<<std::endl;
                    trainer->TraverseMCCFRPruned(traverser);
                }
            }
            else
            {
                //std::cout<<"TraverseMCCFR(traverser, t)"<<std::endl;
                trainer->TraverseMCCFR(traverser, t);
                //std::cout<<"Done with this shizz"<<std::endl;
            }
        }
        /*
        if (t % SaveToDiskInterval == 0 && index == 0) // allow only one thread to do saving
        {
            std::cout<<"Saving nodeMap to disk disabled!"<<std::endl;
            //SaveToFile();
        }
         */
        if (t % SaveToDiskInterval == 0 && omp_get_thread_num()==0) // allow only one thread to do saving
        {
            SaveToFile();
        }
        // discount all infosets (for all players)
        if (t < LCFRThreshold && t % DiscountInterval == 0 && omp_get_thread_num()==0) // allow only one thread to do discounting
        {
            float d = ((float)t / DiscountInterval) / ((float)t / DiscountInterval + 1);
            trainer->DiscountInfosets(d); //change to len_regret
        }
    }

    }
}


int main(int argc, char** argv){
    

    #pragma omp parallel
    #pragma omp critical
    std::cout << "Greetings from thread "<< omp_get_thread_num()<<"/"<< omp_get_num_threads()<<std::endl;
    
    omp_set_num_threads(NOF_THREADS);
    
    #pragma omp parallel
    #pragma omp critical
    std::cout << "Greetings from thread "<< omp_get_thread_num()<<std::endl;
    #pragma omp parallel
    std::cout << omp_get_num_threads();
    
    CreateIndexers();
    CalculateInformationAbstraction();
    Train();
    std::cout << "DONE!" << std::endl;
};



