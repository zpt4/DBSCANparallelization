//brute.c
//this is a c file containing the sequential brute force algorithm for 
//DBSCAN

#include "brute.h"
#include <stdio.h>
#include <stdlib.h>
#include<string.h>

void read_points(const char *filename, int array[][])
{
    //variables 
    FILE *filePointer = fopen("filename", "r");
    //row variable 
    double row = 0;
    //col variable
    double col = 0; 


    //open file for reading and check that it does so without errors
    if (filePointer == NULL)
    {
        fprintf(stderr,"Unable to open file:%s\n",filename);
        exit(1);
    }


    //always close files 
    close(filePointer)

}
//find_neighbors
//checks a point to EVERY other point
//calls add_to_list to add neighbors to the core points list
//parameters:
//returns:
int find_neighbors(Points * point,  int n, double radius, int minPts, List * neighbors, int * isCore);
{
    double radius_sqrt = radius * radius;

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            double distanceX = point[i].x - point[j].x;
            double distanceY = point[i].y - point[j].y;

            //in radius?
            if(distanceX * distanceX + distanceY * distanceY <= radius_sqrt)
            {
                add_to_list(&neighbors[i], j);
            }
        }
        //check if core
        isCore[i] = (neighbors[i].count >= mtsPts);
    }
}
int main()
{
    //variables 
    const char *filename; 

    //question: do we want the user to choose the file to test aginst? 
    //say we have many different files we can test again wont it be easier for 
    //us to input the name in the cmd instead of editing the file
    
    printf("please input a test file name:");

    //scan for that input 
    scanf("%s", *filename);

    //get the data into a 2 d array 

}
