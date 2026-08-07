//
//  EvalMain.cpp
//  PokerBot
//
//  Usage:  lbr [hands] [seed]
//
//  Runs the harness self-checks first (they need no data files), then, if the
//  abstraction tables and a blueprint are present, measures LBR against the blueprint.
//

#include "Agent.hpp"
#include "LBR.hpp"
#include "Match.hpp"
#include "../Abstractions/GlobalsAbs.hpp"
#include "../Abstractions/OCHS.hpp"
#include "../Abstractions/EMDTable.hpp"
#include <cassert>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sys/stat.h>

static bool FileExists(const char* p){
    struct stat st;
    return stat(p, &st) == 0;
}

// Same loader the trainer uses.
static void LoadBlueprint(const char* path){
    std::ifstream infile(path, std::ifstream::binary);
    if(!infile) return;

    std::string str;
    size_t size;
    int lenact;
    long loaded = 0;

    while(infile.peek()!=EOF){
        infile.read(reinterpret_cast<char *>(&size), sizeof(size));
        if(!infile) break;
        str.resize(size);
        infile.read(reinterpret_cast<char *>(&str[0]), size);
        infile.read(reinterpret_cast<char *>(&lenact), sizeof(lenact));
        if(!infile || lenact <= 0 || lenact > 64) break;

        Infoset* infoset = new Infoset(lenact);
        infile.read((char *)infoset->regret, sizeof(float)*lenact);
        infile.read((char *)infoset->actionCounter, sizeof(float)*lenact);
        nodeMap[str] = infoset;
        ++loaded;
    }
    std::cout << "Loaded " << loaded << " infosets from " << path << std::endl;
}

static void CreateIndexersForEval(){
    if(!hand_indexer_init(1, (uint8_t[]){2}, &indexer_2))            { std::cout<<"indexer_2 failed\n";    std::exit(EXIT_FAILURE);}
    if(!hand_indexer_init(2, (uint8_t[]){2,3}, &indexer_2_3))        { std::cout<<"indexer_2_3 failed\n";  std::exit(EXIT_FAILURE);}
    if(!hand_indexer_init(2, (uint8_t[]){2,4}, &indexer_2_4))        { std::cout<<"indexer_2_4 failed\n";  std::exit(EXIT_FAILURE);}
    if(!hand_indexer_init(2, (uint8_t[]){2,5}, &indexer_2_5))        { std::cout<<"indexer_2_5 failed\n";  std::exit(EXIT_FAILURE);}
    if(!hand_indexer_init(3, (uint8_t[]){2,5,2}, &indexer_2_5_2))    { std::cout<<"indexer_2_5_2 failed\n";std::exit(EXIT_FAILURE);}
    if(!hand_indexer_init(3, (uint8_t[]){2,3,1}, &indexer_2_3_1))    { std::cout<<"indexer_2_3_1 failed\n";std::exit(EXIT_FAILURE);}
    if(!hand_indexer_init(4, (uint8_t[]){2,3,1,1}, &indexer_2_3_1_1)){ std::cout<<"indexer_2_3_1_1 failed\n";std::exit(EXIT_FAILURE);}
}

int main(int argc, char** argv){

    const long hands = (argc > 1) ? std::atol(argv[1]) : 20000;
    const unsigned seed = (argc > 2) ? unsigned(std::atol(argv[2])) : 12345u;

    // Showdowns go through the 2+2 evaluator, so every match needs the lookup table.
    if(!FileExists("./Evaluator/HandRanks.dat")){
        std::cout << "./Evaluator/HandRanks.dat missing. Run gentable and put the file in"
                  << " ./Evaluator/ before running this." << std::endl;
        return 1;
    }

    std::cout << "=== harness self-checks (" << hands << " hands, seed " << seed << ") ===" << std::endl;
    std::cout << "known answers, see the analytic derivation in the README" << std::endl << std::endl;

    // A player mirroring itself must break even, and rewards must be zero-sum.
    {
        CallAgent a, b;
        MatchResult r = PlayMatch(a, b, hands, seed);
        PrintResult(r, "always-call", "always-call");
    }
    {
        RandomAgent a(seed), b(seed+1);
        MatchResult r = PlayMatch(a, b, hands, seed);
        PrintResult(r, "random", "random");
    }
    // Folding at every opportunity must lose.
    {
        FoldAgent a; CallAgent b;
        MatchResult r = PlayMatch(a, b, hands, seed);
        PrintResult(r, "always-fold", "always-call");
    }
    {
        FoldAgent a; RaiseAgent b;
        MatchResult r = PlayMatch(a, b, hands, seed);
        PrintResult(r, "always-fold", "always-raise");
    }

    std::cout << std::endl << "=== LBR ===" << std::endl;
    {
        LBRAgent lbr(seed, 200, 0.f);
        CallAgent station;
        MatchResult r = PlayMatch(lbr, station, hands, seed);
        PrintResult(r, "LBR", "always-call");
    }
    {
        LBRAgent lbr(seed, 200, 0.f);
        RandomAgent rnd(seed+7);
        MatchResult r = PlayMatch(lbr, rnd, hands, seed);
        PrintResult(r, "LBR", "random");
    }

    // Against the blueprint - this is the number that actually matters. It needs the
    // abstraction tables (for the infoset keys) and a trained myfile.binary.
    const bool haveTables = FileExists("./EMDFlopTable.txt") && FileExists("./EMDTurnTable.txt")
                         && FileExists("./OCHSRiverClusters.txt");
    const bool haveBlueprint = FileExists("myfile.binary");

    std::cout << std::endl << "=== LBR vs blueprint ===" << std::endl;
    if(!haveTables || !haveBlueprint){
        std::cout << "need the abstraction tables and myfile.binary in the working dir"
                  << " (tables: " << (haveTables?"yes":"no")
                  << ", blueprint: " << (haveBlueprint?"yes":"no") << "). Skipping."
                  << std::endl;
        return 0;
    }

    CreateIndexersForEval();
    { OCHSTable ochs; EMDTable emd; }   // loads the tables from disk
    LoadBlueprint("myfile.binary");

    LBRAgent lbr(seed, 200, 0.f);
    BlueprintAgent bp(seed+3);
    MatchResult r = PlayMatch(lbr, bp, hands, seed);

    const long dec = bp.Decisions();
    const long inf = bp.InformedDecisions();
    const double pct = dec ? 100.0*double(inf)/double(dec) : 0.0;

    std::cout << "  blueprint had a real strategy in " << inf << " of " << dec
              << " decisions (" << pct << "%)" << std::endl;

    if(inf > 0){
        // Diagnostic: same blueprint, but postflop uses regret matching instead of
        // playing uniformly at random. Isolates how much of the exploitability above
        // is the random tail rather than the strategy.
        LBRAgent lbr2(seed, 200, 0.f);
        BlueprintAgent bpRM(seed+3, /*regretFallback=*/true);
        MatchResult r2 = PlayMatch(lbr2, bpRM, hands, seed);
        PrintResult(r,  "LBR", "blueprint");
        PrintResult(r2, "LBR", "blueprint+rm");
        // bpRM plays differently and therefore reaches different states, so its own
        // decision counts are the only ones these numbers can be compared against.
        std::cout << "  +rm: " << bpRM.InformedDecisions() << " avg-strategy + "
                  << bpRM.FallbackDecisions() << " regret-matched = "
                  << (bpRM.InformedDecisions() + bpRM.FallbackDecisions())
                  << " of " << bpRM.Decisions() << " decisions informed" << std::endl;

        // Our LBR assumes the opponent never folds, so it only ever value-bets and
        // never bluffs. That is exactly right against always-call, but it makes LBR a
        // weak exploiter against anything that folds - weak enough to lose. Sweeping
        // the assumed fold equity and taking the best is still a valid lower bound.
        std::cout << std::endl << "  fold-equity sweep against blueprint+rm:" << std::endl;
        double best = r2.mbbPerGame; double bestFE = 0.0;
        for(float fe : {0.15f, 0.30f, 0.50f}){
            LBRAgent l(seed, 200, fe);
            BlueprintAgent b2(seed+3, true);
            MatchResult rr = PlayMatch(l, b2, hands, seed);
            std::printf("    assumed fold equity %.2f -> %9.1f +/- %6.1f mbb/g\n",
                        fe, rr.mbbPerGame, rr.ci95);
            if(rr.mbbPerGame > best){ best = rr.mbbPerGame; bestFE = fe; }
        }
        std::printf("  best lower bound: %.1f mbb/g (fold equity %.2f)\n", best, bestFE);
        std::cout << std::endl
                  << "  a negative number does NOT mean the bot is unexploitable, only that"  << std::endl
                  << "  this LBR is too weak to exploit it. Lower bounds only bound." << std::endl;
        return 0;
    }

    if(inf == 0){
        std::cout << std::endl
                  << "  !! The blueprint played uniformly at random for the WHOLE match."   << std::endl
                  << "  !! GetFinalStrategy() builds on actionCounter, and every infoset"   << std::endl
                  << "  !! it looked at had actionCounter all zeros, so there is no average"<< std::endl
                  << "  !! strategy to play. Whatever number would be printed here measures"<< std::endl
                  << "  !! a random agent, not your bot, so it is deliberately withheld."   << std::endl
                  << "  !! Retrain with a build that accumulates the average strategy."     << std::endl;
        return 2;
    }

    return 0;
}
