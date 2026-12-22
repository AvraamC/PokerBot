# PokerBot

Heads-up No-Limit Hold'em bot in C++. The pipeline is basically Modicum (Brown, Sandholm, Amos 2018):

hand isomorphism indexing -> EMD/OCHS card abstraction with k-means -> MCCFR blueprint -> real-time
depth-limited solving with Bayesian opponent modelling.

Point of the whole thing is that it should run on a normal machine, no supercomputer and no GPU.

## Build

Needs cmake and libomp (`brew install cmake libomp` on Mac). OpenMP is optional but without it the
abstraction generation is a lot slower.

```
cmake -S . -B build
cmake --build build -j8
```

Gives four binaries: `gentable`, `trainer`, `livebot`, `lbr`.

## Running it

All data paths are relative to the working directory, so run everything from the same folder!

```
mkdir -p run/Evaluator && cd run
../build/gentable && mv HandRanks.dat Evaluator/    # ~1 min, 124 MB
../build/trainer                                     # abstractions, then MCCFR
../build/livebot                                     # play
```

`trainer` does indexers -> abstractions -> MCCFR and writes `myfile.binary` every 100k iterations.
The loop is 100M iterations so you will want to stop it way earlier. Do NOT Ctrl-C while it prints
"Saving ..." though, the .txt gets truncated and the next run loads garbage (then just `rm *.txt`
and start over, only HandRanks.dat is safe to keep).

Abstraction generation writes a few GB of .txt into the working dir, so have space.

`livebot` is not a game, it is an advisor. It asks you for your own cards, the board as it comes and
what the opponent did, then tells you how to play. Cards are rank+suit, no space: `Ah`, `Ts`, `7c`.
Heads-up only (`nofPlayers = 2`) and 100bb (`buyIn = 200`, `BB = 2`).

## Measuring anything (`lbr`)

```
../build/lbr [hands] [seed]        # needs ./Evaluator/HandRanks.dat
```

Plays two agents against each other headless, alternates seats, and reports mbb/g with a
95% interval. Same seed gives the same number every time.

It starts with self-checks that have known answers, so you can tell if the harness itself
broke:

```
always-call  vs always-call      ~0        (symmetry)
always-fold  vs always-call    -250 mbb/g
always-fold  vs always-raise   -750 mbb/g
```

Where those two come from, SB=1 and BB=2 and seats alternate:

- vs always-call: as SB you fold and lose 1. As BB the SB just calls to 2, so `currentCall ==
  bets` and folding is not even legal, you check it down for EV 0. Mean -0.5 chips = -250 mbb/g.
- vs always-raise: as SB you fold and lose 1, as BB the raise makes folding legal so you lose 2.
  Mean -1.5 chips = -750 mbb/g.

Then it runs LBR (local best response, Lisy & Bowling 2016). Whatever LBR wins is a *lower
bound* on the exploitability of whoever it is playing. Against the blueprint that is the
number we actually care about - lower is better for the bot. Needs the tables and
`myfile.binary` in the working dir, otherwise it skips that part.

LBR is not the full version yet, see the note at the bottom of `Eval/LBR.cpp`. It uses a
uniform card-removal range instead of updating beliefs from the opponent's own strategy, so
the bound is looser than it could be.

## State of things

Working: build, indexers, abstraction generation (parallel, measured ~5x on 16 cores), evaluator,
action translation, both binaries run.

Not done: nobody has trained a real blueprint and played a hand through to the end yet. That path is
completely untested.

Two things to keep in mind:

- The abstraction loops are still subsampled (`i+=100` / `i+=10`, the real loop is commented out right
  next to it) and the bucket counts are small (50/20/50 and 8 opponent clusters instead of 1000/16).
  So whatever comes out right now is placeholder quality.
- A blueprint is tied to the abstraction that produced it! The infoset keys are history + F/T/R +
  clusterID, so if you regenerate the tables the old `myfile.binary` still loads but points at
  completely different hands. No error, just a wrong bot. Keep the cluster index files together with
  the blueprint.

## Recent bug fixing (with Claude)

Did a pass with Claude and it found a few things that were quietly breaking everything:

- Regrets were `int`. The update did `regret += int(cfv_diff)` and at these stack sizes the differences
  are usually below 1 chip, so they truncated to 0. 10k iterations of consistent signal accumulated to
  exactly zero and the strategy stayed uniform. Linear CFR discounting truncated the same way. Floats now.
- `assert(hand_indexer_init(...))` in `CreateIndexers()`. Release builds define NDEBUG, assert becomes a
  no-op and the whole init call got compiled away, so every indexer was empty and nothing complained.
- The pseudo-harmonic mapping was getting raw chip counts. It is only defined on pot fractions and is not
  scale invariant, so it was not actually pseudo-harmonic at all.
- The raise buckets in the solver path were off by one, an exact pot-sized bet was read as 1.5x pot. Also
  `raises[0] <= frac < raises[1]` is a chained comparison and always true, so RAISE3 was unreachable.
- Card input read into `char[2]` with `cin >>`, which overflows the buffer on every single card you type.
- Xcode project was stale (never contained LiveBot/), replaced with CMake.

## License

My own code is MIT, see `LICENSE`. A few files are from other people and keep their own terms:

- `Abstractions/Isomorphisms/`: hand-isomorphism by Kevin Waugh (https://github.com/kdub0/hand-isomorphism), license in that folder
- `Evaluator/pokerlib.cpp`, `arrays.h`, `poker.h`: Cactus Kev's 5-card evaluator by Kevin Suffecool with Paul Senzee's perfect hash
- `Evaluator/generate_table.cpp`, `test.cpp`: the 2+2 evaluator by Ray Wotton and the 2+2 forum (GPL), only `gentable` uses it
- `Evaluator/mtrand.*`: Mersenne Twister by Matsumoto and Nishimura, C++ port by Jasper Bedaux (BSD, see the header)
- `Abstractions/EMD/wasserstein.h`: https://github.com/gnardari/wasserstein (MIT), license in that folder

# ToDo List:

## Evaluation (new, and the most important one)
- [x] LBR (local best response) harness, gives a lower bound on exploitability
- [x] Fixed-seed benchmark over N hands so changes can actually be compared
- [ ] Proper LBR belief update from the opponent strategy (needs infoset keys for
      hypothetical hands), right now it is a uniform range so the bound is loose
- [ ] Actually run it against a trained blueprint, nothing has been measured yet

## Card Evaluations
- [x] Efficient Card Evaluator (2+2)
- [x] Fast card strengh histogram (Sandholm Paper)
- [ ] use number of permutations too (currently disregard them!!) - clustering treats every canonical
      hand as one point, but AKs is 4 combos, AKo is 12, pairs are 6
- [x] implement symmetric matrix approach in order to speed computations up
- [ ] Restore the real (non-subsampled) loops and bucket counts. Not just a quality thing:
      at i+=100 about 99% of the histogram rows stay all zero, which used to hang k-means++
      seeding outright (fixed now, but the buckets are still built from 1% of the data)

## Game abstractions
- [x] Abstract game using card evals
- [x] Action abstraction with pseudo-harmonic mapping
- [x] How to program Tree using those, how are they implemented?
- [x] Need indexing and speedup of those computed buckets
- [ ] Implement dynamic action abstraction in code (Name it different then Raise1,2,3...) - this is now
      a blocker, nested solving needs arbitrary bet sizes in the tree and the enum does not allow it

  read [A Fast and Optimal Hand Isomorphism Algorithm](http://www.cs.cmu.edu/~kwaugh/publications/isomorphism13.pdf) for fast indexing
  and [Potential-aware Automated Abstraction of Sequential Games,and Holistic Equilibrium Analysis of Texas Hold’em Poker](https://www.aaai.org/Papers/AAAI/2007/AAAI07-008.pdf) for how to create abstractions

  Useful GitHubs:
  https://github.com/kdub0/hand-isomorphism and https://github.com/pandaant/poker-cfrm/tree/master/src for EMD implementation

## Monte Carlo Linear CFR
- [x] Implement linear CFR used in Pluribus (use on Kuhn code) - only actually works since the float fix
- [x] Use pruning too
- [ ] Go to DCFR(1.5, 0, 2), the paper says it matches or beats CFR+ everywhere and beta=0 plays nice
      with pruning
- [ ] Discount per 10^7 nodes touched instead of per iteration (that is what the paper does for MCCFR)
- [ ] Figure out multi-user CFR

## Depth-limited search
- [x] How they use it
- [x] Unsafe version (RealTimeSolving)
- [ ] More continuation strategies, we use 4. Modicum Fig 2: 4 -> 2.8 mbb/g, 16 -> 1.4. Self-generative
      method to build them
- [ ] Nested solving for off-tree bets. Libratus Table 2: pseudo-harmonic 1465 mbb/h vs nested 119, so
      translation is the worst option we have
- [ ] Safe subgame solving (Reach-Maxmargin) if the unsafe one turns out too unstable

## Real-time search
- [x] Implement Bayesian joint distribution computation (Ganzfried/Sandholm endgame paper, Alg 2/3/4)
- [x] 4 different playing styles (blueprint + fold/call/raise bias)
- [ ] Bias should be x10 on the probability like in Modicum, we do x5 on the regret which is not the same
- [ ] Implement balanced play using bayes distribution of own cards

## Parallel implementation in C++ or C
- [x] Abstraction generation with OpenMP
- [ ] Parallel MCCFR - the pragmas in AbsMain are still commented out, the working version is on the
      `parallel` branch but that branch predates all the fixes above
- [ ] Read Sandholm paper on distributed CFR

## Later / maybe
- [ ] Small MLP for the leaf values instead of rollouts (Modicum 6.2, 34 floats in, 4 out, runs on CPU)
- [ ] ReBeL is the successor but needs a PBS value net trained on ~128 machines with GPUs, so not for us
