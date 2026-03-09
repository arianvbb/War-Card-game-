#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <thread>

struct cards{
    std::string type;
    int value;
};

int main()
{
    std::vector<cards> allcards;
    std::vector<cards> player1;
    std::vector<cards> player2;


    for(int i = 2; i < 15; i++){
        allcards.push_back({"hearts", i});
        allcards.push_back({"spades", i});
        allcards.push_back({"clubs", i});
        allcards.push_back({"diamonds", i});
    };

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 gen(seed);
    std::shuffle(allcards.begin(), allcards.end(), gen);

    for(int i = 0; i < 26; i++){
        player1.push_back({allcards[i]});
    }
    for(int i = 26; i < 52; i++){
        player2.push_back({allcards[i]});
    }

    int playback_choice;
    int playback_speed;

    int battles_count = 0;
    int battles_won_count = 0;
    int battles_lost_count = 0;

    int cards_flipped_count = 0;
    int cards_flip_win = 0;
    int cards_flip_loss = 0;

    int temp1 = player1.size();
    int temp2 = player2.size();

    std::cout << "Welcome to WAR!\n";
    std::cout << "************************************\n";
    std::cout << "What's your desired playbacks speed?\n";
    std::cout << "1. 0.5x (Slow)\n";
    std::cout << "2. 1x (Standard)\n";
    std::cout << "3. 2x (Fast)\n";
    std::cout << "4. 4x (Flash)\n";
    std::cout << "5. Instant\n";
    std::cin >> playback_choice;

    switch(playback_choice){
        case 1: playback_speed = 2 * 2;
                break;
        case 2: playback_speed = 2;
                break;
        case 3: playback_speed = 2 / 2;
                break;
        case 4: playback_speed = 2 / 4;
                break;
        case 5: playback_speed = 0;
                break;

    }

    do
    {
        
        cards_flipped_count += 1;

        std::cout << "************************************\n";
        std::cout << "You: " << player1[0].value << " of " << player1[0].type << '\n';
        std::cout << "Computer: " << player2[0].value << " of " << player2[0].type << '\n';

        if(player1[0].value > player2[0].value)
        {
            player1.emplace_back(player1[0]);
            player1.emplace_back(player2[0]);
            player1.erase(player1.begin());
            player2.erase(player2.begin());
            cards_flip_win += 1;
        }
        else if(player1[0].value < player2[0].value)
        {
            player2.emplace_back(player2[0]);
            player2.emplace_back(player1[0]);
            player1.erase(player1.begin());
            player2.erase(player2.begin());
            cards_flip_loss += 1;
        }
        else
        {
            int battle_int = 0;
            if(player1.size() < 5){
                std::cout << "******\n";
                std::cout << "BATTLE\n";
                std::cout << "******\n";
                std::cout << "Unfortunately you didn't have enough cards to battle.\n";
                std::cout << "You lost. \n";
                break;
            }
            else if(player2.size() < 5){
                std::cout << "******\n";
                std::cout << "BATTLE\n";
                std::cout << "******\n";
                std::cout << "Unfortunately your opponent didn't have enough cards to battle.\n";
                std::cout << "You won! \n";
                break;
            }
            else
            {
                do
                {

                    battle_int += 4;
                    battles_count += 1;
                    cards_flipped_count += 1;

                    std::cout << "******\n";
                    std::cout << "BATTLE\n";
                    std::cout << "******\n";
                    std::this_thread::sleep_for(std::chrono::seconds(playback_speed));
                    std::cout << "You: " << player1[battle_int].value << " of " << player1[battle_int].type << '\n';
                    std::cout << "Computer: " << player2[battle_int].value << " of " << player2[battle_int].type << '\n';
                    std::this_thread::sleep_for(std::chrono::seconds(playback_speed));
                    if(player1[battle_int].value > player2[battle_int].value)
                    {
                        for(int i = 0; i < battle_int + 1; i++)
                        {
                            player1.emplace_back(player1[i]);
                            player1.emplace_back(player2[i]);
                        }
                        for(int i = 0; i < battle_int + 1; i++)
                        {
                            player1.erase(player1.begin());
                            player2.erase(player2.begin());
                        }
                        std::cout << "You won the battle!\n";
                        battles_won_count += 1;
                        break;
                    }
                    else if(player1[battle_int].value < player2[battle_int].value)
                    {
                        for(int i = 0; i < battle_int + 1; i++)
                        {
                            player2.emplace_back(player1[i]);
                            player2.emplace_back(player2[i]);
                        }
                        for(int i = 0; i < battle_int + 1; i++)
                        {
                            player1.erase(player1.begin());
                            player2.erase(player2.begin());
                        }
                        std::cout << "You lost the battle!\n";
                        battles_lost_count += 1;
                        break;
                    }
                    else
                    {
                        if(player1.size() < (battle_int + 4))
                        {
                            std::cout << "You lost.\n";
                            player1.clear();
                            break;
                        }
                         else if(player2.size() < (battle_int + 4))
                        {
                            std::cout << "You won, congrats!\n";
                            player2.clear();
                            break;
                        }
                    }
                }while(player1[battle_int].value == player2[battle_int].value);
            }
        }
        std::cout << '\n';
        std::cout << "Your cards left: " << player1.size() << " (" << (int) (player1.size() - temp1) << ")\n";
        std::cout << "Opponents cards left: " << player2.size() << " (" << (int) (player2.size() - temp2) << ")\n";
        
        std::this_thread::sleep_for(std::chrono::seconds(playback_speed));

    }while(player1.size() > 0 && player2.size() > 0);

        if(player1.size() == 0)
        {
            std::cout << "You've ran out of cards, you lost.\n";
        }
        else if(player2.size() == 0)
        {
            std::cout << "Congrats on winning!\n";
        }

        std::cout << "************************************\n";
        std::cout << "Data \n";
        std::cout << '\n';
        std::cout << "Battles: " << battles_count << '\n';
        std::cout << "Battles won: " << battles_won_count << '\n';
        std::cout << "Battles lost: " << battles_lost_count << '\n';
        std::cout << "----------------------------\n";
        std::cout << "Cards flipped: " << cards_flipped_count << '\n';
        std::cout << "Card flips won: " << cards_flip_win << '\n';
        std::cout << "Card flips lost: " << cards_flip_loss << '\n';
        std::cout << '\n';
        std::cout << "************************************\n";

    return 0;
}