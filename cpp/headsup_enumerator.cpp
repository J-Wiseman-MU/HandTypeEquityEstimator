#include <cstdint>
#include <algorithm>
#include <bitset>
#include <iostream>
#include "phevaluator/phevaluator.h"
#include <unordered_map>
#include <string>
#include <vector>
#include <cassert>
/*This code runs an enumeration over one of the isometric forths of all possible heads up texas hold'em games. The purpose
of this enumeration is counting the quantity of each hand type and calculating the average equity of each hand type. The 
output is:
Straight Flush: 3.31871e+07/4.11682e+07 = 0.806135
Four of a Kind: 2.15024e+08/2.226e+08 = 0.96597
Full House: 3.16148e+09/3.43845e+09 = 0.919449
Flush: 2.6652e+09/4.00717e+09 = 0.665109
Straight: 5.04187e+09/6.11822e+09 = 0.824075
Three of a Kind: 4.87702e+09/6.397e+09 = 0.762391
Two Pair: 1.98003e+10/3.11191e+10 = 0.636275
Pair: 2.20384e+10/5.80415e+10 = 0.3797
High Card: 3.09492e+09/2.30615e+10 = 0.134203
Hands seen: 132446714400

Takes about 2-4 hours to output. Mostly useful as verification against montecarlo holdem_sim.cpp. Future work would involve
pre-generating all of the rank permutations and storing them in an array, and then merely iterating over all suit masks+
all rank permutations + opponent's hand. As opposed to currently pre generating the suit masks, then iterating across
7 nested for loops+suit masks+opponent's hand.
*/
enum Hand_Types {Straight_Flush, Four_Of_a_Kind, Full_House, Flush, Straight, Three_Of_A_Kind, Two_Pair, Pair, High_Card};
std::string hand_names[] = {"Straight Flush: ", "Four of a Kind: ", "Full House: ", "Flush: ", "Straight: ", "Three of a Kind: ", "Two Pair: ", "Pair: ", "High Card: "};
double total_hand_equities[] ={0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
double hand_counts[] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};





int main()
{
    int ranks[7];
    int counts[13] = {0};
    int index = 0;
    uint64_t lc = 0;

    //Pascal's triangle based binomail table. Used to calculate max number of hands (52 choose 7) and used as the mapping for
    //the visitied boolean array below. Which makes the following nested loop group skip duplicates.
    uint64_t binom[53][8] = {};

    for (int i = 0; i < 53; i++)
    {
        binom[i][0] = 1;
        for(int j = 1; j < 8 && j <= i; j++) binom[i][j] = binom[i - 1][j - 1] + binom[i - 1][j];
    }
    
    const uint64_t NUM_HANDS = binom[52][7];
    std::vector<bool> visited(NUM_HANDS, false);

    /*Masks of all isomorphic suit combinations. always oredered with 0 before 1 before 2 before 3
    as to only visit a 4th of the (52 choose 7 space).*/
    int suit_masks[120][7];
    int nmasks = 0;

    for(int c = 0; c < 8; c++)
    {
        for(int d = 0; c + d < 8; d++)
        {
            for(int h = 0; c + d + h < 8; h++)
            {
                int s = 7 - c - d - h;
                int inx = 0;
                for(int i = 0; i < c; i++) suit_masks[nmasks][inx++] = 0;
                for(int i = 0; i < d; i++) suit_masks[nmasks][inx++] = 1;
                for(int i = 0; i < h; i++) suit_masks[nmasks][inx++] = 2;
                for(int i = 0; i < s; i++) suit_masks[nmasks][inx++] = 3;
                nmasks++;
            }
        }
    }
    /*Seven nested for loops to get every permutation of ranks in a seven-card hand.
    Need permutations because suit masks are all combinations ordered in a specific way.
    Count array is incrimented/decrimented to track copies.*/
    for(ranks[0] = 0; ranks[0] < 13; ranks[0]++)
    {
        if(counts[ranks[0]] < 4)
        {
            counts[ranks[0]]++;
            for(ranks[1] = 0; ranks[1] < 13; ranks[1]++)
            {
                if(counts[ranks[1]] < 4)
                {
                    counts[ranks[1]]++;
                    for(ranks[2] = 0; ranks[2] < 13; ranks[2]++)
                    {
                        if(counts[ranks[2]] < 4)
                        {
                            counts[ranks[2]]++;
                            for(ranks[3] = 0; ranks[3] < 13; ranks[3]++)
                            {
                                if(counts[ranks[3]] < 4)
                                {
                                    counts[ranks[3]]++;
                                    for(ranks[4] = 0; ranks[4] < 13; ranks[4]++)
                                    {
                                        if(counts[ranks[4]] < 4)
                                        {
                                            counts[ranks[4]]++;
                                            for(ranks[5] = 0; ranks[5] < 13; ranks[5]++)
                                            {
                                                if(counts[ranks[5]] < 4)
                                                {
                                                    counts[ranks[5]]++;
                                                    for(ranks[6] = 0; ranks[6] < 13; ranks[6]++)
                                                    {
                                                        if(counts[ranks[6]] < 4)
                                                        {
                                                            //Iterates through all of the suit masks, applying them to rank permutations.
                                                            for(int sm = 0; sm < nmasks; sm++)
                                                            {
                                                                int deal[7];
                                                                uint64_t dealt = 0;
                                                                bool bflag = false;
                                                                /*Combines suit masks and rank permutations into 0-51 card ints 
                                                                that pheval can actually use. Dealt is a bitmap of already dealt
                                                                cards. Seven card hand is skipped using break + bflag if invalid
                                                                deal is attempted.*/
                                                                for(int c = 0; c < 7; c++)
                                                                {
                                                                    deal[c] = (ranks[c] * 4) + suit_masks[sm][c];
                                                                    uint64_t bit = 1ULL << deal[c];
                                                                    if(dealt & bit)
                                                                    {
                                                                        bflag = true;
                                                                        break;
                                                                    }
                                                                    dealt |= bit;
                                                                }
                                                                //If the hand is valid
                                                                if(!bflag)
                                                                {
                                                                    /*Create a sorted version of the hand,*/
                                                                    int cs[7];
                                                                    for (int c = 0; c < 7; c++) cs[c] = deal[c];
                                                                    std::sort(cs, cs + 7);
                                                                    /*Get index for visited array by accumulating entries from
                                                                    combination table selected by iterating through sorted hand.*/
                                                                    uint64_t inx = 0;
                                                                    for(int i = 0; i < 7; i++) inx += binom[cs[i]][i + 1];
                                                                    //Check visited at index, if false, first set true before visiting hand.
                                                                    if(!visited[inx])
                                                                    {
                                                                        visited[inx] = true;
                                                                        //Get rank and type of hand from pheval. See pheval docs for details on hand type bounds.
                                                                        int player_rank = phevaluator::EvaluateCards(deal[0], deal[1], deal[2], deal[3], deal[4], deal[5], deal[6]).value();
                                                                        int hand_type = High_Card;
                                                                        if(player_rank < 11) hand_type = Straight_Flush;
                                                                        else if(player_rank < 167) hand_type = Four_Of_a_Kind;
                                                                        else if(player_rank < 323) hand_type = Full_House;
                                                                        else if(player_rank < 1600) hand_type = Flush;
                                                                        else if(player_rank < 1610) hand_type = Straight;
                                                                        else if(player_rank < 2468) hand_type = Three_Of_A_Kind;
                                                                        else if(player_rank < 3326) hand_type = Two_Pair;
                                                                        else if(player_rank < 6186) hand_type = Pair;
                                                                        //Loops for iterating through all opponent hole cards.
                                                                        for(int v1 = 0; v1 < 51; v1++)
                                                                        {
                                                                            if(dealt >> v1 & 1) continue;
                                                                            for(int v2 = v1 + 1; v2 < 52; v2++)
                                                                            {
                                                                                if(dealt >> v2 & 1) continue;
                                                                                /*Rank opponent hand like player hand was ranked earlier.
                                                                                Then c*/
                                                                                int opp_rank = phevaluator::EvaluateCards(deal[2], deal[3], deal[4], deal[5], deal[6], v1, v2).value();
                                                                                double score;
                                                                                if(player_rank < opp_rank)
                                                                                {
                                                                                    score = 1.0;
                                                                                }
                                                                                else if(player_rank == opp_rank)
                                                                                {
                                                                                    score = 0.5;
                                                                                }
                                                                                else
                                                                                {
                                                                                    score = 0.0;
                                                                                }
                                                                                //Incriment hand_count of that type, accumulate equity, and incriment total hands seen for validity check.
                                                                                hand_counts[hand_type]++;
                                                                                total_hand_equities[hand_type] += score;
                                                                                lc++;
                                                                            }
                                                                        }
                                                                    }
                                                                } 
                                                            }
                                                        }
                                                    }
                                                    counts[ranks[5]]--;
                                                }
                                            }
                                            counts[ranks[4]]--;
                                        }
                                    }
                                    counts[ranks[3]]--;
                                }
                            }
                            counts[ranks[2]]--;
                        }
                    }
                    counts[ranks[1]]--;
                }
            }
            counts[ranks[0]]--;
        }
    }
    
    for(int i = 0; i < 9; i++)
    {
        double avg_hand_winties = total_hand_equities[i] / hand_counts[i];
        std::cout << hand_names[i] << total_hand_equities[i] << "/" << hand_counts[i] << " = " << avg_hand_winties << "\n";
    }
    std::cout << "Hands seen: " << lc << "\n";
    return 0;
}