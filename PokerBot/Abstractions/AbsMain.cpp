//
//  AbsMain.cpp
//  PokerBot copy
//
//  Created by Maki Hatz on 01.11.20.
//

#include "AbsMain.hpp"
#include <iostream>
#include <cassert>
#include <cstdlib>
#include "GlobalsAbs.hpp"
#include "OCHS.hpp"
#include "EMDTable.hpp"
#include "Trainer.hpp"
#include "Random.hpp"
#include <stdio.h>
#include <fstream>
//#include "omp.h"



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


void Train()
{
    std::cout << "Starting Monte Carlo Counterfactual Regret Minimization (MCCFRM)..."<<std::endl;

    long StrategyInterval = 1000;//Math.Max(1, 1000 / Global.NOF_THREADS); ; // bb rounds before updating player strategy (recursive through tree) 10k
    long PruneThreshold = 20000000;// / Global.NOF_THREADS; // bb rounds after this time we stop checking all actions, 200 minutes
    long LCFRThreshold = 20000000;// / Global.NOF_THREADS; // bb rounds when to stop discounting old regrets, no clue what it should be
    long DiscountInterval = 100000;// / Global.NOF_THREADS; // bb rounds, discount values periodically but not every round, 10 minutes
    long SaveToDiskInterval = 100000;// / Global.NOF_THREADS;
    long testGamesInterval = 100000;// / Global.NOF_THREADS;

    long sharedLoopCounter = 0;

    //LoadFromFile();
    //LoadFromFile_d();

    Trainer* trainer = new Trainer(0);
    //trainer->EnumerateActionSpace();
    
    std::cout<<"One step"<<std::endl;
    
    LoadFromFile();

    //Stopwatch stopwatch = new Stopwatch();
    //stopwatch.Start();

    for (int t = 0; t<100000000 ; t++) // bb rounds
    {
        if(t%1000==0)
        std::cout<<"Currently: "<<t <<std::endl;

        if (t % testGamesInterval == 0) // implement progress bar later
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
        }
        for (int traverser = 0; traverser < nofPlayers; traverser++) // traverser
        {
            if (t % StrategyInterval == 0)
            {
                //std::cout<<"UpdateStrategy(traverser)"<<std::endl;
                trainer->UpdateStrategy(traverser);
            }
            if (t > PruneThreshold)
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
        if (t % SaveToDiskInterval == 0) // allow only one thread to do saving
        {
            SaveToFile();
        }
        // discount all infosets (for all players)
        if (t < LCFRThreshold && t % DiscountInterval == 0) // allow only one thread to do discounting
        {
            float d = ((float)t / DiscountInterval) / ((float)t / DiscountInterval + 1);
            trainer->DiscountInfosets(d); //change to len_regret
        }
    }
        
}


int main(int argc, char** argv){
    
    //#pragma omp parallel
    //#pragma omp critical
    //std::cout << "Greetings from thread "<< omp_get_thread_num()<<std::endl;
    
    CreateIndexers();
    //int testcard[] ={51,50,49,3,4,5,6};
    //int s = LookupHand(testcard);
    //HandEvaluator Eval;
    CalculateInformationAbstraction();
    Train();
    std::cout << "DONE!" << std::endl;
};



