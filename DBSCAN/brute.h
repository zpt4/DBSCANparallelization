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

#define UNVISITED -2
#define NOISE -1

//#define RADIUS X
//#define MINPTS 4



//datatypes
typedef struct 
{
	int *ids;
	int count;
	int cap;
}List;

typedef struct 
{
	double x;
	double y;
}Point;
//functions

//read_points
//this function reads our test files and adds them to an array.
//parameters:file name
//returns:
Point *read_points(const char *filename, int *numPoints);

//find_neighbors
//checks a point to EVERY other point
//calls add_to_list to add neighbors to the core points list
//parameters:
//returns:
int find_neighbors(Point * points,  int n, double radius, int minPts, List * neighbors, int * isCore);

//add_to_list
//adds neighbors to the core points list of neighbores
//parameters:
//returns:
void add_to_list(List *nhbrList, int neighborIndex );


//grow_clusters
//uses the neighbors list to lable and grow clusters
//parameters:
//returns:
int grow_clusters(int n, List *neighbors, int *isCore, int *labels);
#endif

