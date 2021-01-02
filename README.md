# RunPok

# ToDo List:

## Card Evaluations
- [*] Efficient Card Evaluator (2+2)
- [ ] Fast card strengh histogram (Sandholm Paper)
- [ ] use number of permutations too (currently disregard them!!)
- [ ] implement symmetric matrix approach in order to speed computations up (already implemented in first ever script)

## Game abstractions
- [*] Abstract game using card evals
- [ ] Action abstraction with pseudo-harmonic mapping
- [*] How to program Tree using those, how are they implemented?
- [*] Need indexing and speedup of those computed buckets
- [ ] Implement dynamic action abstraction in code (Name it different then Raise1,2,3...)

  read [A Fast and Optimal Hand Isomorphism Algorithm](http://www.cs.cmu.edu/~kwaugh/publications/isomorphism13.pdf) for fast indexing
  and [Potential-aware Automated Abstraction of Sequential Games,and Holistic Equilibrium Analysis of Texas Hold’em Poker](https://www.aaai.org/Papers/AAAI/2007/AAAI07-008.pdf) for how to create abstractions
  
  Useful GitHubs:
  https://github.com/kdub0/hand-isomorphism and https://github.com/pandaant/poker-cfrm/tree/master/src for EMD implementation
  
## Monte Carlo Linear CFR
- [*] Implement linear CFR used in Pluribus (use on Kuhn code)
- [*] Use pruning too
- [ ] Figure out multi-user CFR

## Depth-limited search
- [ ] How they use it 
- [ ] Nested safe and unsafe search (implement unsafe version)

## Real-time search
- [ ] Implement Bayesian joint distribution computation
- [ ] 4 different playing styles
- [ ] Implement balanced play using bayes distribution of own cards

## Parallel implementation in C++ or C
- [ ] Read Sandholm paper on distributed CFR
- [ ] Implement everything with OpenMP (or even MPI)
