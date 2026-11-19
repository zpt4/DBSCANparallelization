//brute.c
//this is a c file containing the sequential brute force algorithm for
//DBSCAN

#include "DBSCAN_p.h"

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
        //get the contents of the line, lines that are not numbers (header) are skipped
        if (sscanf(lineOfFile,"%lf,%lf", &x,&y) != 2)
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

        ///////
        //quick check to be deleted later
        printf("point %i, x = %f, y = %f\n", index-1, x, y);
        //////////

    }
    //always close files after openeing
    fclose(filePointer);

    //record the number of points
    *numPoints = index;
    //return the points
    return pointPointer;
}
//creating space for neighbors and adding them to the list 
static void add_to_list(List *nhbrList, int neighborIndex )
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

Grid build_grid(int numPoints, Point *points, double radius )
{
    //variables 
    int searchIndex = 0;
    double minX = points[0].x;
    double minY = points[0].y;
    double maxX = points[0].x;
    double maxY = points[0].y;
    int width = 0;
    int height = 0;
    int totalCellCount = 0;
    int numCols = 0;
    int numRows = 0;
    int *cellID = NULL;
    List *cells = NULL;
    Grid grid;

    //find the edges of the grid:
    for(searchIndex = 0; searchIndex < numPoints; searchIndex++)
    {
        //find the min x and y values 
        //minX
        if(points[searchIndex].x < minX)
        {
            minX = points[searchIndex].x;
        }
        //minY
        if (points[searchIndex].y < minY)
        {
            minY = points[searchIndex].y;
        }
        //find max values
        //maxX
        if(points[searchIndex].x > maxX)
        {
            maxX = points[searchIndex].x;
        }
        //maxY
        if(points[searchIndex].y > maxY)
        {
            maxY = points[searchIndex].y;
        }
        
    }
    //find the size of the grid using min and max and the radius
    //width
    width = maxX - minX;
    height = maxY - minY;

    //find how many cells there are
    numCols = (int)(width/radius) + 1;
    numRows = (int)(height / radius) + 1;
    totalCellCount = numCols * numRows;

    //make space for a cell ID 
    cellID = malloc(numPoints * sizeof(int));
    if(!cellID)
    {
        fprintf(stderr, "memory issue\n");
        exit(1);
    }

    //identify whuch cell each point is in
    //devide each point distance from the edge by the radius and round down
    //loop through the points and find its distance to the edge wall 
    for(searchIndex = 0; searchIndex < numPoints; searchIndex++)
    {
        //distance to x wall 
        int colCell = (points[searchIndex].x - minX)/radius;
        int rowCell = (points[searchIndex].y - minY)/radius;
        cellID[searchIndex] = rowCell * numCols + colCell;
    }

    //count how many points are in each cell 
    cells = calloc(totalCellCount, sizeof(List));
    if(!cells)
    {
        fprintf(stderr,"memory issue\n");
        exit(1);
    }

    //
    for(searchIndex = 0; searchIndex < numPoints; searchIndex++)
    {
        add_to_list(&cells[cellID[searchIndex]], searchIndex);
    }

    //free memory 
    free(cellID);
    
    //fill struct
    grid.minX = minX;
    grid.minY = minY;
    grid.radius = radius;
    grid.numCols = numCols;
    grid.numRows = numRows;
    grid.totalCellCount = totalCellCount;
    grid.cells = cells;
    
    return grid;
}


//find_neighbors
//checks a point to EVERY other point
//calls add_to_list to add neighbors to the core points list
//parameters:
//returns: the number of core points found
int find_neighbors(Point * point,  int n, double radius, int minPts, List * neighbors, int * isCore)
{
    double radius_sqrt = radius * radius;
    int coreCount = 0;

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
        isCore[i] = (neighbors[i].count >= minPts);
        coreCount += isCore[i];
    }
    return coreCount;
}

////
//grow clusters 
////

int main()
{
    //variables
    char filename[256];
    double radius;
    int minPts;
    int numPoints = 0;
    Point *points = NULL;
    List *neighbors = NULL;
    int *isCore = NULL;
    int *labels = NULL;
    int coreCount = 0;
    double startTime;
    double neighborTime;
    int index;
    Grid grid;
    double gridTime;
    
    //start pit with us taking file name from command line so we can
    // walk through the build with different sets 
    printf("please input a test file name:");
    //scan for that input
    if(scanf("%255s", filename))
    {
        //write an error in case the file wasnt given 
        fprintf(stderr, "not file given\n");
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

    //building the grid 
    startTime = omp_get_wtime();
    grid = build_grid(numPoints, points, radius);
    gridTime = omp_get_wtime() - startTime;

    //BIG PART
    //find core points, you check a point to EVERY other point
        //to do the testing and show the difference were going to get the
        //time it takes for this specific section
    startTime = omp_get_wtime();
    coreCount = find_neighbors(points,
        numPoints,radius,minPts, neighbors, isCore);
    neighborTime = omp_get_wtime() - startTime;

    //grow the clusters


    //free the memory 
    for(index = 0; index < numPoints; index++)
    {
        //neighbors ids first 
        free(neighbors[index].ids);
    }

    for(index = o; index < grid.totalCellCount; index++)
    {
        free(grid.cells[i].ids);
    }
    
    free(grid.cells); 
    free(neighbors);
    free(isCore);
    free(labels);
    free(points);

    return 0; 
}