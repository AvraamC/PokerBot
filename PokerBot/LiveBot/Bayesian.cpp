//
//  Bayesian.cpp
//  PokerBot live
//
//  Created by Avraam Chatzimichailidis on 25.12.20.
//

#include "Bayesian.hpp"
#include <algorithm>
#include <functional>

unsigned BayesDistr::nChoosek( unsigned n, unsigned k )
{
    if (k > n) return 0;
    if (k * 2 > n) k = n-k;
    if (k == 0) return 1;

    int result = n;
    for( int i = 2; i <= k; ++i ) {
        result *= (n-i+1);
        result /= i;
    }
    return result;
}


unsigned BayesDistr::PrivateHandIndex(int h1, int h2){
    
    if(h2<h1){
        int t = h1;
        h1 = h2;
        h2 = t;
    }
    
    return nChoosek(h2, 2)+nChoosek(h1, 1);
    
}


unsigned BayesDistr::CardIndex(std::vector<int> boardCards,std::vector<int> privateCards){
    
    if(privateCards[1]<privateCards[0]){
        int t = privateCards[0];
        privateCards[0] = privateCards[1];
        privateCards[1] = t;
    }
    int n[2] = {0,0};
    
    for(int i = 0;i<boardCards.size();i++){
        for(int j = 0;j<2;j++){
            if(boardCards[i]<privateCards[j])
                ++n[j];
        }
    }
    
    return nChoosek(privateCards[1]-n[1],2)+nChoosek(privateCards[0]-n[0],1);
    
}

void BayesDistr::GetHoleTranslations(){
    
    holeTranslation.resize(1326, std::vector<unsigned>(2));
    
    unsigned index;
    for(uint8_t p1 =0;p1<51;++p1){
        for(uint8_t p2 = p1+1;p2<52;++p2){
            
            index = PrivateHandIndex(p1, p2);
            std::vector<unsigned> tempVec{p1,p2};
            holeTranslation[index] = tempVec;
        }
    }
}

/*
std::vector<unsigned> BayesDistr::CardUnindex(unsigned index, unsigned M){
    
    unsigned newCurrent = 0;
    unsigned bestCurrent = 0;
    for(int i = M; i<52; ++i){
        newCurrent = nChoosek(i, M);
        if(newCurrent > index)
            break;
        bestCurrent = newCurrent;
    }
    
    if(M==1){
        std::vector<unsigned> cardVec{bestCurrent};
        return cardVec;
    }
    
    std::vector<unsigned> cardVec = CardUnindex(index-nChoosek(bestCurrent, M), M-1);
    cardVec.push_back(bestCurrent);
    
    return cardVec;
}
*/
/*
void BayesDistr::IndexConflicts(){
    
    //what is number of hands?
    //int cardsindeck = 47;
    //int num_hands = cardsindeck*(cardsindeck-1)/2;
    unsigned conflics[1326][1326];
    for(int i = 0;i<1326;++i){
        for(int j = 0;j<1326;++j){
            conflics[i][j]=0;
        }
    }
    
    
    for(int p1 =0;p1<51;++p1){
        for(int p2 = p1+1;p2<52;++p2){
            unsigned hand1 = PrivateHandIndex(p1,p2);
            for(int op1 = p1;op1 <51;++op1){
                for(int op2 = op1+1;op2 <52;++op2){
                    unsigned hand2 = PrivateHandIndex(op1,op2);
                    if(p1==op1 || p1 == op2 || p2 == op1 || p2 == op2){
                        conflics[hand1][hand2] = 1;
                        conflics[hand2][hand1] = 1;//True??
                    }
                }
            }
        }
    }
}
*/

std::vector<std::vector<unsigned>> BayesDistr::IndexConflicts(){
    
    //what is number of hands?
    int num_cards = 52;
    int hands = num_cards*(num_cards-1)/2;
    //int cardsindeck = 47;
    //int num_hands = cardsindeck*(cardsindeck-1)/2;
    std::vector<std::vector<unsigned>> conflics(hands,std::vector<unsigned>(hands,0));
   
    //5 cards
    
    
    for(int p1 =0;p1<num_cards-1;++p1){
        for(int p2 = p1+1;p2<num_cards;++p2){
            unsigned hand1 = PrivateHandIndex(p1,p2);
            for(int op1 = p1;op1 <num_cards-1;++op1){
                for(int op2 = op1+1;op2 <num_cards;++op2){
                    unsigned hand2 = PrivateHandIndex(op1,op2);
                    if(p1==op1 || p1 == op2 || p2 == op1 || p2 == op2){
                        //unsigned hand2 = PrivateHandIndex(op1,op2);
                        conflics[hand1][hand2] = 1;
                        conflics[hand2][hand1] = 1;
                    }
                }
            }
        }
    }
    return conflics;
}

std::vector<float> getProbs(std::vector<int> holeCards, std::vector<int> boardCards, std::vector<std::tuple<int,int, std::string,int>> history_array){
    
    std::vector<std::vector<float>> bothProbs;
    bothProbs.push_back(std::vector<float>());
    bothProbs.push_back(std::vector<float>());
    std::vector<float> multipliedProbs;
    
    
    float probability;
    std::string cardString;
    std::string history_string = "";
    for(auto element:history_array){
        if(std::get<1>(element)==0){
            
            uint8_t cardarray[2];
            cardarray[0]=holeCards[0];
            cardarray[1]=holeCards[1];
            
            
            unsigned long long index = hand_index_last(&indexer_2, cardarray);
            cardString = "P" + std::to_string(index);
        }
        else if (std::get<1>(element)==1)
        { //load flopindices etc again for trainer and delete the OCHS and EMDTable
            uint8_t cardarray[5];
            cardarray[0]=holeCards[0];
            cardarray[1]=holeCards[1];
            
            for(int i = 0;i<3;++i){
                cardarray[2+i] = boardCards.at(i);
            }
            long index = EMDTable::flopIndices[hand_index_last(&indexer_2_3, cardarray)];
            cardString = "F" + std::to_string(index);
        }
        else if (std::get<1>(element)==2)
        {
            uint8_t cardarray[6];
            cardarray[0]=holeCards[0];
            cardarray[1]=holeCards[1];
            
            for(int i = 0;i<4;++i){
                cardarray[2+i] = boardCards.at(i);
            }
            long index = EMDTable::turnIndices[hand_index_last(&indexer_2_4, cardarray)];
            cardString = "T" + std::to_string(index);
        }
        else
        {
            uint8_t cardarray[7];
            cardarray[0]=holeCards[0];
            cardarray[1]=holeCards[1];
            
            for(int i = 0;i<5;++i){
                cardarray[2+i] = boardCards.at(i);
            }
            long index = OCHSTable::riverIndices[hand_index_last(&indexer_2_5, cardarray)];
            cardString = "R" + std::to_string(index);
        }
        
        
        std::string infosetString = history_string + cardString;
        std::map<std::string,Infoset*>::iterator mit = nodeMap.find(infosetString);
        if(mit != nodeMap.end()){
            //mit ist das infoset-> hol dir prob der nächsten action
            Infoset* info = mit->second;
            float* sigma = info->CalculateStrategy();
            probability = sigma[std::get<3>(element)];
        }
        else{
            probability = 0.2; //find good way or remove entirely meta
        }
        
        bothProbs[std::get<0>(element)].push_back(probability);
        
        history_string += std::get<2>(element); //get action
    }
    
    for(int i = 0;i<2;++i){
        float finalProb = 1;
        for(float singleProb : bothProbs[i]){
            finalProb *= singleProb;
        }
        multipliedProbs.push_back(finalProb);
    }
    return multipliedProbs;
    
}

std::vector<std::vector<float>> BayesDistr::BayesHandDistributions(std::vector<int> B,std::vector<std::tuple<int,int, std::string,int>> history_array){
    
    int num_cards = 52;//change to appropriate
    int H = num_cards*(num_cards-1)/2;
    
    std::vector<float> D1(H,0);
    std::vector<float> D2(H,0);
    
    std::vector<float> D1h(H,0);
    std::vector<float> D2h(H,0);
    
    std::vector<int> IndexMap(H,0); //passt des??
    
    std::vector<std::vector<float>> D(H,std::vector<float>(H,0)); //welche größe?
    
    std::vector<std::vector<unsigned>> IC = IndexConflicts();
    
    for(int p1 = 0;p1<51;++p1){
        if(std::find(B.begin(), B.end(), p1) != B.end())
            continue;
        for(int p2 = p1+1;p2<52;++p2){
            if(std::find(B.begin(), B.end(), p2) != B.end())
                continue;
            std::vector<int> holeCards{p1,p2};
            unsigned I = CardIndex(B, holeCards);
            unsigned pI = PrivateHandIndex(p1, p2);
            IndexMap[I] = pI;
            //float prob1 = getP1prob(history,1); //only need this and done
            //float prob2 = getP2Prob(history,2);
            
            std::vector<float> bothProbs = getProbs(holeCards, B, history_array);
            
            D1[I] += bothProbs[0];
            D2[I] += bothProbs[1];
            
            D1h[pI] += bothProbs[0];
            D2h[pI] += bothProbs[1];
            
        }
    }
    
    float sumD1 = 0;
    float sumD2 = 0;
    for(int i = 0;i<H;++i){
        sumD1 += D1[i];
        sumD2 += D2[i];
    }
    
    for(int i = 0;i<H;++i){
        D1[i] /= sumD1;
        D2[i] /= sumD2;
        
        D1h[i] /= sumD1;
        D2h[i] /= sumD2;
    }
    
    p0Distribution = D1h;
    p1Distribution = D2h;
    
    for(int i = 0;i<H;++i){
        for(int j = 0;j<H;++j){
            if(!IC[IndexMap[i]][IndexMap[j]]){
                D[i][j] = D1[i]*D2[j];
            }
            else{
                D[i][j] = 0;
            }
        }
    }
    
    float sumD = 0;
    for(int i = 0;i<H;++i){
        for(int j = 0;j<H;++j){
            sumD += D[i][j];
        }
    }
    
    for(int i = 0;i<H;++i){
        for(int j = 0;j<H;++j){
            D[i][j] /= sumD;
        }
    }
    
    return D;
    
}


void BayesDistr::BayesHandDistributionsLocal(std::vector<int> B,std::vector<std::tuple<int,int, std::string,int>> history_array){
    
    jointDistribution.clear();
    jointDistribution = BayesHandDistributions(B, history_array);
}
