#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#include "WAV.h"


char Criff[] = "RIFF";
char Cwave[] = "WAVE";
char Cfmt[] = "fmt ";
char Cdata[] = "data";


/*---Info Subcommand---*/
void info(wav *Wav){  
    
  int x;                /*interger used for each byte of wav file, is usually casted as uint32_t, uint16_t or char*/
  int i;                /*interger used in for loops*/
  uint big =0;  
  int counter = 0; 

 /*For loops for fetching bytes and printing the desired output*/
  for (i=0; i<=3;i++){ 
    x = getbytes();
    if (x == -1) break;
    Wav->RIFF[i] = (char)x;
    counter++;
    if(Criff[i]!=Wav->RIFF[i]){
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
  big = Endianchange(Wav->FileSize); 
  uint realfilesize = big;
  printf("size of file: %u\n", big); 
  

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
  else{
    printf("size of format chunk: %u\n", big);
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
  else{
    printf("WAVE type format: %u\n", big);
  }

  for (i=0;i<=1;i++){
   x = getbytes();
     if (x == -1) break;
    Wav->MonoStereo[i] = (uint16_t)x;
    counter++;
  }
  uint monostereo = Endianchange16(Wav->MonoStereo);
  
  if (monostereo != 1 && monostereo !=2 ){
    fprintf(stderr, "Error! mono/stereo should be 1 or 2\n");
    exit (1);
  }
  else{
    printf("mono/stereo: %u\n", big);
  }
  
  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
    Wav->SampleRate[i] = (uint32_t)x;
    counter++;
  }
  uint sample = Endianchange(Wav->SampleRate);

  printf("sample rate: %u\n", sample);

  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
    Wav->BytesPerSec[i] = (uint32_t)x;
    counter++;
  }
  uint BPS = Endianchange(Wav->BytesPerSec);
  
  printf("Byte/sec: %u\n", BPS);
 

  for (i=0;i<=1;i++){
    x = getbytes();
    if (x == -1) break;
    Wav->BlockAlign[i] = (uint16_t)x;
    counter++;
  } 
  uint block = Endianchange16(Wav->BlockAlign);
  printf("block alignment: %u\n", block);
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
  uint bits = Endianchange16(Wav->BitsPerSample);
  
  if (bits != 8 && bits != 16){
    fprintf(stderr, "Error! bits/sample should be 8 or 16\n");
    exit (1);
  }
  else{
    printf("Bits/sample: %u\n", bits);
  }
  if(block != ((bits/8)*monostereo)){
    fprintf(stderr,"Error! block alignment should be bits per sample / 8 x mono/stereo\n");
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
  big =  Endianchange(Wav->SizeofData);
  printf("size of data chunk: %u\n", big);
  for(uint j=0;j<big;i++){
    x = getbytes();
    if (x == -1) break; 
    counter++;
  }
  
  //printf("counter=%d realfilesize=%d\n",counter,realfilesize);
  if(counter>(realfilesize+8)){
    fprintf(stderr,"Error! bad file size (found data past the expected end of file)\n");
    
    exit(1);
  }else if(counter<(realfilesize+8)){
    fprintf(stderr,"Error! insufficient data\n");
    exit(1);
  }
}

