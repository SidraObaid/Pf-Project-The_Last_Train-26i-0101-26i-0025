#include "viewer_iface.h"
#include "level.h"
#include "util.h"
#include <iostream>
using namespace std;
const char* OBJECTIVE_NAMES[16] = {"Master Key collected", "Clue Digit 4 fouond", "Clue Digit 2 foud", "Clue Digit 7 found", "Cabinet Unlocked", "Train Key Collected", "Fuse Collected", "Fuse Installed", "Lift Pass Collected", "Lift 2 Working", "Passenger Rescued", "Cat Carrier Collected", "Cat Rescued", "Train Prepared", "Mission Accomplished", "Mission Failed"};
const char* STAIR_TAGS[NUM_FLOORS] = { "S1   ", "S1 S2", "S2   ", "S3   ", "S3   " };
const char* LIFT2_TAGS[NUM_FLOORS] = { "  ", "L2", "  ", "L2", "L2" };
void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft)
{
	cout << "Position: F" << playerFloor << "-R" << playerRoom << endl;
	cout << "Energy: " << energy << endl;
	cout << "Time: " << time << endl;
	cout << "Score: " << score << endl;
	cout << "Inventory: ";
	if (inventoryCount <= 0)
		cout << "empty";
	for (int i = 0; i < inventoryCount && i < MAX_INVENTORY_CAPACITY; i++)
	{
		if (i > 0)
			cout << ", ";
		cout << getEntityName(inventory[i]);
	}
	cout << endl;
	cout << "Emergency trips left: " << emergencyTripsLeft << endl;
	cout << "KEY:-" << endl;
	cout << "< = Master Key      ) = EnergyPacks       \\ = Emergency Tolkit" << endl; 
	cout << "4 = Clue Digit      * = Fuse              ~ = Cat" << endl;
	cout << "; = Control Panel   ( = Lift Pass         ! = Injured Passenger" << endl;
	cout << "% = Medical Kit     $ = Emergency Access Card      2 = Clue Digit" << endl;
	cout << "7 = Clue Digit      ^ = Train Key         @ = Cat Carrier" << endl;
	cout << "& = Observation Token" << endl;
}
void renderRoomDetails(int floor, int room,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount)
{
	if (floor < 1 || floor> NUM_FLOORS || room< 1 || room > ROOMS_PER_FLOOR)
	{
		cout << "Invalid room" << endl;
		return;
	}
	cout << "Room F" << floor << "-R" << room << " contains:" << endl;
	if (entityCount <= 0)
	{
		cout << "Nothing here" << endl;
		return;
	}
	for (int i = 0; i < entityCount && i < MAX_ENTITIES_PER_ROOM; i++)
	{
		char symbol = roomEntities[floor - 1][room - 1][i];
		if (symbol == ENT_NONE)
			continue;
		cout << getEntityName(symbol)<< endl;
	}
}
void renderAsciiBuilding(int playerFloor, int playerRoom, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
	for (int f = NUM_FLOORS; f >= 1; f--)
	{
		cout << "F" << f << "  " << STAIR_TAGS[f - 1] << " ";
		for (int r = 1; r <= ROOMS_PER_FLOOR; r++)
		{	
			cout << "[";
			if (f == playerFloor && r == playerRoom)
				cout << "P";
			else
				cout << " ";
			for (int k = 0; k < MAX_ENTITIES_PER_ROOM; k++)
			{
				if (k < entityCounts[f - 1][r - 1])
					cout << roomEntities[f - 1][r - 1][k];
				else
					cout << " ";
			}
			cout << "]";
			//door, window, locked door, wall or lift 1
			if (r < ROOMS_PER_FLOOR)
			{
				char conn = horizontalConn[f - 1][r - 1];
				if (conn != CONN_NONE)
					cout << " " << conn << "  ";
				else if (f <= 2 && r == 2)
					cout << " L1 ";	
				else
					cout << "    ";
			}
		}
		cout << " " << LIFT2_TAGS[f - 1] << endl;
	}
	cout << "          ";
	for (int r = 1; r <= ROOMS_PER_FLOOR; r++)
		cout << "   R" << r << "       ";
	cout << endl;
	cout << "P: player position, D: door, W: window, L: locked door, #: wall, L1/L2: lifts, S1/S2/S3: stairs" << endl;
}
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
	cout << "Objectives list :" << endl;
	for (int i = 0; i < NUM_OBJECTIVES; i++)
	{
		if (objectives[i])
			cout << "[X] ";
		else
			cout << "[ ] ";
		cout << OBJECTIVE_NAMES[i] << endl;
	}
}
