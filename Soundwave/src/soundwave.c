#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

void info();

/* ----Wav file Arrays---- */
  char RIFF[4];
  uint32_t FileSize[4];
  char WAVE[4];
  char fmt[4];
  uint32_t Format[4];
  uint16_t WF[2];
  uint16_t MonoStereo[2];
  uint32_t SampleRate[4];
  uint32_t BytesPerSec[4];
  uint16_t BlockAlign[2];
  uint16_t BitsPerSample[2];
  char data[4];
  uint32_t SizeofData[4];


  int main(int argc, char *argv[]){
    if (argc >= 2){
        if (strcmp(argv[1],"info")==0){
            info();
        }
    }
  }


  void info(){}