#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>


#include "WAV.h"


/*---Info Check---*/
void check(wav *Wav){     /*Function fetching bytes and checking for errors.*/
  int x;                  /*interger used for each byte of wav file, is usually casted as uint32_t, uint16_t or char*/
  int i;                  /*interger used in for loops*/
  uint big;               /*uinsingned interger used to store the value of each array after changing from little to big endians.*/
  uint counter=0;

  /*Arrays with the correct spelling of the headers*/
  char Criff[] = "RIFF";
  char Cwave[] = "WAVE";
  char Cfmt[] = "fmt ";
  char Cdata[] = "data";
  
 /*For loops for fetching bytes.*/
  for (i=0; i<=3;i++){ 
    x = getbytes();
    if (x == -1) break;
    Wav->RIFF[i] = (char)x;
    counter++;
    if((Criff[i]!=Wav->RIFF[i])){
       fprintf(stderr, "Error! \"RIFF\" not found\n"); 
       exit(1);
    } 
  }
  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
    Wav->FileSize[i] = (uint32_t)x;
    counter++;
  }
  //uint realfilesize = Endianchange(FileSize);
  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
     Wav->WAVE[i] = (char)x;
     counter++;
     if((Cwave[i]!=Wav->WAVE[i])){
       fprintf(stderr, "Error! \"WAVE\" not found\n"); 
       exit(1);
   }
  } 
  for (i =0; i<=3; i++){
    x = getbytes();
     if (x == -1) break;
    Wav->fmt[i] = (char)x;
    counter++;
    if((Cfmt[i]!=Wav->fmt[i])){
       fprintf(stderr, "Error! \"fmt \" not found\n");
       exit(1);
    }
  } 
  for (i=0; i<=3;i++){
     x = getbytes();
     if (x == -1) break;
    Wav->Format[i] = (uint32_t)x;
    counter++;
  }
  big = Endianchange(Wav->Format);
  if ((big != 16)){
    fprintf(stderr, "Error! size of format chunk should be 16\n");
    exit (1);
  }
  for (i =0; i<=1; i++){
     x = getbytes();
     if (x == -1) break;
    Wav->WF[i] = (uint16_t)x;
    counter++;
  }
  big = Endianchange16(Wav->WF);
  if (big != 1){
    fprintf(stderr, "Error! WAVE type format should be 1\n");
    exit (1);
  }
  for (i=0;i<=1;i++){
   x = getbytes();
     if (x == -1) break;
    Wav->MonoStereo[i] = (uint16_t)x;
    counter++;
  }
  big = Endianchange16(Wav->MonoStereo);
  if (big != 1 && big !=2 ){
    fprintf(stderr, "Error! mono/stereo should be 1 or 2\n");
    exit (1);
  }
  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
    Wav->SampleRate[i] = (uint32_t)x;
    counter++;
  }
  uint sample = Endianchange(Wav->SampleRate);
  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
    Wav->BytesPerSec[i] = (uint32_t)x;
    counter++;
  }
  uint BPS = Endianchange(Wav->BytesPerSec);
  for (i=0;i<=1;i++){
    x = getbytes();
    if (x == -1) break;
    Wav->BlockAlign[i] = (uint16_t)x;;
    counter++;
  } 
  uint block = Endianchange16(Wav->BlockAlign);
  if (BPS != (sample*block)){
    fprintf(stderr, "Error! bytes/second should be sample rate x block alignment\n");
    exit (1);
  }
  for (i=0;i<2;i++){
    x = getbytes();
    if (x == -1) break;
    Wav->BitsPerSample[i] = (uint16_t)x;
    counter++;
  } 
  big = Endianchange16(Wav->BitsPerSample);
  if (big != 8 && big != 16){
    fprintf(stderr, "Error! bits/sample should be 8 or 16\n");
    exit (1);
  }
  for (i=0;i<4;i++){
    x = getbytes();
    if (x == -1) break;
      Wav->data[i] = (uint32_t)x;
      counter++;
      if((Cdata[i] != Wav->data[i])){
       fprintf(stderr, "Error! \"data\" not found\n");
       exit(1);
      } 
  }
  for (i=0; i<4; i++){
    x = getbytes();
    if (x == -1) break;
    Wav->SizeofData[i] = (uint32_t)x;
    counter++;
  }
  big = Endianchange(Wav->SizeofData);

  /*for(uint j=0;j<big;i++){
    x = getbytes();
    if (x == -1) break; 
    counter++;
  }*/
  /*if(counter>(realfilesize+8)){
    fprintf(stderr,"Error! bad file size (found data past the expected end of file)\n");
    
    exit(1);
  }else if(counter<(realfilesize+8)){
    fprintf(stderr,"Error! insufficient data\n");
    exit(1);
  }*/
}