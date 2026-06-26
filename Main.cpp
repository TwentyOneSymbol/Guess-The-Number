// clang-format off
#include <windows.h>
#include <iostream>
#include <cstdlib>
#include <format>
#include <ctime>

void centerText(const std::string& text, int consoleWidth) {
    std::cout << std::string((consoleWidth - text.length()) / 2, ' ') << text << "\n" << std::endl;
}

int main() {
    srand(static_cast<unsigned int>( time(0) ));

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO consoleInfo;

    int maxNumber = 100, minNumber = 1;
    int ProposedNumber = rand() % maxNumber + minNumber;

    int Attempts = 0;
    int Guess = 0;

    int consoleX;
    if (GetConsoleScreenBufferInfo(hConsole, &consoleInfo)) consoleX = consoleInfo.dwSize.X;

    centerText(std::format("I've proposed a number from {} to {}. Try to guess it!", minNumber, maxNumber), consoleX);

    while (ProposedNumber != Guess) {
        std::cout << std::string((consoleX - std::string("You're saying: ").length()) / 2, ' ') << "You're saying: ";

        if (!(std::cin >> Guess)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');

            centerText("The entered text is not a number.", consoleX);
            continue;
        }

        if (Guess < minNumber) {
            centerText("The number you entered is lower than the minimum number!", consoleX);
            continue;
        }
        else if (Guess > maxNumber) {
            centerText("The number you entered is higher than the maximum number!", consoleX);
            continue;
        }

        if (Guess == 67) {
            centerText("\033[36mSix Seven\033[0m", consoleX);
        }

        Attempts++;

        if (ProposedNumber > Guess) {
            centerText("Guessed number is higher.", consoleX);
        }
        else if (ProposedNumber < Guess) {
            centerText("Guessed number is lower.", consoleX);
        }
        else {
            centerText(std::format("\033[92mYou guessed it! Attempts: {} || The number was: {}\033[0m", Attempts, Guessed), consoleX);
        }
    }

    std::cin.ignore();
    std::cin.get();

    return 0;
}
