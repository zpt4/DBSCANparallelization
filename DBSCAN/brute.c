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