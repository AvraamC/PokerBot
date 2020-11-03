//
//  create_ochs.cpp
//  PokerBot
//
//  Created by Maki Hatz on 08.10.20.
//

#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include <stdbool.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>
#include <fstream>
#include <chrono>
#include "create_ochs.hpp"
#include "EMD/wasserstein.h"
//#include "../Evaluator/test.cpp"
extern "C"{
#include "Isomorphisms/hand_index.h"

}
int HR[32487834];
int LookupHand(int* pCards)
{
    int p = HR[53 + *pCards++];
    p = HR[p + *pCards++];
    p = HR[p + *pCards++];
    p = HR[p + *pCards++];
    p = HR[p + *pCards++];
    p = HR[p + *pCards++];
    return HR[p + *pCards++];
}

static uint_fast32_t nth_bit(uint64_t used, uint8_t bit);

static uint8_t nth_bit_[1<<16][16];
static void __attribute__((constructor)) nth_bit_ctor() {
  for(uint_fast32_t i=0; i<1<<16; ++i) {
    for(uint_fast32_t j=0, set=i; set; ++j, set&=set-1) {
      nth_bit_[i][j] = __builtin_ctz(set);
    }
  }
}

static uint_fast32_t nth_bit(uint64_t used, uint8_t bit) {
  for(uint_fast32_t i=0; i<4; ++i) {
    uint_fast32_t pop = __builtin_popcount(used&0xffff);
    if (pop > bit) {
      return 16*i + nth_bit_[used&0xffff][bit];
    } else {
      used >>= 16;
      bit   -= pop;
    }
  }
  return UINT_FAST32_MAX;
}

//prob need reverse of this too
int kantor(int c1,int c2,int N){
    //return (c1+c2)*(c1+c2+1)/2+c2;
    return (2*c1*N-c1*c1-3*c1+2*c2-2)/2;
};

struct Kant_nums{
    int x;
    int y;
};

Kant_nums reverse_kantor(int kant_num){
    int w = int(std::floor(std::sqrt(8*kant_num+1)-1)/2);
    int t = (w*w+w)/2;
    Kant_nums knum;
    knum.y = kant_num-t;
    knum.x = w-knum.y;
    return knum;
};

int real_reverse(int R,int N){
    float a = (2*N-3 - std::sqrt((2*N-3)*(2*N-3)+8*(1-R)))/2;
    //std::cout << a <<std::sqrt((2*N-3)*(2*N-3)+8*(1-R)) <<std::endl;
    return int(a);
};

std::ostream& dump(std::ostream &o, const Kant_nums& p)
{
    return o << "x: " << p.x << "\ty: " << p.y << std::endl;
}

std::ostream& operator << (std::ostream& os, Kant_nums& rhs)    //Overloaded operator for '<<'{                                                                                    //for struct output
{
    os << rhs.x
       << ","
       << rhs.y;
    return os;

}


void river_calc(float *ehsarray,int *publiccardss){

    int publiccards[5];
    int ehscards[7];
    for(int eh_ind=0;eh_ind<5;eh_ind++){
        ehscards[eh_ind+2]=publiccardss[eh_ind];
        publiccards[eh_ind]=publiccardss[eh_ind];
    };
    std::vector<int> remaining_river_deck(47);


    int newfill = 0;
    for(int fillind = 0;fillind<52;fillind++){
        if(std::find(std::begin(publiccards), std::end(publiccards), fillind) != std::end(publiccards)){
            continue;
        };
        
        remaining_river_deck[newfill] = fillind;
        newfill++;
        
    };

    uint num_cards = remaining_river_deck.size();
    const uint num_matrows = num_cards*(num_cards-1)/2;
    const uint div_factor = (num_cards-2)*(num_cards-3);

    static uint tranlate_cards[1081][2];

    int matindex = 0;
    for(int car1=0;car1<num_cards-1;car1++){
        for(int car2=car1+1;car2<num_cards;car2++){
            matindex = kantor(car1,car2,num_cards);
            tranlate_cards[matindex][0] = remaining_river_deck[car1];
            tranlate_cards[matindex][1] = remaining_river_deck[car2];
        };};

    static int evalmat[1081][1081];
    int carindex_i;
    int carindex_j;
    for(int car1=0;car1<num_cards-1;car1++){
        for(int car2=car1+1;car2<num_cards;car2++){
            carindex_i = kantor(car1,car2,num_cards);

            ehscards[0]=remaining_river_deck[car1];
            ehscards[1] = remaining_river_deck[car2];
            
            uint p1val = LookupHand(ehscards); //eig zero and save value to compare
            
            for(int ocar1 = car1+1;ocar1<num_cards-1;ocar1++){
                for(int ocar2=ocar1+1;ocar2<num_cards;ocar2++){
                    if(ocar2==car2 || ocar1 == car2){
                        continue;
                    }
                    else{
                        carindex_j = kantor(ocar1,ocar2,num_cards);
                        ehscards[0]=remaining_river_deck[ocar1];
                        ehscards[1] = remaining_river_deck[ocar2];
                        uint p2val = LookupHand(ehscards);
                        if(p1val > p2val){
                            evalmat[carindex_i][carindex_j] = 2;}
                        else if(p1val == p2val){
                            evalmat[carindex_i][carindex_j] = 1;}
                        else{evalmat[carindex_i][carindex_j] = -2;};
                    };
                };
            };
        };
    };

    int ehsarray_ind;
    int eval_val;
    for(int sumind = 0;sumind<num_matrows;sumind++){
        int sum = 0;
        for(int matind_i=sumind+1;matind_i<num_matrows;matind_i++){
            eval_val = evalmat[sumind][matind_i];
            if(eval_val==-2)
                continue;
            sum+=eval_val;
        };
        for(int matind_j=0;matind_j<sumind;matind_j++){
            if(evalmat[matind_j][sumind]==2)
                continue;
            if(evalmat[matind_j][sumind]==-2){
                sum+=2;
                continue;};
            sum+=evalmat[matind_j][sumind];
        }
        ehsarray_ind = kantor(tranlate_cards[sumind][0],tranlate_cards[sumind][1],52);
        ehsarray[ehsarray_ind] = float(sum)/div_factor;
    };
    
};



int main(int argc, char** argv){
    
    /*
    for(int r_id=0;r_id<15;r_id++){
    int res = real_reverse(r_id, 6);
        std::cout << r_id<<" " << res <<std::endl;};
    */
    memset(HR, 0, sizeof(HR));
    FILE * fin = fopen("/Users/Maki/Desktop/Poker/Github/PokerBot/PokerBot/Evaluator/HandRanks.dat", "rb");
    if (!fin)
        return 0;
    size_t bytesread = fread(HR, sizeof(HR), 1, fin);    // get the HandRank Array
    fclose(fin);
    
    hand_indexer_t flop_hand_indexer;
    hand_index_t index_flophand;
    assert(hand_indexer_init(1, (uint8_t[]){5}, &flop_hand_indexer));
    
    uint_fast32_t total_cards = 0; for(uint_fast32_t i=0; i<flop_hand_indexer.rounds; ++i) {
      total_cards += flop_hand_indexer.cards_per_round[i];
    }
    uint_fast32_t permutations = 1; for(uint_fast32_t i=0; i<total_cards; ++i) {
      permutations *= CARDS-i;
    }
    
    //hand_indexer_t pre_hand_indexer;
    //hand_indexer_t onlyflop_hand_indexer;
    //assert(hand_indexer_init(1, (uint8_t[]){2}, &pre_hand_indexer));
    //assert(hand_indexer_init(1, (uint8_t[]){3}, &onlyflop_hand_indexer));
    
    //int EHS_value;
    /*
    int publiccards[5]={21,42,10,3,4};
    int ehscards[7]={0,0,21,42,10,3,4};
     */
    void river_calc(float *ehsarray,int *publiccardss);
    
    int publiccards[5]={35,39,43,5,0};
    //int ehscards[7]={0,0,35,39,43,5,0};
    float full_ehsarray[1326];
    for(int l=0;l<1326;l++){
        full_ehsarray[l]=0;
    };
    river_calc(full_ehsarray,publiccards);
    
    for(int l=0;l<1326;l++){
        std::cout<< full_ehsarray[l]<< std::endl;
    };
    
    hand_indexer_t final_river_indexer;
    //assert(hand_indexer_init(1, (uint8_t[]){5}, &final_river_indexer));
    assert(hand_indexer_init(3, (uint8_t[]){3,1,1}, &final_river_indexer));
    //assert(hand_indexer_init(4, (uint8_t[]){2, 3, 1, 1}, &final_river_indexer));
    
    uint8_t cards_uncovered_river[5];
    for(int river_loop= 0;river_loop<final_river_indexer.round_size[2];river_loop++){
        auto start = std::chrono::high_resolution_clock::now();
        std::cout << river_loop << std::endl;
        hand_unindex(&final_river_indexer, 3, river_loop, cards_uncovered_river);
        for(int pop=0;pop<5;pop++)
        publiccards[pop] = int(cards_uncovered_river[pop]);
        river_calc(full_ehsarray,publiccards);
        auto stop = std::chrono::high_resolution_clock::now();
        //auto duration = duration_cast<std::chrono::microseconds>(stop - start);
        auto duration_hours = duration_cast<std::chrono::milliseconds>(stop - start);
        auto total_time = duration_hours.count()*final_river_indexer.round_size[2];
        std::cout << "Time taken by function: "<< total_time/3600000 << " hours" << std::endl;
    };
    std::cout << "done" << std::endl;
    /*
    //std::vector<uint> ehscards{11,12,21,42,10,3,4};
    std::vector<int> remaining_river_deck(47);
    //std::vector<int> remaining_river_deck(5);
    
    
    int newfill = 0;
    for(int fillind = 0;fillind<52;fillind++){
        if(std::find(std::begin(publiccards), std::end(publiccards), fillind) != std::end(publiccards)){
            continue;
        };
        
        remaining_river_deck[newfill] = fillind;
        newfill++;
        
    };

    uint num_cards = remaining_river_deck.size();
    const uint num_matrows = num_cards*(num_cards-1)/2;
    const uint div_factor = (num_cards-2)*(num_cards-3);
    
    static uint tranlate_cards[num_matrows][2];
    
    int matindex = 0;
    for(int car1=0;car1<num_cards-1;car1++){
        for(int car2=car1+1;car2<num_cards;car2++){
            matindex = kantor(car1,car2,num_cards);
            tranlate_cards[matindex][0] = remaining_river_deck[car1];
            tranlate_cards[matindex][1] = remaining_river_deck[car2];
        };};
    
    static int evalmat[1081][1081];
    int carindex_i;
    int carindex_j;
    for(int car1=0;car1<num_cards-1;car1++){
        for(int car2=car1+1;car2<num_cards;car2++){
            carindex_i = kantor(car1,car2,num_cards);

            ehscards[0]=remaining_river_deck[car1];
            ehscards[1] = remaining_river_deck[car2];
            
            //evalmat[carindex_i][carindex_i] =LookupHand(ehscards);
            uint p1val = LookupHand(ehscards); //eig zero and save value to compare
            
            for(int ocar1 = car1+1;ocar1<num_cards-1;ocar1++){
                for(int ocar2=ocar1+1;ocar2<num_cards;ocar2++){
                    //int rcar1 =remaining_river_deck[ocar1];
                    //int rcar2 =remaining_river_deck[ocar2];
                    if(ocar2==car2 || ocar1 == car2){
                        //carindex_j = kantor(ocar1,ocar2,num_cards);
                        //evalmat[carindex_i][carindex_j] = 3; //eig kommentiert
                        continue;
                    }
                    else{
                        carindex_j = kantor(ocar1,ocar2,num_cards);
                        ehscards[0]=remaining_river_deck[ocar1];
                        ehscards[1] = remaining_river_deck[ocar2];
                        //evalmat[carindex_i][carindex_j] = 1;
                        uint p2val = LookupHand(ehscards);
                        //evalmat[carindex_i][carindex_j] =LookupHand(ehscards);
                        if(p1val > p2val){
                            evalmat[carindex_i][carindex_j] = 2;}
                        else if(p1val == p2val){
                            evalmat[carindex_i][carindex_j] = 1;}
                        else{evalmat[carindex_i][carindex_j] = -2;};
                    };
                };
            };
        };
    };
    

    
    for(int mm=0;mm<num_matrows;mm++){
    for(int nn=0;nn<num_matrows;nn++){
    std::cout << evalmat[mm][nn]<< " ";
    };
    std::cout<<std::endl;};
    
    int eval_val;
    for(int sumind = 0;sumind<num_matrows;sumind++){
        int sum = 0;
        for(int matind_i=sumind+1;matind_i<num_matrows;matind_i++){
            eval_val = evalmat[sumind][matind_i];
            if(eval_val==-2)
                continue;
            sum+=eval_val;
        };
        for(int matind_j=0;matind_j<sumind;matind_j++){
            if(evalmat[matind_j][sumind]==2)
                continue;
            if(evalmat[matind_j][sumind]==-2){
                sum+=2;
                continue;};
            sum+=evalmat[matind_j][sumind];
            //sum+=evalmat[matind_j][sumind];
        };
        std::cout << "Index " << tranlate_cards[sumind][0]<<","<< tranlate_cards[sumind][1] << ": " << float(sum)/div_factor <<std::endl;
    };
        
    
     */
    /*get 5 hand indexer
    go through all own(1081) and opp hands (990)
    for c1=0->len(cards)-1 in own hands:
      for c2=c1+1->len in own hands:
      i = indexthem(c1,c2)
      mat[i][i] = EHS[c1,c2]
      
      for oc1 = c1+1->len(cards)-1:
        for oc2=oc1+1->len(cards):
            if oc2 == c2:
               j = indexthem(oc1,oc2)
               mat[i][j] = 0
            else:
                j = indexthem(oc1,oc2) //KANN NICHT C1 SEIN ODER??
                mat[i][j] = EHS(oc1,oc2)
    */
    hand_index_t size  = flop_hand_indexer.round_size[flop_hand_indexer.rounds-1];
    //uint_fast32_t * seen = calloc(size, sizeof(uint_fast32_t));
    uint_fast32_t* seen = new uint_fast32_t[size];
    assert(seen);
    
    uint8_t cardss[5]; assert(total_cards <= 5);
    for(uint64_t i=0; i<permutations; ++i) {
      uint64_t p = i, used = 0;
      for(uint_fast32_t j=0; j<total_cards; ++j) {
        cardss[j] = nth_bit(~used, p%(CARDS-j)); p /= CARDS-j;
        used    |= 1ull<<cardss[j];
      }

      hand_index_t index = hand_index_last(&flop_hand_indexer, cardss);
      assert(index < size);
      ++seen[index];
    }

    static uint8_t PublicFlopHands[1755][3];
    static uint T[1755][5000]; //Transition Table
    
    hand_indexer_t preflop_indexer;
    hand_indexer_t justflop_indexer;
    hand_indexer_t ninecard;
    hand_indexer_state_t hand_state;
    hand_indexer_state_t hand_state_riv;
    assert(hand_indexer_init(1, (uint8_t[]){2}, &preflop_indexer));
    assert(hand_indexer_init(1, (uint8_t[]){3}, &justflop_indexer));
    printf("madeit");
    uint_fast32_t round = preflop_indexer.round_size[0];
    std::cout << round << std::endl;
    uint8_t cards[2] = {23,42};
    
    hand_indexer_state_init(&preflop_indexer, &hand_state);
    hand_index_next_round(&preflop_indexer, cards, &hand_state);
    hand_index_t indexx = hand_index_last(&preflop_indexer, cards);
    
    std::cout << unsigned(preflop_indexer.cards_per_round[0]) << std::endl;
    std::cout << unsigned(preflop_indexer.rounds) << std::endl;
    std::cout << unsigned(preflop_indexer.round_start[0]) << std::endl;
    std::cout << unsigned(preflop_indexer.configurations[0]) << std::endl;
    std::cout << unsigned(preflop_indexer.permutations[0]) << std::endl;
    std::cout << unsigned(preflop_indexer.round_size[0]) << std::endl;
    std::cout << unsigned(*(preflop_indexer.permutation_to_configuration)[0]) << std::endl;
    std::cout << unsigned(*(preflop_indexer.permutation_to_pi)[0]) << std::endl;
    std::cout << unsigned(*(preflop_indexer.configuration_to_equal)[0]) << std::endl;
    std::cout << "Now here" << std::endl;
    
    hand_indexer_t river_indexer;
    uint8_t cards_riv[7] = {23,42,22,11,10,31,2};
    assert(hand_indexer_init(4, (uint8_t[]){2, 3, 1, 1}, &river_indexer));
    std::cout << "Now here" << std::endl;
    //hand_index_t indext = hand_index_next_round(&river_indexer, cards_riv, &hand_state_riv);
    std::cout << "Now here" << std::endl;
    hand_index_t index = hand_index_last(&river_indexer, cards_riv);
    
    uint8_t cards_uncovered[7];
    
    
    
    for(int k= 0;k<100;k++){
    hand_unindex(&river_indexer, 3, k, cards_uncovered);
    
    std::cout <<""<<std::endl;
    for(int i = 0; i<7;i++){
        std::cout <<unsigned(cards_uncovered[i])<< ", ";
    }
    };
    
    
    uint8_t cards_uncovered_flop[3];
    for(int l = 0;l<justflop_indexer.round_size[0];l++){
        hand_unindex(&justflop_indexer, 0, l, cards_uncovered_flop);
        for(int h =0;h<3;h++)
        PublicFlopHands[l][h]=cards_uncovered_flop[h];
    };
    
    
    uint8_t flop_and_hand_cards[5];
    for(int l = 0;l<1755;l++){
        auto flop_inds = PublicFlopHands[l];
        //for(int j=0;j<3;j++)
        //std::cout<<unsigned(flop_inds[j])<< std::endl;
        std::sort(flop_inds,flop_inds+3);
        std::vector<int> itercards;
        for(int m=0;m<52;m++)
        itercards.push_back(m);
        
        for(int r=2;r>-1;r--){
        itercards.erase(itercards.begin()+unsigned(flop_inds[r]));
            flop_and_hand_cards[r] = flop_inds[r];
        };
        for(int c1=0;c1<48;c1++){
            //std::cout << c1 << std::endl;
            for(int c2 = c1+1;c2<49;c2++){
                flop_and_hand_cards[3] = itercards[c1];
                flop_and_hand_cards[4] = itercards[c2];
                index_flophand = hand_index_last(&flop_hand_indexer, flop_and_hand_cards);
                T[l][0] += 1;
            };
        };
        //vMyValues.erase(vMyValues.begin() + vMyIndexes[i])
        
        
    };
    
    
    assert(hand_indexer_init(1, (uint8_t[]){2}, &preflop_indexer));
    assert(hand_indexer_init(1, (uint8_t[]){5}, &ninecard));
    uint8_t cards_ninecard[5];
    uint8_t holes[2];
    uint8_t holes_opp[2];
    int lookupcards[7];
//int lookupcards_opp[7];
    for(int p = 0;p<preflop_indexer.round_size[0]-1;p++){
        hand_unindex(&preflop_indexer, 0, p, holes);
        for(int h =0;h<2;h++)
            lookupcards[h] = int(holes[h]);
            for(int l = 0;l<ninecard.round_size[0];l++){
                hand_unindex(&ninecard, 0, l, cards_ninecard);
                for(int h =0;h<5;h++){
                    lookupcards[h+2] = int(cards_ninecard[h]);
            //lookupcards_opp[h] = int(cards_ninecard[h+2]);
        //std::cout << unsigned(cards_ninecard[h]) << " ";
                };
        int valve = LookupHand(lookupcards);
        //int valve_opp = LookupHand(lookupcards_opp);
        //std::cout << valve <<std::endl;
                for(int p_opp = p+1;p_opp<preflop_indexer.round_size[0];p_opp++){
                    hand_unindex(&preflop_indexer, 0, p_opp, holes_opp);
                    for(int h =0;h<2;h++)
                        lookupcards[h] = int(holes_opp[h]);
                    int valve_opp =LookupHand(lookupcards);
                };
                
    };
        std::cout << "fertig " <<p<<std::endl;
    };
    std::cout << "fertig" <<std::endl;
    std::cout << "a" <<std::endl;
    //cycle through 169 hand-isomorphisms of private hands
    //cycle through all 7 card isomorphisms having those 2 private cards (weight accordingly) wie geht des
    //cycle through all remaining opponent hands and get EHS (geht das effizient mit isomorphisms?)
    //add EHS into array or even store to file to further process the data
    //create histogram with 500 bins and save it to file
    //use histograms with EMD to cluster them together using k-means
    //create lookup table for later use
    
}

