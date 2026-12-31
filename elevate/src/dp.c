#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#define inf 1000000



/*Additional functions used.*/
int **Make_Array(int x, int y);
int maxxFloor(int *dest, int numPeople);
void Fill_Array2(int **Gazerbeam, int x, int y);

/*Formula,*/
int fw(int a, int b,int numPeople, int *dest);
int MDP(int numStops, int numPeople, int *dest, int **array, int numFloors, int **stops);


void dp(int numPeople, int numStops,int *dest){
    /*Find max floor.*/
    int numFloors = maxxFloor(dest, numPeople);

    /*Create a 2D array.*/
    int **M_array = Make_Array(numStops+1, numFloors+1);
    int **stops = Make_Array(numStops+1, numFloors+1);

    /*Pre fill array.*/
    Fill_Array2(M_array, numStops+1, numFloors+1);
    Fill_Array2(stops, numStops+1, numFloors+1);

    
    /*Call M to calculate cost.*/
    int totalcost1 = MDP(numStops, numPeople, dest, M_array, numFloors, stops);
    
    /*Print results.*/
    if(numStops == 0){
        printf("No lift stops\n"); /*If zero cost, print appropriate message.*/
    }
    else{
        int lucy = 0;
        int min = inf;
        
        /*print array.*/
        for(int i = 0; i<=numStops; i++){
            for(int j = 0; j<=numFloors; j++){
                printf("%d ", M_array[i][j]);
            }
            printf("\n");
        }
        /*Finding the best floor.*/
        for(int j = 0; j<=numFloors; j++){
            if(min > M_array[numStops][j]){
                lucy = j;                  /*keeping the j.*/
                min =  M_array[numStops][j];
            }
        }
        /*temporary used array and variable.*/
        int temp[numStops];
        int tmp = lucy;


        for(int s = numStops; s>0; s--){
            temp[s-1] = tmp;
            tmp = stops[s][tmp];
        }

        printf("Lift stops are: ");
        for(int i = 0; i<numStops; i++){
            printf("%d ", temp[i]);
        }
        printf("\n");
    }

    printf("The minimum cost is: %d\n", totalcost1);

    /*Free Memory.*/
    for(int i = 0; i <= numStops; i++) free(M_array[i]);
    free(M_array);
    for(int i = 0; i<= numStops; i++) free(stops[i]);
    free(stops);


    
}


int MDP(int numStops, int numPeople, int *dest, int **array, int numFloors, int **stops){
    /*Base case. No stops.*/
    for(int j = 0; j<=numFloors; j++){
        array[0][j] = fw(0, inf, numPeople, dest);
    }
    /*Loop*/
    for(int i = 1; i<=numStops; i++){
        for(int j = 0; j<= numFloors; j++){
            int MinCost = inf;
            int BestStop = -1;

            for(int k = 0; k<=j; k++){
                int total = array[i-1][k] - fw(k, inf, numPeople, dest) + fw(k, j, numPeople, dest) + fw(j, inf, numPeople, dest);

                if(total < MinCost){
                    MinCost = total;
                    BestStop = k;
                }
            }
            array[i][j] = MinCost; /*Keep min cost*/
            stops[i][j] = BestStop; /*keep floor.*/
        }
    }
    /*Determine which is least cost.*/
    int Min = inf;
    for(int j=0; j<=numFloors; j++){
        if(array[numStops][j]<Min){
            Min = array[numStops][j];
        }
    }
    return Min;
}


/*fw formula to calculate the distance between floors.*/
int fw(int a, int b,int numPeople, int *dest){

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



/*Function to create a 2D array*/
int **Make_Array(int x, int y){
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


/*Additional function to find the max floor.*/
int maxxFloor(int *dest, int numPeople){
    int floor = 0;
    for(int i = 0; i<numPeople; i++){
        if(dest[i]>floor){
            floor=dest[i];
        }
    }
    return floor;
}

/*Function to prefill 2D array.*/
void Fill_Array2(int **Gazerbeam, int x, int y){  //please dont mind the name, I'm out of ideas atp.
    for(int i = 0; i<x; i++){
        for(int j = 0; j<y; j++){
            Gazerbeam[i][j] = -1;
        }
    }
}