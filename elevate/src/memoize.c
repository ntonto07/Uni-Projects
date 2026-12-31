#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

/*Infinity.*/
#define inf 10000000

/*Functions used.*/
int *Make_1dArray(int x);
int **Make2DArray(int x, int y);
int maxFloor(int *dest, int numPeople);
void Fill_Array(int **Gazerbeam, int x, int y);


/*Given Formula. Adjustments made for memoize.*/
int fw_M(int a, int b,int numPeople, int *dest);
int MM(int numStops, int current, int numPeople, int *dest, int **M, int **Stop);

void memoize(int numPeople, int numStops, int *dest){
    /*Find max floor*/
    int numFloors = maxFloor(dest, numPeople);

    /*Create a 2D array for Mi,j and 2D array for last stop.*/
    int **M = Make2DArray(numStops+1, numFloors+1);
    int **Stop = Make2DArray(numStops+1, numFloors+1);
    
    /*prefill array*/
    Fill_Array(M, numStops+1, numFloors+1);
    Fill_Array(Stop, numStops+1, numFloors+1);

    int last = -1;
    int min = inf;
    int end_cost = 0;

    

    for(int j = 0; j<=numFloors; j++){
        end_cost = MM(numStops, j, numPeople, dest, M, Stop);  
    }
    /*Print results.*/
    if(numStops == 0){
        printf("No lift stops\n");
    }
    else{
        for(int i = 0; i<= numFloors; i++){
            int temp = MM(numStops, i, numPeople, dest, M, Stop);
            if(temp < min){
                min = temp;
                last = i;
            }
        }
        printf("Last stop at floor: %d\n", last); 
    }
    
    printf("The minimum cost is: %d\n", end_cost);

   /*Free Memory.*/
    for(int i = 0; i <= numStops; i++) free(M[i]);
    free(M);
    for(int i = 0; i<= numStops; i++) free(Stop[i]);
    free(Stop);
   

}




/*Function based on M formula.*/
int MM(int i, int j, int numPeople, int *dest, int **M, int **Stop){
    int MinCost = inf;

    /*Base case. No stops.*/
    if((i == 1) && (M[0][j] == -1)){
       return M[0][j] = fw_M(0, inf, numPeople, dest);
    }


    /*Checking array if it has been already calculated.*/
    if(M[i][j] != -1){
        return M[i][j];
    }

    /*Loop.*/
    for(int k = 0; k<j; k++){
        /*Distance  - Cost between current floor and next floor.*/
        int tmp = MM(i-1,k,numPeople,dest,M,Stop);


        /*Calculating total cost.*/
        int total = tmp - fw_M(k,inf,numPeople,dest) + fw_M(k,j,numPeople,dest) + fw_M(j,inf,numPeople,dest);
        
        /*If end cost is lesser than previous, replace it.*/
        if(total < MinCost){
            MinCost = total;
            /*Keep last stop as well.*/
            Stop[i][j] = k;
        }
    }

    /*Update array to keep previous results.*/
    M[i][j] = MinCost;
    return MinCost;

}

/*fw formula to calculate the distance between floors.*/
int fw_M(int a, int b,int numPeople, int *dest){

    /*Initialise cost to zero.*/
    int totalCost = 0;

    /*Loop to compare distance between floors.*/
    for(int i = 0; i<numPeople; i++){
        int personFloor = dest[i]; /*d floor*/
        
        /*To avoid extra ifs, add distA when b is bigger or equal to inf*/
        if(b>=inf){
            if(personFloor>=a){
                totalCost += abs(personFloor - a);   
            }
        }
        else{
            if(personFloor >= a && personFloor <= b){
                /*Distance between d floor and a floor*/
                int distA = abs(personFloor - a);
                int distB = abs(personFloor - b);
                /*Checking to see which cost is smaller.*/
                totalCost += (distA < distB) ? distA : distB;
                
            }
            
        }
    }
    /*Return the individula cost.*/
    return totalCost;
}

/*Function to create a 1D array using malloc.*/
int *Make_1dArray(int x){
    int *array;
    array = malloc(x * sizeof(int));
    if (array == NULL){
        fprintf(stderr, "Failed to allocate.\n");
        exit(1);
    }
    return array;
}

/*Additional function to find the max floor.*/
int maxFloor(int *dest, int numPeople){
    int floor = 0;
    for(int i = 0; i<numPeople; i++){
        if(dest[i]>floor){
            floor=dest[i];
        }
    }
    return floor;
}

/*Function to create a 2D array.*/
int **Make2DArray(int x, int y){
    
    int **array;
    array = malloc(x * sizeof(int*));
    if (array == NULL){
        fprintf(stderr, "Failed to allocate.\n");
        exit(1);
    }
    for(int i=0;i<x;i++){
        array[i] = malloc(y * sizeof(int));
        if(array[i] == NULL){
           fprintf(stderr, "Failed to allocate.\n");
           exit(1);
        }
    }
    return array;

}

/*Function to prefill 2D array.*/
void Fill_Array(int **Gazerbeam, int x, int y){  //please dont mind the name, I'm out of ideas atp.
    for(int i = 0; i<x; i++){
        for(int j = 0; j<y; j++){
            Gazerbeam[i][j] = -1;
        }
    }
}
