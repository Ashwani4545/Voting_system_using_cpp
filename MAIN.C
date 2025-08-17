#include <iostream>
#include "election.h"
#include <conio.h> // For _getch()

int main() {
    while (true) {
        std::cout << "\n\t\t\t   1.Student panel \n\t\t\t   2.Admin panel \n\t\t\t   3.Exit \n\t\t\t   Option: ";
        char input;
        std::cin >> input;

        switch (input) {
            case '1':
                studentPanel();
                break;
            case '2':
                adminPanel();
                break;
            case '3':
                return 0;
            default:
                std::cout << "\nInvalid option";
                _getch();
        }
    }
    return 0;
}