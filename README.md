# PokerBot

# ToDo List:

## Card Evaluations
- [ ] Efficient Card Evaluator (2+2)
- [ ] Fast card strengh histogram (Sandholm Paper)

## Game abstractions
- [ ] Abstract game using card evals
- [ ] Action abstraction with pseudo-harmonic mapping
- [ ] How to program Tree using those, how are they implemented?
- [ ] Need indexing and speedup of those computed buckets
  
  read [A Fast and Optimal Hand Isomorphism Algorithm](http://www.cs.cmu.edu/~kwaugh/publications/isomorphism13.pdf) for fast indexing
  and [Potential-aware Automated Abstraction of Sequential Games,and Holistic Equilibrium Analysis of Texas Hold’em Poker](https://www.aaai.org/Papers/AAAI/2007/AAAI07-008.pdf) for how to create abstractions
  
  Useful GitHubs:
  https://github.com/kdub0/hand-isomorphism and https://github.com/pandaant/poker-cfrm/tree/master/src for EMD implementation
  
## Monte Carlo Linear CFR
- [ ] Implement linear CFR used in Pluribus (use on Kuhn code)
- [ ] Use pruning too
- [ ] Figure out multi-user CFR

## Depth-limited search
- [ ] How they use it 
- [ ] Nested safe and unsafe search (implement unsafe version)

## Real-time search
- [ ] How to implement this aspect
- [ ] 4 different playing styles

## Parallel implementation in C++ or C
- [ ] Read Sandholm paper on distributed CFR
- [ ] Implement everything with OpenMP (or even MPI)

## License

My own code is MIT, see `LICENSE`. A few files are from other people and keep their own terms:

- `Abstractions/Isomorphisms/`: hand-isomorphism by Kevin Waugh (https://github.com/kdub0/hand-isomorphism), license in that folder
- `Evaluator/pokerlib.cpp`, `arrays.h`, `poker.h`: Cactus Kev's 5-card evaluator by Kevin Suffecool with Paul Senzee's perfect hash
- `Evaluator/generate_table.cpp`, `test.cpp`: the 2+2 evaluator by Ray Wotton and the 2+2 forum (GPL), only the table generator uses it
- `Evaluator/mtrand.*`: Mersenne Twister by Matsumoto and Nishimura, C++ port by Jasper Bedaux (BSD, see the header)
- `Abstractions/EMD/wasserstein.h`: https://github.com/gnardari/wasserstein (MIT), license in that folder
