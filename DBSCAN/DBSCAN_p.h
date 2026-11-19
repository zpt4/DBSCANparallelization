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
#define UNVISITED -2
#define NOISE -1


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
    double minX,minY;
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
void add_to_list(List *nhbrList, int neighborIndex);

//find_neighbors_via_grid:
//uses the new build grid function to locate neighbors instead of comparing to 
//every other point 

//grid neighbors:
// creates the grid and then uses that grid to find neighbors
//parameters:
//returns:
Grid build_grid(int numPoints, Point *points, double radius);

//find_neighbors
//checks a point to EVERY other point
//calls add_to_list to add neighbors to the core points list
//parameters:
//returns:
int find_neighbors_via_grid(Point *point, int n, double radius, int minPts, Grid grid, List *neighbors, int *isCore);



//grow_clusters
//uses the neighbors list to lable and grow clusters
//parameters:
//returns:
int grow_clusters(int n, List *neighbors, int *isCore, int *labels);



#endif