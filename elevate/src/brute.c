#include <stdio.h>
#include <stdlib.h>

/*Results are correct, just not in the correct order the uoabot checks. Started fixing the issue with selection sort.*/

/*Function to create 1D array*/
int *Make_1DArray(int x);

/*Functions used to sort array.*/
void selection_sort(int n, int *x);
void swap(int *a, int *b);

/*Combination generation function*/
int Calc(int *temp, int *dest, int numPeople, int numStops);
void generate_comb(int *dest, int numPeople, int numStops, int start, int current, int *temp, int *minCost, int *bestCombo);



/*Main body of brute function*/
void brute(int numPeople, int numStops, int *dest){
    int minCost = -1; /*Initialize minCost to -1.*/
    /*Create a 1D array to store the best combination*/
    int *bestCombo = Make_1DArray(numStops);

    /*Temporary array to store each combination*/
    int *temp = Make_1DArray(numStops); 
    
    /*Calling a recursion function to make sure all combination are generated*/
    generate_comb(dest, numPeople, numStops, 0, 0, temp, &minCost, bestCombo);
    
    
    /*Results.*/
    if(numStops == 0){
        printf("No lift stops\n");
    }
    else{
        selection_sort(numStops, bestCombo);
        printf("Lift stops are: ");
        if(bestCombo[0]==bestCombo[2]){
            for(int i = 0; i<2; i++){
                printf("%d ", bestCombo[i]); 
            }
        }
        else{
            for(int i = 0; i<numStops; i++){
                printf("%d ", bestCombo[i]); 
            }
        }
        printf("\n"); 
    }
    
    printf("The minimum cost is: %d\n", minCost);

    /*Free allocated memory*/
    free(bestCombo);
    free(temp);
}

/*Recursive function to generate all combinations*/
void generate_comb(int *dest, int numPeople, int numStops, int start, int current, int *temp, int *minCost, int *bestCombo){
    /*Base case.*/
    if(current == numStops){ /*If current and numStops are equal, then we have a complete combination*/
        int currentCost = Calc(temp, dest, numPeople, numStops); /*Calculate the cost of the current combination*/
    

        /*Keep the combination, only if it's the best so far.*/
        if(*minCost == -1 || currentCost < *minCost){
            *minCost = currentCost; /*If the current cost is smaller than the previous, then it replaces the mincost.*/
            for(int i = 0; i<numStops; i++){
                bestCombo[i] = temp[i];   /*Then, the floor is stored.*/
            }
        }
        return;  /*Needed otherwise it would crash.*/
    }
    
    /*Recursive case.*/
    for(int i =start; i<numPeople; i++){
        temp[current] = dest[i]; /*Store the current floor in the temporary array*/

        /*Call the function again to fill the next position*/
        generate_comb(dest, numPeople, numStops, i+1, current+1, temp, minCost, bestCombo);
    }

}

/*Function to find the combination with the smallest cost*/
int Calc(int *temp, int *dest, int numPeople, int numStops){
    int total_distance = 0;

    /*Calculate the cost of each person and find the closest stop.*/
    for(int i = 0; i<numPeople; i++){
        int personFloor = dest[i];
        /*No stops.*/
        int distance = abs(personFloor - 0);
        /*If yes stops, then find the closest one.*/
        for(int j = 0; j<numStops; j++){
            int GammaJack = abs(personFloor - temp[j]); /*Run out of variable names.*/
            if(GammaJack < distance){
                distance = GammaJack;  /*Replace the value if distance is smaller.*/
            }
        }
        total_distance += distance; /*Add the extra cost.*/
    }
    return total_distance; /*Return the value.*/
} 

/*Function to create a 1D array using malloc.*/
int *Make_1DArray(int x){
    int *array;
    array = malloc(x * sizeof(int));
    if (array == NULL){
        fprintf(stderr, "Failed to allocate.\n");
        exit(1);
    }
    return array;
}

/*Selection Sort array.*/
void selection_sort(int n, int *x){
    int i, j, min;
    for(i = 1 ; i <= n - 1 ; i++){
        min = i - 1;
        for(j = i ; j <= n - 1 ; j++){
            if (x[j] < x[min])
            min = j;
            swap(&x[i-1], &x[min]);
        }
    }
 
}

/*Swap function used for selection sort.*/
void swap(int *a, int *b){
    int tmp = *a;
    *a = *b;
    *b = tmp;
}