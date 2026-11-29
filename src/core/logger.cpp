#include "logger.h"
#include "util.h"
#include <fstream>
#include <iostream>
#include <iomanip>
using namespace std;

// File persistence for savegame.txt and game_summary.txt using primitive variables

bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    ofstream file(filename);
    if(!file){
        cout<<"Could not open file for saving."<<endl;
        return false;}
    file<<playerFloor<<endl;
    file<<playerRoom<<endl;
    file<<energy<<endl;
    file<<time<<endl;
    file<<score<<endl;
    file<<emergencyTripsLeft<<endl;
    file<<inventoryCount<<endl;
    for(int i=0;i<inventoryCount;i++)
        file<<inventory[i]<<endl;
    for(int i=0;i<NUM_OBJECTIVES;i++)
        file<<objectives[i]<<endl;
    for(int f=0;f<NUM_FLOORS;f++){
        for(int r=0;r<ROOMS_PER_FLOOR;r++){
            file<<entityCounts[f][r]<<endl;
            for(int e=0;e<entityCounts[f][r];e++)
                file<<roomEntities[f][r][e]<<endl;}}
    file.close();
    cout<<"Game saved successfully."<<endl;
    return true;}

bool loadGameStateFromFile(const char* filename,
                         int& playerFloor, int& playerRoom,
                         int& energy, int& time, int& score,
                         char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                         bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                         char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    ifstream file(filename);
    if(!file){
        cout<<"Could not open file for loading."<<endl;
        return false;}
    file>>playerFloor;
    file>>playerRoom;
    file>>energy;
    file>>time;
    file>>score;
    file>>emergencyTripsLeft;
    file>>inventoryCount;
    for(int i=0;i<inventoryCount;i++)
        file>>inventory[i];
    for(int i=0;i<NUM_OBJECTIVES;i++)
        file>>objectives[i];
    for(int f=0;f<NUM_FLOORS;f++){
        for(int r=0;r<ROOMS_PER_FLOOR;r++){
            file>>entityCounts[f][r];
            for(int e=0;e<entityCounts[f][r];e++)
                file>>roomEntities[f][r][e];}}
    file.close();
    cout<<"Game loaded successfully."<<endl;
    return true;}

void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory) {
    ofstream file(filename);
    if(!file){
        cout<<"Could not open summary report file."<<endl;
        return;}
    file<<setw(35)<<"GAME SUMMARY REPORT"<<endl;
    if(victory==true || objectives[OBJ_MISSION_WON]==true)
        file<<"Outcome: VICTORY"<<endl;
    else
        file<<"Outcome:DEFEAT"<<endl;
    file<<"Score: "<<score<<endl;
    file<<"Remaining Energy: "<<remainingEnergy<<endl;
    file<<"Remaining Time: "<<remainingTime<<endl;
    file<<"Objectives:"<<endl;
    for(int i=0;i<NUM_OBJECTIVES;i++){
        if(i==OBJ_MISSION_WON)
            continue;
        if(i==OBJ_CLUE_4){
            file<<"Clue 4: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}
            
        else if(i==OBJ_CLUE_2){
            file<<"Clue 2: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}
            
        else if(i==OBJ_CLUE_7){
            file<<"Clue 7: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}
            
        else if(i==OBJ_MASTER_KEY){
            file<<"Master Key: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}
            
        else if(i==OBJ_FUSE_COLLECTED){
            file<<"Fuse Collected: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}
            
        else if(i==OBJ_LIFT_PASS){
            file<<"Lift Pass: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}
            
        else if(i==OBJ_TRAIN_KEY){
            file<<"Train Key: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}
            
        else if(i==OBJ_CAT_CARRIER){
            file<<"Cat Carrier: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}
            
        else if(i==OBJ_FUSE_INSTALLED){
            file<<"Fuse Installed: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}
            
        else if(i==OBJ_LIFT2_ACTIVE){
            file<<"Lift 2 Active: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}
            
        else if(i==OBJ_CAT_SECURED){
            file<<"Cat Secured: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}
            
        else if(i==OBJ_CABINET_UNLOCKED){
            file<<"Cabinet Unlocked: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}
            
        else if(i==OBJ_TRAIN_PREPARED){
            file<<"Train Prepared: ";
            // done/not done
        if(objectives[i]==true)
            file<<"DONE"<<endl;
        else if(objectives[i]==false)
            file<<"NOT DONE"<<endl;}}
        
    file.close();
    cout<<"Summary report written successfully."<<endl;}
