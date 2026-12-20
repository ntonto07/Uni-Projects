#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#include "WAV.h"


/*---MAIN FUNCTION---*/

  int main(int argc, char *argv[]){
    wav Wav;

    if (argc >= 2){
        if (strcmp(argv[1],"info")==0){
            info(&Wav);
        }
    }
  }
