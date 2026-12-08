//brute.c
//this is a c file containing the sequential brute force algorithm for DBSCAN

#include "brute.h"
#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include <omp.h>


Point *read_points(const char *filename, int *numPoints)
{
    //variables
    //file pointer - open file for reading 
    FILE *filePointer = fopen(filename, "r");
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
        if(sscanf(lineOfFile, "%lf, %lf", &x, &y) != 2)
        {
            continue;
        }

        //we are dynamically creating space, if a file is bigger than expected
        if (index == max)
        {
            max *= 2;
            //make more space
            pointPointer = realloc(pointPointer, max * sizeof(Point));
        }
        //add the x y variables to the point
        pointPointer[index].x = x;
        pointPointer[index].y = y;
        index++;

    }
    //always close files after openeing
    fclose(filePointer);

    //record the number of points
    *numPoints = index;
    //return the points
    return pointPointer;
}



//find_neighbors
//checks a point to EVERY other point
//calls add_to_list to add neighbors to the core points list
//parameters:
//returns:
int find_neighbors(Point * points,  int n, double radius, int minPts, List * neighbors, int * isCore)
{
    double radius_sqrt = radius * radius;
    int coreCount = 0;
    double loopStart = omp_get_wtime();
    for(int i = 0; i < n; i++)
    {
        if(i %5000 == 0)
        {
            printf("\rprogress: (%d/%d) and elapsed: %.1f seconds", i, n, omp_get_wtime() - loopStart);
        }
        for(int j = 0; j < n; j++)
        {
            double distanceX = points[i].x - points[j].x;
            double distanceY = points[i].y - points[j].y;

            //in radius?
            if(distanceX * distanceX + distanceY * distanceY <= radius_sqrt)
            {
                add_to_list(&neighbors[i], j);
            }
        }
        //check if core
        isCore[i] = (neighbors[i].count >= minPts);
        coreCount += isCore[i];
    }
    return coreCount;
}
//creating space for neighbors and adding them to the list 
void add_to_list(List *nhbrList, int neighborIndex )
{
    //check if the list is full
    if(nhbrList->count == nhbrList->cap)
    {
        //if its empty place the cap at 8
        if (nhbrList->cap == 0)
        {
            nhbrList->cap = 8;
        }
        //if it needs a larger cap multiply it and -> 113
        else
        {
            nhbrList->cap = nhbrList->cap * 2;
        }
        //allocate more space for the list
        nhbrList->ids = realloc(nhbrList->ids, nhbrList->cap * sizeof(int));
        
        //if we run out of memory
        if(!nhbrList->ids)
        {
            fprintf(stderr, "memory error");
            exit(1);
        }
    }
    //add the neighbor to the list of neighbors of the point
    nhbrList->ids[nhbrList->count++] = neighborIndex;
}


//grow_clusters
//uses the neighbors list to lable and grow clusters
//parameters:
//returns:
int grow_clusters(int n, List *neighbors, int *isCore, int *labels)
{
    int numClusters = 0;
    int *queue = (int *) malloc(n * sizeof(int));
    for(int i = 0; i< n; i++)
    {
        labels[i] = UNVISITED;
    }
    for (int i =0; i < n; i++)
    {
        if(labels[i] != UNVISITED || !isCore[i])
        {
            continue;
        }

        int cluster_id = numClusters++;
        int front = 0; 
        int back= 0;
        labels[i] = cluster_id;
        queue[back++]=i;
        while ( front < back)
        {
            int current_point = queue[front++];
            if(!isCore[current_point])
            {
                continue;
            }
            for(int p = 0; p < neighbors[current_point].count; p++)
            {
                int next = neighbors[current_point].ids[p];
                if (labels[next] == UNVISITED)
                {
                    labels[next] = cluster_id;
                    queue[back++] = next;
                }
            }
        }
    }

    for(int i = 0; i< n ; i++)
    {
        if(labels[i] == UNVISITED)
        {
            labels[i] = NOISE;
        }
    }
    free(queue);
    return numClusters;
}


int main()
{
    //variables 
    char filename[256];
    double radius;
    int minPts;
    int numPoints = 0;
    Point *points = NULL;
    List *neighbors = NULL;
    int numClusters=0;
    int *isCore = NULL;
    int *labels = NULL;
    int coreCount = 0;
    double startTime;
    double neighborTime;
    int index;
    //say we have many different files we can test again wont it be easier for 
    //us to input the name in the cmd instead of editing the file
    
    //start pit with us taking file name from command line so we can
    // walk through the build with different sets 
    printf("please input a test file name:");
    //scan for that input
    if(scanf("%255s", filename)!= 1)
    {
        //write an error in case the file wasnt given 
        fprintf(stderr, "no file given\n");
        return 1;
    }
    //going to start with inputting radius and minpoints being defined on
    //command line so we can test it with differnt variables easily
    //radius:
    printf("please input the epsilon radius to test your set with: ");
    if(scanf("%lf",&radius) != 1)
    {
        fprintf(stderr, "issue with reading the radius");
        return 1;
    }
    //minpts:
    printf("please imput the minPts to test your set with: ");
    if(scanf("%d",&minPts) != 1)
    {
        fprintf(stderr,"error reading minPts");
        return 1;
    }
    //get the data into an array of points (point is struct with x and y)
    points = read_points(filename,&numPoints);

    //check that there were actually points
    if(numPoints == 0)
    {
        fprintf(stderr, "there are no points in %s \n",filename);
        return 1;
    }
    //let us know how many points were read
    printf("read %d points\n", numPoints);

    //allocate space for the points and the neighbors
    //we want list to start with ids null and count and cap at 0
    neighbors = calloc(numPoints, sizeof(List));
    //space for core points
    isCore = malloc(numPoints * sizeof(int));
    labels = malloc(numPoints * sizeof(int));

    //BIG PART
    //find core points, you check a point to EVERY other point
        //to do the testing and show the difference were going to get the
        //time it takes for this specific section
    startTime = omp_get_wtime();
    coreCount = find_neighbors(points, numPoints,radius,minPts, neighbors, isCore);
    neighborTime = omp_get_wtime() - startTime;
    //grow the clusters
    numClusters = grow_clusters(numPoints, neighbors, isCore, labels);
    printf("core points: %d\n", coreCount);
    printf("clusters: %d\n", numClusters);
    printf("neighbor time: %f seconds\n", neighborTime);

    

    //free the memory 
    for(index = 0; index < numPoints; index++)
    {
        //nThiseighbors ids first 
        free(neighbors[index].ids);
    }

    free(neighbors);
    free(isCore);
    free(labels);
    free(points);

    return 0; 
}
