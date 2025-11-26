#include "gameCoroutine.h"
#include <iostream>
#include <random>

Dialogue choose(std::shared_ptr<int> question)
{
	int minNumber = 1;
	int maxNumber = 100;
	std::mt19937 gen(std::random_device{}());
	std::uniform_int_distribution<> dist(minNumber, maxNumber);

	int random_number = dist(gen);

	while (true)
	{
		if (*question == random_number)
			co_yield 0;
		else if (*question > random_number)
			co_yield 1;
		else
			co_yield -1;
	}
}

Dialogue guess(std::shared_ptr<int> question)
{
	int minNumber = 1;
	int maxNumber = 100;
	int answer = 0;
	std::mt19937 gen(std::random_device{}());
	std::uniform_int_distribution<> dist(minNumber, maxNumber);

	co_yield answer = dist(gen);

	while (true)
	{
		if (*question == 0)
			co_return;
		if (*question == 1)
			maxNumber = answer - 1;
		else if (*question == -1)
			minNumber = answer + 1;

		std::uniform_int_distribution<> dist(minNumber, maxNumber);
		co_yield answer = dist(gen);
	}
}

int main()
{
	std::cout << "=== number guessing game between two coroutines ===\n";
	std::cout << "Rules:\n";
	std::cout << "- One coroutine picks a random number (1-100)\n";
	std::cout << "- The other coroutine tries to guess it\n";
	std::cout << "- Responses: -1 (too low), 0 (correct), 1 (too high)\n";
	std::cout << "- Winner: if guessed on EVEN step -> Chooser wins\n";
	std::cout << "          if guessed on ODD step -> Guesser wins\n";
	std::cout << "===================================================\n";

	auto chooser = choose(std::make_shared<int>(0));
	auto responder = guess(std::make_shared<int>(0));
	int guessValue = 0;
	int reaction = 0;

	for (int step = 1; true; ++step) {
		guessValue = responder.ask(reaction);
		reaction = chooser.ask(guessValue);

		std::cout << "Step " << step << ": " << guessValue << ", response: " << reaction << std::endl;

		if (reaction == 0) {

			if (step % 2 == 0)
				std::cout << "\nChooser won!";
			else
				std::cout << "\nGuesser won!";
			break;
		}
	}
	std::cout << "\n===================================================\n";
}