#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include "phevaluator/phevaluator.h"
#include <chrono>
#include <random>

//place in cpp folder of PokerHandEvaluator and run build and compile commands
// sudo g++ -std=c++17 -I./include holdem_sim.cpp -L./build -lpheval7 -lpheval6 -lpheval5 -o holdem_sim && ./holdem_sim
//

std::string cards[] = {"As", "2s", "3s", "4s", "5s", "6s", "7s", "8s", "9s", "Ts", "Js", "Qs", "Ks", "Ah", "2h", "3h", "4h", "5h", "6h", "7h", "8h", "9h", "Th", "Jh", "Qh", "Kh", "Ac", "2c", "3c", "4c", "5c", "6c", "7c", "8c", "9c", "Tc", "Jc", "Qc", "Kc", "Ad", "2d", "3d", "4d", "5d", "6d", "7d", "8d", "9d", "Td", "Jd", "Qd", "Kd"};
std::string hand_names[] = {"Straight Flush: ", "Four of a Kind: ", "Full House: ", "Flush: ", "Straight: ", "Three of a Kind: ", "Two Pair: ", "Pair: ", "Flush Draw: ", "Open Ended Straight Draw: ", "Double Gutshot: ", "Gutshot: ", "High Card: "};
double total_hand_equities[] ={0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
double hand_counts[] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
std::mt19937 rng{std::random_device{}()};
int deck[52];

int shuffle_deck()
{
    //fisher-yates shuffle on global deck.

    for(int i = 51; i > 0; --i)
    {
        std::uniform_int_distribution<int> dist(0, i);
        int swap_index = dist(rng);
        int temp = deck[i];
        deck[i] = deck[swap_index];
        deck[swap_index] = temp;
    }
    return 0;
}

int partial_shuffle_deck(int dealt)
{
    //partial fisher-yates shuffle that excludes already dealt cards for pre-river calculation.
    for(int i = 51; i > dealt; --i)
    {
        std::uniform_int_distribution<int> dist(dealt, i);
        int swap_index = dist(rng);
        int temp = deck[i];
        deck[i] = deck[swap_index];
        deck[swap_index] = temp;
    }
    return 0;
}

int main(int argc, char* argv[]) 
{
    int iterations = 1000;
    int num_dealt = 5;
    if ( argc > 1)
    {
        try
        {
            iterations = std::stoi(argv[1]);
        }
        catch(const std::invalid_argument&)
        {}
    }
    else if( argc > 2)
    {
        try
        {
            num_dealt = std::stoi(argv[2]);
        }
        catch(const std::invalid_argument&)
        {}
    }
    int deal[9];
    bool winties;
    int card;
    int player_rank;
    int opp_rank;
    int hand_type;
    int five_rank;
    for(int i = 0; i < 52; i++) deck[i] = i;
    for(int i = 0; i < iterations; i++)
    {
        shuffle_deck();
        for(int j = 0; j < 9; j++)
        {
            deal[j] = deck[j];
        }
        player_rank = phevaluator::EvaluateCards(deal[0], deal[1], deal[2], deal[3], deal[4], deal[5], deal[6]).value();
        opp_rank = phevaluator::EvaluateCards(deal[2], deal[3], deal[4], deal[5], deal[6], deal[7], deal[8]).value();
        //five_rank = phevaluator::EvaluateCards(deal[0], deal[1], deal[2], deal[3], deal[4]).value();
        double score;
        if(player_rank < opp_rank)
        {
            score = 1.0;
        }else if(player_rank == opp_rank)
        {
            score = 0.5;
        }else
        {
            score = 0.0;
        }
        hand_type = 12;
        if(player_rank < 11) hand_type = 0;
        else if(player_rank < 167) hand_type = 1;
        else if(player_rank < 323) hand_type = 2;
        else if(player_rank < 1600) hand_type = 3;
        else if(player_rank < 1610) hand_type = 4;
        else if(player_rank < 2468) hand_type = 5;
        else if(player_rank < 3326) hand_type = 6;
        else if(player_rank < 6186) hand_type = 7;
        hand_counts[hand_type]++;
        total_hand_equities[hand_type] += score;
        //non-made strategic hands.
        //4 flush
        int suitcounts[4] = {0};
        for(int j = 0; j < 5; j++)
        {
            suitcounts[deal[j] / 13]++;
        }
        for(int j : suitcounts)
        {
            if(j == 4 && hand_type != 0 && hand_type != 3)
            {
                hand_counts[8]++;
                total_hand_equities[8] += score;
                //hand_type = 8;
            }
        }
        //Frequency table
        bool freq[14] = {false};
        for(int j = 0; j < 5; j++)
        {
            int rank = deal[j] % 13;
            freq[rank] = true;
            if(rank == 0) freq[13] = true;
        }
        //OESD
        for(int j = 0; j < 11; j++)
        {
            if(freq[j] && freq[j + 1] && freq[j+2] && freq[j+3] && hand_type != 0 && hand_type != 4)
            {
                hand_counts[9]++;
                total_hand_equities[9] += score;
                //hand_type = 9;
            }
        }
        //Gutshots
        int gutshots = 0;
        for(int j = 0; j < 9; j++)
        {
            bool inner_windows[3] = {(!freq[j + 1] && freq[j+2] && freq[j+3]), (freq[j + 1] && freq[j+2] && !freq[j+3]), (freq[j + 1] && !freq[j+2] && freq[j+3])};
            for(int k = 0; k < 3; k++)
            {
                if(freq[j] && inner_windows[k] && freq[j + 4] && hand_type != 0 && hand_type != 4) gutshots++;
            }
        }
        if(gutshots == 1)
        {
            hand_counts[11]++;
            total_hand_equities[11] += score;
            //hand_type = 11;
        }else if(gutshots > 1)
        {
            hand_counts[10]++;
            total_hand_equities[10] += score;
            //hand_type = 10;
        }
        std::fill(std::begin(used), std::end(used), false);
    }
    for(int i = 0; i < 13; i++)
    {
        double avg_hand_winties = total_hand_equities[i] / hand_counts[i];
        std::cout << hand_names[i] << total_hand_equities[i] << "/" << hand_counts[i] << " = " << avg_hand_winties << "\n";
    }
    return 0;
}