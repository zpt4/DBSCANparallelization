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


    }
    //always close files after openeing
    fclose(filePointer);

    //record the number of points
    *numPoints = index;
    //return the points
    return pointPointer;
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


Grid build_grid(int numPoints, Point *points, double radius )
{
    //variables 
    int searchIndex = 0;
    double minX = points[0].x;
    double minY = points[0].y;
    double maxX = points[0].x;
    double maxY = points[0].y;
    double width = 0;
    double height = 0;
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
int find_neighbors_via_grid(Point * point,  int n, double radius, int minPts, Grid grid, List * neighbors, int * isCore)
{
    double radius_sqrt = radius * radius;
    int coreCount = 0;
    int i,j,k,row,col;
    int rowOffSet,colOffSet;
    int checkRow, checkCol;
    int cell;
    double distanceX,distanceY;

    omp_set_num_threads(4);
//this will get the openMP line later
    #pragma omp parallel for schedule(dynamic) private(i,j,k,row,col,rowOffSet,colOffSet,checkRow,checkCol,cell,distanceX,distanceY) reduction(+:coreCount)
    for(i = 0; i < n; i++)
    {
        //find what cell the point is in 
        col = (int)((point[i].x - grid.minX) / radius);
        row = (int)((point[i].y - grid.minY)/radius);
        //to be able to look at the points in the surrounding cells we need to 
        //know where we are at, row, col
        //recalculating here just makes it so we arent storing more values
        //it doesnt cost much to just recalc

        //so now we search the block of cells around i
        for (rowOffSet = -1; rowOffSet <= 1; rowOffSet++)
        {
            for(colOffSet = -1; colOffSet <=1; colOffSet++)
            {
                //find which row and col to check that lay around point i
                checkRow = row + rowOffSet;
                checkCol = col + colOffSet;

                //what if its at the edge of the grid? 
                if(checkCol < 0 || checkCol >= grid.numCols || checkRow < 0 || checkRow >= grid.numRows)
                {
                    //skip them
                    continue;
                }
                cell = checkRow * grid.numCols + checkCol;

                //same as brute force 
                for(k = 0; k < grid.cells[cell].count; k++)
                {
                    j = grid.cells[cell].ids[k];
                    distanceX = point[i].x - point[j].x;
                    distanceY = point[i].y - point[j].y;
                    
                    //add to the neighbors 
                    if(distanceX * distanceX + distanceY * distanceY <= radius_sqrt)
                    {
                        add_to_list(&neighbors[i],j);
                    }
                }
            }
        }
        isCore[i] = (neighbors[i].count >= minPts);
        coreCount += isCore[i];
    }
    return coreCount;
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
    int numClusters = 0;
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
    if(scanf("%255s", filename) != 1)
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

    //building the grid 
    startTime = omp_get_wtime();
    grid = build_grid(numPoints, points, radius);
    gridTime = omp_get_wtime() - startTime;

    //BIG PART
    //find core points, you check a point to EVERY other point
        //to do the testing and show the difference were going to get the
        //time it takes for this specific section
    startTime = omp_get_wtime();
    coreCount = find_neighbors_via_grid(points,
        numPoints,radius,minPts, grid, neighbors, isCore);
    neighborTime = omp_get_wtime() - startTime;

    //grow the clusters
    numClusters = grow_clusters(numPoints, neighbors, isCore, labels);
    printf("core points: %d\n", coreCount);
    printf("clusters: %d\n", numClusters);
    printf("grid time: %f seconds\n", gridTime);
    printf("neighbor time: %f seconds\n", neighborTime);

    //free the memory 
    for(index = 0; index < numPoints; index++)
    {
        //neighbors ids first 
        free(neighbors[index].ids);
    }

    for(index = 0; index < grid.totalCellCount; index++)
    {
        free(grid.cells[index].ids);
    }
    
    free(grid.cells); 
    free(neighbors);
    free(isCore);
    free(labels);
    free(points);

    return 0; 
}