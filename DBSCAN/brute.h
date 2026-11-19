//this is the h file for the brute force DBSCAN
#ifndef brute_H
#define brute_H

//includes
//file manipulation
#include <stdio.h>
//
#include <stdlib.h>
#include<string.h>

//defines
//#define RADIUS X
//#define MINPTS X


//datatypes
typedef struct{
    int *ids;
    int count;
    int cap;
}List;


//functions

//read_points
//this function reads our test files and adds them to an array.
//parameters:file name
//returns:
void read_points();

//find_neighbors
//checks a point to EVERY other point
//calls add_to_list to add neighbors to the core points list
//parameters:
//returns:
void find_neighbors();

//add_to_list
//adds neighbors to the core points list of neighbores
//parameters:
//returns:
void add_to_list();


//grow_clusters
//uses the neighbors list to lable and grow clusters
//parameters:
//returns:
void grow_clusters();

//dbscan algorithm 
void DBSCAN();

#endif

