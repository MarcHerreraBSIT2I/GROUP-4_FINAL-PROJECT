// FINAL PROJECT
// HERRERA, Marc | ALOJADO, Hanz | DUMANTAY, Mark | Llames, John | Mendoza, Red
// BSIT-1N

#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <sstream>
#include <chrono>

using namespace std;
using namespace chrono;

const int START_TIME = 1800; // 30 minutes
const int MAX_GIFTS = 11;

string giftNames[MAX_GIFTS] = {
    "Ice Cream / GG / Rose / TikTok",
    "Game Controller / Super GG",
    "Gamer 2025",
    "Money Gun",
    "Galaxy",
    "Leon the Kitten",
    "Interstellar",
    "Philippine Eagle",
    "Dragon Flame",
    "Lion",
    "TikTok Universe"
};

int giftCoins[MAX_GIFTS] = {
    1, 100, 299, 500, 1000, 4888, 10000, 15000, 26999, 30000, 44999
};

// Function Prototypes
void displayMenu();
void displayGifts();
int chooseGift();
void updateTimer(int &timer, char action, int amount = 1);
string formatTime(int seconds);
bool isValidInput(char ch);

int main() {
    string streamerName;
    char choice;
    int timer = START_TIME;

    cout << "Enter the Streamer's Name: ";
    getline(cin, streamerName);

    auto lastTime = steady_clock::now(); // Start countdown here

    cout << "\n=== Welcome to " << streamerName << "'s TikTok Live"  " ===\n";

    do {
        auto now = steady_clock::now();
        int elapsed = duration_cast<seconds>(now - lastTime).count();
        timer -= elapsed;
        if (timer <= 0) {
            cout << "\nLIVE ENDED — Stream timer has reached zero.\n";
            break;
        }

        lastTime = now;

        cout << "\nCurrent Stream Time: " << formatTime(timer) << endl;
        displayMenu();

        cout << "Choose an action: ";
        cin >> choice;
        choice = tolower(choice);

        // Show time after selecting a valid option
        now = steady_clock::now();
        elapsed = duration_cast<seconds>(now - lastTime).count();
        timer -= elapsed;
        lastTime = now;

        if (timer <= 0) {
            cout << "\nLIVE ENDED — Stream timer has reached zero.\n";
            break;
        }

        if (!isValidInput(choice)) {
            cout << "Invalid option. Try again.\n";
            continue;
        }

        // Show time after valid selection
        cout << "Current Stream Time: " << formatTime(timer) << endl;

        int amount = 1;

        if (choice == 'c') {
            char again;
            do {
                now = steady_clock::now();
                elapsed = duration_cast<seconds>(now - lastTime).count();
                timer -= elapsed;
                lastTime = now;

                if (timer <= 0) {
                    cout << "\nLIVE ENDED — Stream timer has reached zero.\n";
                    return 0;
                }

                displayGifts();
                int index = chooseGift();
                if (index >= 0 && index < MAX_GIFTS) {
                    int coins = giftCoins[index];
                    cout << "You chose: " << giftNames[index] << " (" << coins << " coins)\n";
                    updateTimer(timer, 'c', coins);

                    cout << "Updated Stream Time: " << formatTime(timer) << endl;

                    if (timer <= 0) {
                        cout << "\nLIVE ENDED — Stream timer has reached zero.\n";
                        return 0;
                    }
                } else {
                    cout << "Invalid selection.\n";
                }

                cout << "Send another gift? (y/n): ";
                cin >> again;
                again = tolower(again);
            } while (again == 'y');
        }

        else if (choice == 'l') {
            cout << "Enter number of likes: ";
            cin >> amount;
            updateTimer(timer, 'l', amount);
        }

        else if (choice == 'f') {
            cout << "Thank you for the follow!\n";
            updateTimer(timer, 'f', 1); // Always 1 follow
        }

        else if (choice == 's') {
            cout << "Enter number of subscriptions: ";
            cin >> amount;
            updateTimer(timer, 's', amount);
        }

    } while (choice != 'x');

    if (timer > 0) {
        cout << "\nFinal Stream Time: " << formatTime(timer) << endl;
        cout << "Thanks for joining "   << streamerName << "'s livestream!\n";
    }

    return 0;
}

// Show main menu
void displayMenu() {
    cout << "\n[Menu Options]\n"
         << "C - Send Gift (adds time)\n"
         << "S - Subscribe (+1800s)\n"
         << "F - Follow (+10s)\n"
         << "L - Like (-0.5s per like)\n"
         << "X - Exit program\n";
}

// Show gift list
void displayGifts() {
    cout << "\nAvailable Gifts:\n";
    for (int i = 0; i < MAX_GIFTS; i++) {
        cout << i + 1 << ". " << giftNames[i] << " = " << giftCoins[i] << " coin(s)\n";
    }
}

// Let user choose gift index
int chooseGift() {
    int choice;
    cout << "Select a gift number (1-" << MAX_GIFTS << "): ";
    cin >> choice;
    return choice - 1;
}

// Update timer
void updateTimer(int &timerRef, char action, int amount) {
    switch (action) {
        case 'c':
            timerRef += 15 * amount;
            break;
        case 's':
            timerRef += 1800 * amount;
            break;
        case 'f':
            timerRef += 10 * amount;
            break;
        case 'l':
            timerRef -= static_cast<int>(0.5 * amount);
            if (timerRef < 0) timerRef = 0;
            break;
    }
}

// Format time to HH:MM:SS
string formatTime(int seconds) {
    int h = seconds / 3600;
    int m = (seconds % 3600) / 60;
    int s = seconds % 60;

    ostringstream out;
    out << setfill('0') << setw(2) << h << ":"
        << setw(2) << m << ":"
        << setw(2) << s;
    return out.str();
}

// Check for valid action
bool isValidInput(char ch) {
    return ch == 'c' || ch == 's' || ch == 'f' || ch == 'l' || ch == 'x';
}
