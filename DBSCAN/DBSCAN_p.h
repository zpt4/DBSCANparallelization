//this is the h file for the brute force DBSCAN
#ifndef brute_H
#define brute_H

//includes
//file manipulation
#include <stdio.h>
//
#include <stdlib.h>
#include<string.h>
#include <omp.h>

//defines
//#define RADIUS 
//#define MINPTS 


//datatypes
typedef struct{
    int *ids;
    int count;
    int cap;
}List;

typedef struct{
    double x,y;
}Point;

typedef struct{
    int minX,minY;
    double radius;
    int numCols, numRows, totalCellCount;
    List *cells;
}Grid;


//functions

//read_points
//this function reads our test files and adds them to an array.
//parameters:file name
//returns:numPoints
Point *read_points(const char *fileName, int *numPoints);

//add_to_list
//adds neighbors to the core points list of neighbores
//parameters:
//returns:
static void add_to_list(List *list, int id);

//grid neighbors:
// creates the grid and then uses that grid to find neighbors
//parameters:
//returns:
void build_grid();

//find_neighbors
//checks a point to EVERY other point
//calls add_to_list to add neighbors to the core points list
//parameters:
//returns:
int find_neighbors(Point *point, int n, double radius, int minPts, List *neighbors, int *isCore);



//grow_clusters
//uses the neighbors list to lable and grow clusters
//parameters:
//returns:
void grow_clusters();



#endif