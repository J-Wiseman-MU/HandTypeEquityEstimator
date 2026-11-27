#include <iostream>
#include <string>
#include "phevaluator/phevaluator.h"
#include <random>

/*Run 
cmake -B build && cmake --build build
In PokerHandEvaluator/cpp to build and compile this progam. Executable is built in build folder.
This program calculates the average equity for the 9 7-card hand types against one random opponent.
The extra hand types in the Hand_Types enum are strategic hand types that would be calculated in
a 5 or 6 card version that samples opponent rollouts after the flop and street respectively.*/
enum Hand_Types {Straight_Flush, Four_Of_a_Kind, Full_House, Flush, Straight, Three_Of_A_Kind, Two_Pair, Pair, Flush_Draw, Open_Ended_Straight_Draw, Dbl_Gutshot, Gutshot, High_Card};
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
    //partial fisher-yates shuffle that excludes already dealt cards for pre-river calculation. Unused.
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
    //Unused street selection parameter for partial hand version.
    //int num_dealt = 5;
    if ( argc > 1)
    {
        try
        {
            iterations = std::stoi(argv[1]);
        }
        catch(const std::invalid_argument&)
        {}
    }
    //Parameter checking for number of rollouts sampled in future pre-river versions.
    /*
    if( argc > 2)
    {
        try
        {
            num_dealt = std::stoi(argv[2]);
        }
        catch(const std::invalid_argument&)
        {}
    }
    */
    int deal[9];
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
        hand_type = High_Card;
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
        //Partial strategic hand type classifiers for pre-river, rollout-simulating version.
        //Which made hands should be inclusive/exculsive with which partial hands is open design question.
        /*
        int suitcounts[4] = {0};
        for(int j = 0; j < 5; j++)
        {
            suitcounts[deal[j] / 13]++;
        }
        for(int j : suitcounts)
        {
            if(j == 4 && hand_type != 0 && hand_type != 3)
            {
                hand_counts[Flush_Draw]++;
                total_hand_equities[Flush_Draw] += score;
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
                hand_counts[Open_Ended_Straight_Draw]++;
                total_hand_equities[Open_Ended_Straight_Draw] += score;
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
            hand_counts[Gutshot]++;
            total_hand_equities[Gutshot] += score;
        }else if(gutshots > 1)
        {
            hand_counts[Dbl_Gutshot]++;
            total_hand_equities[Dbl_Gutshot] += score;
        }
        */
    }
    for(int i = 0; i < 13; i++)
    {
        //If excludes partial hands. To be removed in street specifiable version.
        if (hand_counts[i] > 0)
        {
            double avg_hand_winties = total_hand_equities[i] / hand_counts[i];
            std::cout << hand_names[i] << total_hand_equities[i] << "/" << hand_counts[i] << " = " << avg_hand_winties << "\n";
        }
    }
    return 0;
}