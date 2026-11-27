#include <cstdint>
#include <algorithm>
#include <bitset>
#include <iostream>
#include "phevaluator/phevaluator.h"
#include <unordered_map>
#include <string>
#include <vector>
#include <cassert>

enum Hand_Types {Straight_Flush, Four_Of_a_Kind, Full_House, Flush, Straight, Three_Of_A_Kind, Two_Pair, Pair, High_Card};
std::string hand_names[] = {"Straight Flush: ", "Four of a Kind: ", "Full House: ", "Flush: ", "Straight: ", "Three of a Kind: ", "Two Pair: ", "Pair: ", "High Card: "};
double total_hand_equities[] ={0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
double hand_counts[] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
/*int suit_masks[11][7] ={
    {0,0,0,0,0,0,0},
    {0,0,0,0,0,0,1},
    {0,0,0,0,0,1,1},
    {0,0,0,0,0,1,2},
    {0,0,0,0,1,1,1},
    {0,0,0,0,1,1,2},
    {0,0,0,0,1,2,3},
    {0,0,0,1,1,1,2},
    {0,0,0,1,1,2,2},
    {0,0,0,1,1,2,3},
    {0,0,1,1,2,2,3}
};*/





int main()
{
    int ranks[7];
    int counts[13] = {0};
    int index = 0;
    uint64_t lc = 0;

    uint64_t binom[53][8] = {};

    for (int i = 0; i < 53; i++)
    {
        binom[i][0] = 1;
        for(int j = 1; j < 8 && j <= i; j++) binom[i][j] = binom[i - 1][j - 1] + binom[i - 1][j];
    }
    
    const uint64_t NUM_HANDS = binom[52][7];
    assert(NUM_HANDS == 133784560ULL);
    std::vector<bool> visited(NUM_HANDS, false);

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
                                                            for(int sm = 0; sm < nmasks; sm++)
                                                            {
                                                                int deal[7];
                                                                uint64_t dealt = 0;
                                                                bool bflag = false;
                                                                for(int c = 0; c < 7; c++)
                                                                {
                                                                    deal[c] = (ranks[c] * 4) + suit_masks[sm][c];
                                                                    uint64_t bit = 1ULL << deal[c];
                                                                    if(dealt & bit)
                                                                    {
                                                                        bflag = true;
                                                                        break;
                                                                    }
                                                                    else
                                                                    {
                                                                        dealt |= bit;
                                                                    }
                                                                }
                                                                if(!bflag)
                                                                {
                                                                    int cs[7];
                                                                    for (int c = 0; c < 7; c++) cs[c] = deal[c];
                                                                    std::sort(cs, cs + 7);
                                                                    uint64_t inx = 0;
                                                                    for(int i = 0; i < 7; i++) inx += binom[cs[i]][i + 1];
                                                                    if(!visited[inx])
                                                                    {
                                                                        visited[inx] = true;
                                                                        int player_rank = phevaluator::EvaluateCards(deal[0], deal[1], deal[2], deal[3], deal[4], deal[5], deal[6]).value();
                                                                        for(int v1 = 0; v1 < 51; v1++)
                                                                        {
                                                                            if(dealt >> v1 & 1) continue;
                                                                            for(int v2 = v1 + 1; v2 < 52; v2++)
                                                                            {
                                                                                if(dealt >> v2 & 1) continue;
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
                                                                                int hand_type = High_Card;
                                                                                if(player_rank < 11) hand_type = Straight_Flush;
                                                                                else if(player_rank < 167) hand_type = Four_Of_a_Kind;
                                                                                else if(player_rank < 323) hand_type = Full_House;
                                                                                else if(player_rank < 1600) hand_type = Flush;
                                                                                else if(player_rank < 1610) hand_type = Straight;
                                                                                else if(player_rank < 2468) hand_type = Three_Of_A_Kind;
                                                                                else if(player_rank < 3326) hand_type = Two_Pair;
                                                                                else if(player_rank < 6186) hand_type = Pair;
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
                    std::cout << lc << "\n";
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
    return 0;
}