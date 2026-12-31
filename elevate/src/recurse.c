#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

/*Infinity.*/
#define inf 10000000

/*Functions used.*/
/*Given Formula.*/
int fw_R(int a, int b,int numPeople, int *dest);
int M(int i, int j, int numPeople, int *dest);

/*extra function.*/
int MaxFloor(int *dest, int numPeople);


/*main body for recurse.*/
void recurse(int numPeople, int numStops, int *dest){

    /*Finding the max floor.*/
    int numFloors = MaxFloor(dest, numPeople);

    /*initialising min cost and last stop.*/
    int cost = INT_MAX;
    int LastStop = -1;
    
    /*Using a nested loop to check all combinations.*/
    for(int j = 0; j<=numFloors; j++){
        int lucy = M(numStops, j, numPeople, dest);  //name is due to my late cat.
        if(lucy < cost && lucy >= 0){ /*Changing value only when the new is better than current.*/
            cost = lucy;
            LastStop = j; /*Keeping j to see last stop.*/
        }
    }
    /*Print results.*/
    /*Output differs when there are no stops.*/
    if(numStops != 0){
        printf("Last stop at floor: %d\n", LastStop);
    }
    else{
       printf("No lift stops\n");
    }
    
    printf("The minimum cost is: %d \n", cost);
    
}

/*Function based on M formula.*/
int M(int i, int j, int numPeople, int *dest){
    
    /*Base case.*/
    if(i == 0){
        /*No stops.*/
        return fw_R(0, inf, numPeople, dest);
    }

    /*initialising min with max value.*/
    int min = INT_MAX;

    /*Loop for k in formula.*/
    for(int k = 0; k<=j; k++){
        int previous = M(i-1, k, numPeople, dest); /*Creating Mi-1,k*/

        int current1 = fw_R(k, inf, numPeople, dest); /*fw(k,inf)*/
        int current2 = fw_R(k, j, numPeople, dest);   /*fw(k,j)*/
        int current3 = fw_R(j, inf, numPeople, dest);  /*fw(j,inf)*/

        int result = previous - current1 + current2 + current3; /*Calculating the result.*/
        if(result < min){ /*If result is smaller than the given limit(=max value), then replace it's value.*/
            min = result;
        }
    }
    return min; /*Return the new cost.*/
}

/*fw formula to calculate the distance between floors.*/
int fw_R(int a, int b,int numPeople, int *dest){

    /*Initialise cost to zero.*/
    int totalCost = 0;

    /*Loop to compare distance between floors.*/
    for(int i = 0; i<numPeople; i++){
        int personFloor = dest[i]; /*d floor*/
        
        /*To avoid extra ifs, add distA when b is bigger or equal to inf*/
        if(b>=inf && personFloor>=a){
            totalCost+= abs(personFloor - a);
        }
        else{
            if(personFloor>=a && personFloor<=b){
                /*Distance between d floor and a floor*/
                int distA = abs(personFloor - a);
                int distB = abs(personFloor - b);
                if(distA>distB){
                   totalCost+=distB; 
                }
                else if(distB>distA){
                    totalCost+=distA;
                }
                else{
                    totalCost+=distA;
                }
                
            }
            
        }
    }
    /*Return the individula cost.*/
   // printf("%d \n", totalCost);
    return totalCost;
}

/*Additional function to find the max floor.*/
int MaxFloor(int *dest, int numPeople){
    int floor = -1;
    for(int i = 0; i<numPeople; i++){
        if(dest[i]>floor){
            floor=dest[i];
        }
    }
    return floor;
}
