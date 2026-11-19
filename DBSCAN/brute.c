//brute.c
//this is a c file containing the sequential brute force algorithm for 
//DBSCAN

#include "brute.h"
#include <stdio.h>
#include <stdlib.h>
#include<string.h>

static Point *read_points(const char *filename, int *numPoints)
{
    //variables
    //file pointer - open file for reading 
    FILE *filePointer = fopen("filename", "r");
    //max and index and xy
    int max = 1024;
    int index =0;
    double x;
    double y;
    char lineOfFile[256];

    //check if the file was opend first
    if (!filePointer)
    {
        perror(filename);
        exit(1);
    }

    //initalize the pointer of point for size of point
    Point *pointPointer = malloc(max*sizeof(Point));

    //fgets will return NULL at EOF
    while(fgets(lineOfFile, sizeof(lineOfFile), filePointer))
    {
        //get the contents of the file
        fscanf(filePointer,"%lf,%lf", &x,&y);

        //we are dynamically creating space, if a file is bigger than expected
        if (index == max)
        {
            max *= 2;
            //make more space
            filePointer = realloc(filePointer, max * sizeof(Point))
        }
        //add the x y variables to the point
        PointPointer[index].x = x;
        PointPointer[index].y = y;
        index++;

        ///////
        //quick check to be deleted later
        int i = 0;
        printf("point %i, x = %d, y = %d", i,x,y);
        //////////

    }
    //always close files after openeing
    fclose(filePointer);

    //record the number of points
    *numPoints = index;
    //return the points
    return pointPointer;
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

    //BIG PART
    //find core points, you check a point to EVERY other point
        //i think this will use add to list to create the lists of neighbors 
            //of a core point 

    //grow the clusters

}
