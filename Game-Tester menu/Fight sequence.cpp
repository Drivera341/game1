//fight sequence function, turn based fight w enemy
/*
#include <iostream>
#include <string>
#include <random> //not neccesary for this code, unless we want a better random later.
#include <cstdlib>
#include <ctime>
#include "mainCharacter.h"
//#include "enemy.h"

int random_number(int min, int max)
{
	return (std::rand() % (max - min + 1)) + min;

}

void enterBattle(mainCharacter& player)
{
	std::srand(std::time(0)); //Seeds rand generator with current time, pretty much random 
	int playerLevel = player.getLevel();

	std::cout << "You are entering battle against ";

	switch (playerLevel)
	{
	case 1:
		int random_monster = random_number(1, 3); //example of monster selection roll

		switch (random_monster)
		{
		case 1:
			//initialize monster 1
			std::cout << "monster 1\n";
			break;
		case 2:
			//initialize monster 2
			std::cout << "monster 2\n";
			break;
		case 3:
			//initialize monster 3
			std::cout << "monster 3\n";
			break;
		}
		break;

	case 2:
		int random_monster = random_number(4, 6); //example of monster selection roll
		
		switch (random_monster)
		{
		case 4:
			//initialize monster 4
			std::cout << "monster 4\n";
			break;
		case 5:
			//initialize monster 5
			std::cout << "monster 5\n";
			break;
		case 6:
			//initialize monster 6
			std::cout << "monster 6\n";
			break;
		}
		break;

	case 3:
		std::cout << "final boss\n";
	}

	/*
	displayStats(mainCharacter);
	displayStats(enemy);
}*/