#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "elevate.h" /*Header file for inclusion of all the methods functions.*/

int *fileopen(int *x, int *y, const char* txt);

int main(int argc, char *argv[]){
   if(argc<2){
      fprintf(stderr,"incorrect input!");
      exit(1);
   }
   int numPeople = 0;
   int numStops = 0;
   int *dest = fileopen(&numPeople,&numStops,argv[1]);
   if(dest == NULL){
      return 1;
   }
   if(argc >= 3){
      if(strcmp(argv[2],"--mode=recurse")==0){
         recurse(numPeople, numStops, dest);
      }
      else if(strcmp(argv[2],"--mode=dp")==0){
         
      }
      else if(strcmp(argv[2], "--mode=brute")==0){
         brute(numPeople, numStops, dest);
      }
      else if(strcmp(argv[2], "--mode=memoize")==0){
         memoize(numPeople, numStops, dest);
      }   
   }
   else if(argc >= 4){
      if((strcmp(argv[2],"--mode=dp")==0) && (strcmp(argv[3], "--debug")==0)){
         dp(numPeople, numStops, dest);
      }
   }
   else{
      dp(numPeople, numStops, dest);
   }
   
   free(dest);
   return 0;
}

/*Function used to open and read text files.*/
int *fileopen(int *x, int *y, const char* txt){ 
   
   FILE *file = fopen(txt, "r");
   if(file == NULL){
      fprintf(stderr, "Failed to open!");
      exit(1);
   }
   /*Interger variables to store number of people and stops.*/
   if(fscanf(file, "%d %d", x, y)!=2){   
      fprintf(stderr, "Failed to store values!");
      fclose(file);
      exit(1);

   }
   /*Array to store the floors.*/
   int *array;                                
   array = malloc(*x * sizeof(int));
   if (array == NULL){
      fprintf(stderr, "Failed to allocate.\n");
      fclose(file);
      exit(1);
   }
   /*Read the floors from the file into the array*/
   for(int i=0; i< *x; i++){
      if(fscanf(file, "%d", &array[i])!=1){
         fprintf(stderr, "Failed to fill array!");
      }
   }
   fclose(file);
   return array;
}