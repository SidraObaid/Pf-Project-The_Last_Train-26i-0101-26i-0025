#include "simulator.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;
int main() {
    // Player State Primitives
    int playerFloor = 1;
    int playerRoom = 1;
    int energy = INITIAL_ENERGY;
    int time = INITIAL_TIME;
    int score = INITIAL_SCORE;
    
    char inventory[MAX_INVENTORY_CAPACITY];
    int inventoryCount = 0;
    int emergencyTripsLeft = 0;

    // Objective State Booleans
    bool objectives[NUM_OBJECTIVES] = { false };

    // Building Connectivity & Entity Parallel Matrices
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1];
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] = { 0 };

    const char* mapFile = "data/building.txt";
    const char* initStateFile = "data/initial-state.txt";

    if (!loadBuildingMap(mapFile, horizontalConn, roomEntities, entityCounts)) {
        std::cerr << "Error: Could not load " << mapFile << "\n";
        return 1;
    }

    if (!loadInitialState(initStateFile, playerFloor, playerRoom, energy, time, score,
                          inventory, inventoryCount, objectives, emergencyTripsLeft)) {
        std::cerr << "Error: Could not load " << initStateFile << "\n";
        return 1;
    }

    std::cout << "===========================================\n";
    std::cout << " THE LAST TRAIN - SIMULATION INITIALIZED   \n";
    std::cout << "===========================================\n";
    ifstream saveFile("out/savegame.txt");
	if (saveFile.is_open())
	{
		saveFile.close();
		char answer;
		cout << "Enter Y if you want to resume saved game" << endl;
		cin >> answer;
		if (cin.fail())
		{	
			cout << "Invalid entry" << endl;
			return 1;
		}
		if (answer == 'y' || answer == 'Y')
		{
			if (!loadGameStateFromFile("out/savegame.txt", playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts))
			{
				cout << "Sorry, could not find your saved game" << endl;
				return 1;
			}
		}
	}
	//the player picks a starting room if the room isnt already resumed.
	if (!validateStartingRoom(playerFloor, playerRoom, horizontalConn))
	{
		cout << "Choose your starting room" << endl;
		renderAsciiBuilding(0, 0, horizontalConn, roomEntities, entityCounts);
	}
	while (!validateStartingRoom(playerFloor, playerRoom, horizontalConn))
	{
		cout << "Enter starting floor between 1-5" << endl;
		cin >> playerFloor;
		if (cin.fail())
		{
			cout << "Invalid input" << endl;
			cin.clear();
		}
		cout << "Enter starting room between 1-4" << endl;
		cin >> playerRoom;
		if (cin.fail())
		{
			cout << "Invalid input" << endl;
			cin.clear();
		}
		if ((playerFloor != 1 && playerFloor != 2 && playerFloor != 3 && playerFloor != 4 && playerFloor != 5) || (playerRoom != 1 && playerRoom!= 2 && playerRoom !=3 && playerRoom !=4))
		{	
			cout << "Invalid coordinates entered" << endl;
		}
	}
renderAsciiBuilding(playerFloor, playerRoom, horizontalConn, roomEntities, entityCounts);
    runSimulation(playerFloor, playerRoom, energy, time, score,
                  inventory, inventoryCount, objectives, emergencyTripsLeft,
                  horizontalConn, roomEntities, entityCounts);
	
    return 0;
}
