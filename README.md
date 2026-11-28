This is a fork of https://github.com/HenryRLee/PokerHandEvaluator designed to assign average equity values to various hand type buckets in heads-up Texas Hold'em through enumeration or montecarlo estimation. All additions to the main branch are strictly in C++. To run the added programs, holdem_sim.cpp and headsup_enumerator.cpp, clone the repo and run the following commands in the /cpp directory.

cmake -B build

cmake --build build

Then, for the enumerator, run:

./build/headsup_enumerator

Expect this program to take 2-4 hours to complete. See comments in headsup_enumerator.cpp for details.

For montecarlo sampling of the same space in less time, run:

./build/holdem_sim {optional integer parameter number of samples, default is 1000}

Known future work is described in the comments of each program.
