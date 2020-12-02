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
#include "Trainer.hpp"
#include "Random.hpp"
//#include "omp.h"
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

    long StrategyInterval = 100;//Math.Max(1, 1000 / Global.NOF_THREADS); ; // bb rounds before updating player strategy (recursive through tree) 10k
    long PruneThreshold = 20000000;// / Global.NOF_THREADS; // bb rounds after this time we stop checking all actions, 200 minutes
    long LCFRThreshold = 20000000;// / Global.NOF_THREADS; // bb rounds when to stop discounting old regrets, no clue what it should be
    long DiscountInterval = 1000000;// / Global.NOF_THREADS; // bb rounds, discount values periodically but not every round, 10 minutes
    long SaveToDiskInterval = 10000000;// / Global.NOF_THREADS;
    long testGamesInterval = 101;// / Global.NOF_THREADS;

    long sharedLoopCounter = 0;

    //LoadFromFile();
    //LoadFromFile_d();

    Trainer* trainer = new Trainer(0);
    trainer->EnumerateActionSpace();
    
    std::cout<<"One step"<<std::endl;

    //Stopwatch stopwatch = new Stopwatch();
    //stopwatch.Start();

    for (int t = 1; t<100000 ; t++) // bb rounds
    {
        //std::cout<<"Currently: "<<t % testGamesInterval<<std::endl;

        if (t % testGamesInterval == 0) // implement progress bar later
        {

            //std::cout<<"Sample games (against self)"<<std::endl;
            for (int z = 0; z < 20; z++)
            {
                trainer->PlayOneGame();
            }

            //Console.WriteLine("Sample games (against baseline)");
            //std::cout << "Sample games (against baseline)" <<std::endl;
            float mainScore = 0.0f;
            for (int x = 0; x < 100; x++) // 100 games not statistically significant
            {
                if (x < 20)
                {
                    mainScore += trainer->PlayOneGame_d(x % 2, true);
                }
                mainScore += trainer->PlayOneGame_d(x % 2, false);
            }
            //WritePlotStatistics((mainScore / 10000) / Global.BB)
            std::cout <<"BBs per hand: "<<(mainScore/10000)/BB<<std::endl;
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

        // discount all infosets (for all players)
        if (t < LCFRThreshold && t % DiscountInterval == 0) // allow only one thread to do discounting
        {
            float d = ((float)t / DiscountInterval) / ((float)t / DiscountInterval + 1);
            trainer->DiscountInfosets(d); //change to len_regret
        }
    }
        
}



int main(int argc, char** argv){
    
//    #pragma omp parallel
//    #pragma omp critical
//    std::cout << "Greetings from thread "<< omp_get_thread_num()<<std::endl;
    
    CreateIndexers();
    //int testcard[] ={51,50,49,3,4,5,6};
    //int s = LookupHand(testcard);
    //HandEvaluator Eval;
    CalculateInformationAbstraction();
    Train();
    std::cout << "DONE!" << std::endl;
};



