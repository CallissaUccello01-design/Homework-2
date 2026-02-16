#include <iostream>
#include <random>
#include <iomanip>
using std::cin;
using std::cout;
using std::endl;

int switched_and_won {};
int switched_and_lost {};
int did_not_switch_and_won {};
int did_not_switch_and_lost {};
int number_of_times_switched {};
int number_of_times_did_not_switch {};


int main() {
    std::random_device rd {};
    unsigned int seed {rd()};
    std::default_random_engine engine { seed };
    std::uniform_int_distribution<int> oneToThree {1, 3};
    std::uniform_int_distribution<int> oneToTwo {1, 2};

    int n {};
    cout << "Input an integer n: " << endl;
    cin >> n;

    for (int i = 0; i < n; i++) {
        int prize_door { oneToThree(engine) };
        int player_door { oneToThree(engine) };
        int goat_door { oneToThree(engine) };

        while ((goat_door == player_door) || (goat_door == prize_door)) {
            goat_door = oneToThree(engine);
        }

        int switch_places { oneToTwo(engine) };

        if (switch_places == 1) {
            number_of_times_switched += 1;
            int temp {player_door};

            while (true) {
                player_door = oneToThree(engine);
                if ((player_door != goat_door) && (player_door != temp))  {
                    break;
                }
            }
        } else {
            number_of_times_did_not_switch += 1;
        }

        if (player_door == prize_door) {
            if (switch_places == 1) {
                switched_and_won += 1;
            } else {
                did_not_switch_and_won += 1;
            }
        } else {
            if (switch_places == 1) {
                switched_and_lost += 1;
            } else {
                did_not_switch_and_lost += 1;
            }
        }

    }

    double switched_and_won_ratio {double(switched_and_won) / double(number_of_times_switched)};
    double switched_and_lost_ratio {double(switched_and_lost) / double(number_of_times_switched)};
    double did_not_switch_and_won_ratio {double(did_not_switch_and_won) / double(number_of_times_did_not_switch)};
    double did_not_switch_and_lost_ratio {double(did_not_switch_and_lost) / double(number_of_times_did_not_switch)};

    cout << "Out of " << n << " trials, " << number_of_times_switched << " of them switched. "<< endl;
    cout << "Switch and win: " << std::setprecision(2) << switched_and_won << " (" << switched_and_won_ratio << ")" << endl;
    cout << "Switch and lost: " << std::setprecision(2) << switched_and_lost << " (" << switched_and_lost_ratio << ")" << endl;
    cout << "No switch and won: " << std::setprecision(2) << did_not_switch_and_won << " (" << did_not_switch_and_won_ratio << ")" << endl;
    cout << "No switch and lost: " << std::setprecision(2) << did_not_switch_and_lost << " (" << did_not_switch_and_lost_ratio << ")" << endl;

    return 0;
}