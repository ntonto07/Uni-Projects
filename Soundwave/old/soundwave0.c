#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

/*Subcommands*/
void info();
void rate();
void channel(); 
void volume(double multiplier);
void generate();

/*Fuctions used*/
int32_t getbytes();
uint Endianchange(uint32_t array[]);
uint Endianchange16(uint16_t array[]);
void putbytes(char, double);
void mysound(int dur, int sr, double fm, double fc, double mi, double amp);



/*Wav file Arrays*/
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
    else if(strcmp(argv[1],"rate")==0){
      double fp_rate = atof(argv[2]);
      rate(fp_rate);
    }
    else if(strcmp(argv[1],"channel")==0){
      
      channel(argv[2]);
    }
   else if((strcmp(argv[1],"volume")==0)){
    double fp_multiplier = atof(argv[2]);
    volume(fp_multiplier);
   }
   else if((strcmp(argv[1],"generate")==0)){
    int duration = 3;
    int sr = 44100;
    double fp_fm = 2.0;
    double fp_fc = 1500.0;
    double fp_mi = 100.0;
    double fp_amp = 30000.0;

    for(int i=2;i<argc;i++){
      if((strcmp(argv[i],"--dur"))==0){
        duration = atoi(argv[i+1]);
      }
      else if((strcmp(argv[i],"--fm"))==0){
        sr = atoi(argv[i+1]);
      }
      else if((strcmp(argv[i],"--fc"))==0){
        fp_fm = atof(argv[i+1]);
      }
      else if((strcmp(argv[i],"--mi"))==0){
        fp_fc = atof(argv[i+1]);
      }
      else if((strcmp(argv[i],"--amp"))==0){
        fp_amp = atof(argv[i+1]);
      }
    }
    mysound(duration, sr, fp_fm, fp_fc, fp_mi, fp_amp);
   }
  }
}
    

int32_t getbytes(void){           /*fuction used to fetch wav file's bytes.*/
    int bytes = getchar();
    if (bytes == EOF) return -1; /*The function will return -1 to signal once EOF has been reached*/
    return bytes;
} 

void info(){  //Subcommand info: prints the file's information whe  called.
  int x; /*interger used for each byte of wav file, is usually casted as uint32_t, uint16_t or char*/
  int i; /*interger used in for loops*/
  uint big =0; /*uinsingned interger used to store the value of each array after changing from little to big endians.*/
  uint counter = 0; /*Variable used to check for insufficient data or data past the expected eof.*/
  
  /*Arrays with the correct spelling of the headers*/
  char Criff[] = "RIFF";
  char Cwave[] = "WAVE";
  char Cfmt[] = "fmt ";
  char Cdata[] = "data";
 /*For loops for fetching bytes and printing the desired output*/
  for (i=0; i<=3;i++){ 
    x = getbytes();
    if (x == -1) break;
    RIFF[i] = (char)x;
    counter++;
    if((Criff[i]!=RIFF[i])){
       fprintf(stderr, "Error! \"RIFF\" not found\n"); 
       exit(1);
    }
  }
  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
    FileSize[i] = (uint32_t)x;
    counter++;
  }
  big = Endianchange(FileSize); 
  uint realfilesize = big;
  printf("size of file: %u\n", big); 
  

  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
     WAVE[i] = (char)x;
     counter++;
     if((Cwave[i]!=WAVE[i])){
       fprintf(stderr, "Error! \"WAVE\" not found\n"); 
       exit(1);
    
      }
  }
  
  for (i =0; i<=3; i++){
    x = getbytes();
     if (x == -1) break;
    fmt[i] = (char)x;
    counter++;
    if((Cfmt[i]!=fmt[i])){
       fprintf(stderr, "Error! \"fmt \" not found\n");
       exit(1);
    }
  }
  
 
  for (i=0; i<=3;i++){
     x = getbytes();
     if (x == -1) break;
    Format[i] = (uint32_t)x;
    counter++;
  }
  big = Endianchange(Format);
 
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
    WF[i] = (uint16_t)x;
    counter++;
  }
  big = Endianchange16(WF);
  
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
    MonoStereo[i] = (uint16_t)x;
    counter++;
  }
  uint monostereo = Endianchange16(MonoStereo);
  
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
    SampleRate[i] = (uint32_t)x;
    counter++;
  }
  uint sample = Endianchange(SampleRate);

  printf("sample rate: %u\n", sample);

  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
    BytesPerSec[i] = (uint32_t)x;
    counter++;
  }
  uint BPS = Endianchange(BytesPerSec);
  
  printf("Byte/sec: %u\n", BPS);
 

  for (i=0;i<=1;i++){
    x = getbytes();
    if (x == -1) break;
    BlockAlign[i] = (uint16_t)x;
    counter++;
  } 
  uint block = Endianchange16(BlockAlign);
  printf("block alignment: %u\n", block);
  if (BPS != (sample*block)){
    fprintf(stderr, "Error! bytes/second should be sample rate x block alignment\n");
    exit (1);
  }
  for (i=0;i<2;i++){
    x = getbytes();
    if (x == -1) break;
    BitsPerSample[i] = (uint16_t)x;
    counter++;
  } 
  uint bits = Endianchange16(BitsPerSample);
  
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
      data[i] = (uint32_t)x;
      counter++;
      if((Cdata[i] != data[i])){
       fprintf(stderr, "Error! \"data\" not found\n");
       exit(1);
      } 
  }
  
  for (i=0; i<4; i++){
    x = getbytes();
    if (x == -1) break;
    SizeofData[i] = (uint32_t)x;
    counter++;
  }
  big =  Endianchange(SizeofData);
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

uint Endianchange(uint32_t array[]){  /*fuction used to change Little endian bytes to big endian.*/
  uint output = ((uint32_t)array[0] |(uint32_t)array[1] << 8 | (uint32_t)array[2] << 16 |(uint32_t)array[3] << 24);
  return output;
}
  


uint Endianchange16(uint16_t array[]){  /*Same usage as the one above, but for unsigned 16-bit integer.*/
  uint output = ((uint16_t)array[0] |(uint16_t)array[1] << 8);
  return output;
}

void check(){    /*Function fetching bytes and checking for errors.*/
  int x; /*interger used for each byte of wav file, is usually casted as uint32_t, uint16_t or char*/
  int i; /*interger used in for loops*/
  uint big; /*uinsingned interger used to store the value of each array after changing from little to big endians.*/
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
    RIFF[i] = (char)x;
    counter++;
    if((Criff[i]!=RIFF[i])){
       fprintf(stderr, "Error! \"RIFF\" not found\n"); 
       exit(1);
    } 
  }
  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
    FileSize[i] = (uint32_t)x;
    counter++;
  }
  //uint realfilesize = Endianchange(FileSize);
  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
     WAVE[i] = (char)x;
     counter++;
     if((Cwave[i]!=WAVE[i])){
       fprintf(stderr, "Error! \"WAVE\" not found\n"); 
       exit(1);
   }
  } 
  for (i =0; i<=3; i++){
    x = getbytes();
     if (x == -1) break;
    fmt[i] = (char)x;
    counter++;
    if((Cfmt[i]!=fmt[i])){
       fprintf(stderr, "Error! \"fmt \" not found\n");
       exit(1);
    }
  } 
  for (i=0; i<=3;i++){
     x = getbytes();
     if (x == -1) break;
    Format[i] = (uint32_t)x;
    counter++;
  }
  big = Endianchange(Format);
  if ((big != 16)){
    fprintf(stderr, "Error! size of format chunk should be 16\n");
    exit (1);
  }
  for (i =0; i<=1; i++){
     x = getbytes();
     if (x == -1) break;
    WF[i] = (uint16_t)x;
    counter++;
  }
  big = Endianchange16(WF);
  if (big != 1){
    fprintf(stderr, "Error! WAVE type format should be 1\n");
    exit (1);
  }
  for (i=0;i<=1;i++){
   x = getbytes();
     if (x == -1) break;
    MonoStereo[i] = (uint16_t)x;
    counter++;
  }
  big = Endianchange16(MonoStereo);
  if (big != 1 && big !=2 ){
    fprintf(stderr, "Error! mono/stereo should be 1 or 2\n");
    exit (1);
  }
  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
    SampleRate[i] = (uint32_t)x;
    counter++;
  }
  uint sample = Endianchange(SampleRate);
  for (i=0;i<=3;i++){
    x = getbytes();
    if (x == -1) break;
    BytesPerSec[i] = (uint32_t)x;
    counter++;
  }
  uint BPS = Endianchange(BytesPerSec);
  for (i=0;i<=1;i++){
    x = getbytes();
    if (x == -1) break;
    BlockAlign[i] = (uint16_t)x;;
    counter++;
  } 
  uint block = Endianchange16(BlockAlign);
  if (BPS != (sample*block)){
    fprintf(stderr, "Error! bytes/second should be sample rate x block alignment\n");
    exit (1);
  }
  for (i=0;i<2;i++){
    x = getbytes();
    if (x == -1) break;
    BitsPerSample[i] = (uint16_t)x;
    counter++;
  } 
  big = Endianchange16(BitsPerSample);
  if (big != 8 && big != 16){
    fprintf(stderr, "Error! bits/sample should be 8 or 16\n");
    exit (1);
  }
  for (i=0;i<4;i++){
    x = getbytes();
    if (x == -1) break;
      data[i] = (uint32_t)x;
      counter++;
      if((Cdata[i] != data[i])){
       fprintf(stderr, "Error! \"data\" not found\n");
       exit(1);
      } 
  }
  for (i=0; i<4; i++){
    x = getbytes();
    if (x == -1) break;
    SizeofData[i] = (uint32_t)x;
    counter++;
  }
  big =  Endianchange(SizeofData);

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

void putbytes(char action, double vol){  /*Function that uses putchar for the output whenerver a change has happened to the wav file.*/
  int i = 0; /*same as prior, interger used for the loops.*/
   
  for(i=0;i<4;i++){
    putchar(RIFF[i]);
  }
  for(i=0;i<4;i++){
    putchar(FileSize[i]);
  }
  for(i=0;i<4;i++){
    putchar(WAVE[i]);
  }
  for(i=0;i<4;i++){
    putchar(fmt[i]);
  }
  for(i=0;i<4;i++){
    putchar(Format[i]);
  }
  for(i=0;i<2;i++){
    putchar(WF[i]);
  }
  for(i=0;i<2;i++){
    putchar(MonoStereo[i]);
  }
  for(i=0;i<4;i++){
    putchar(SampleRate[i]);
  }
  for(i=0;i<4;i++){
    putchar(BytesPerSec[i]);
  }
  for(i=0;i<2;i++){
    putchar(BlockAlign[i]);
  }
  for(i=0;i<2;i++){
    putchar(BitsPerSample[i]);
  }
  for(i=0;i<4;i++){
    putchar(data[i]);
  }
  for(i=0;i<4;i++){
    putchar(SizeofData[i]);
  }
  /*Rest of the data*/
  int c;
  /*Function checks which subcommand (action) is being called and acts accordingly.*/
  if (action == 'r'){  /*r = rate*/
    while ((c = getchar()) != EOF) {
        putchar(c);
    }
  }
  else if (action == 'v'){ /*v = volume*/
    uint bits = Endianchange16(BitsPerSample);
    /*Checking for 8bit or 16bit.*/
    if(bits == 16){
      int c2; /*Variable used to store another byte.*/
       while ((c = getchar()) != EOF) {
        c2 = getchar();
        if (c2 == EOF){
          break;
        }
        /*Each loop, two bytes are taken.*/
        uint16_t c_bytes[2]; /*Byte array for little to big endian conversion.*/
        c_bytes[0]=(uint16_t)c;
        c_bytes[1]=(uint16_t)c2;
        int n = (int16_t)Endianchange16(c_bytes);
        n = (int)(trunc((double)n*vol)); /*Multipliying the two bytes with the user's input.*/
        /*Checks regarding range.*/
        if(n < -32768){
          n = -32768;
        }
        else if(n > 32767){
          n = 32767;
        }
        /*shifting bytes again*/
        n = ( n << 8 | n >> 8);
        /*New varibales for the bytes that are returned.*/
        char lo = n & 0xFF; 
        char hi = n >> 8;
        /*Returning the two bytes.*/
        putchar(hi);
        putchar(lo);
      }

    }
    else if(bits == 8){
      while ((c = getchar()) != EOF) {
        /*Each loop, one byte is taken.*/
        c = (int)(trunc((double)c*vol)); /*Multipliying one byte with the user's input.*/
        /*Checks regarding range.*/
        if( c >= 0 && c <= 255){
         c = (uint8_t)c;
         putchar(c);
        }
        else if(c<0){
          c = 0;
          putchar(c);
        }
        else{
          c = 255;
          putchar(c);
        }
        
      }
    }
  }
  /*If user choose channel, depending L=left or R=right:*/
  else if ((action == 'L')||(action == 'R')){
    int data_bytes = 0; /*Byte counter.*/
    
    while ((c = getchar()) != EOF) {
      
      if (action == 'L'){ 
        if (data_bytes % 4 == 0 || data_bytes % 4 == 2){
          putchar(c);
        }
      }          /*Depending on the users desired channel, either left or right bytes will be sent.*/
      else if (action == 'R'){
        if (data_bytes % 4 == 1 || data_bytes % 4 == 3){
          putchar(c);
        }
      }
      data_bytes++;  /*counter counting.*/
    }
  }
}


void rate(double speed){   /*Subcommand rate allows the user to change a file's rate speed.*/
  check();
 /*Changing Sample rate and Bytes per second to achieve the users desired rate.*/
  uint sample = Endianchange(SampleRate);
  uint newSampleRate = sample * speed;
  uint block = Endianchange16(BlockAlign);
  uint newBytes = (newSampleRate*block);

  /*Storing the new value of SampleRate and BytesPerSec using shifting.*/
  SampleRate[0] = newSampleRate & 0xFF;
  SampleRate[1] = (newSampleRate >> 8) & 0xFF;
  SampleRate[2] = (newSampleRate >> 16) & 0xFF;
  SampleRate[3] = (newSampleRate >> 24) & 0xFF;

  BytesPerSec[0] = newBytes & 0xFF;
  BytesPerSec[1] = (newBytes >> 8) & 0xFF;
  BytesPerSec[2] = (newBytes >> 16) & 0xFF;
  BytesPerSec[3] = (newBytes >> 24) & 0xFF;
  
  /*Using function putbytes output wav file.*/
  putbytes('r',0); 
}


void channel(char *choice){ /*Subcommand channel allows the user to converse a stereo wav to a mono.*/
  check();
  
  uint channel = Endianchange16(MonoStereo);
  uint block = Endianchange16(BlockAlign);
  uint bytes = Endianchange(BytesPerSec);
  uint sd = Endianchange(SizeofData);
  
  if(channel != 2){ /*check for whether the wav file is already mono, if yes, then leave the file unchanged.*/
    putbytes('A',0);
  }
  else{
    /*Changes on the header.*/
    channel =1;
    block /=2;
    bytes /=2;
    
    MonoStereo[0] = channel & 0xFF;
    MonoStereo[1] = (channel >> 8) & 0xFF;

    BlockAlign[0] = block & 0xFF;
    BlockAlign[1] = (block >> 8) & 0xFF;

    BytesPerSec[0] = bytes & 0xFF;
    BytesPerSec[1] = (bytes >> 8) & 0xFF;
    BytesPerSec[2] = (bytes >> 16) & 0xFF;
    BytesPerSec[3] = (bytes >> 24) & 0xFF;
    char audio_channel = 'A';
    /*User's channel choice.*/
    if((strcmp(choice,"left"))==0){
      audio_channel = 'L';
    }  
    else if((strcmp(choice,"right"))==0){
      audio_channel = 'R';
    }
    
    sd/=2;
    SizeofData[0] = sd & 0xFF;
    SizeofData[1] = (sd >> 8) & 0xFF;
    SizeofData[2] = (sd >> 16) & 0xFF;
    SizeofData[3] = (sd >> 24) & 0xFF;


    uint filesize = Endianchange(FileSize);
    
    filesize = filesize - sd;
    //filesize+=end_data;
    
    FileSize[0] = filesize & 0xFF;
    FileSize[1] = (filesize >> 8) & 0xFF;
    FileSize[2] = (filesize >> 16) & 0xFF;
    FileSize[3] = (filesize >> 24) & 0xFF;
    putbytes(audio_channel, 0);
  }

  
}




void volume(double multiplier){
  check();
  /*Using function putbytes output wav file.*/
  putbytes('v',multiplier);
}

/*Subcommand generate. Not finished and does not work properly.*/
void generate(){  
  RIFF[0] = putchar('R');
	RIFF[1] = putchar('I');
	RIFF[2] = putchar('F');
	RIFF[3] = putchar('F');

  uint filesize = FileSize[0] | FileSize[1] | FileSize[2] | FileSize[3];

	putchar(filesize & 0xFF);
	putchar((filesize >> 8) & 0xFF);
	putchar((filesize >> 16) & 0xFF);
	putchar((filesize >> 24) & 0xFF);

	WAVE[0] = putchar('W');
	WAVE[1] = putchar('A');
	WAVE[2] = putchar('V');
	WAVE[3] = putchar('E');

	fmt[0] = putchar('f');
	fmt[1] = putchar('m');
	fmt[2] = putchar('t');
	fmt[3] = putchar(' ');

  uint format = Format[0] | Format[1] | Format[2] | Format[3];

	Format[0] = putchar(format & 0xFF);
	Format[1] = putchar((format >> 8) & 0xFF);
	Format[2] = putchar((format >> 16) & 0xFF);
	Format[3] = putchar((format >> 24) & 0xFF);

  uint wf = WF[0] | WF[1];

	WF[0] = putchar(wf & 0xFF);
	WF[1] = putchar((wf >> 8) & 0xFF);

  uint mono = MonoStereo[0] | MonoStereo[1];

	MonoStereo[0] = putchar(mono & 0xFF);
	MonoStereo[1] = putchar((mono >> 8) & 0xFF);

  uint sample = SampleRate[0] | SampleRate[1] | SampleRate[2] | SampleRate[3];

	SampleRate[0] = putchar(sample & 0xFF);
	SampleRate[1] = putchar((sample >> 8) & 0xFF);
	SampleRate[2] = putchar((sample >> 16) & 0xFF);
	SampleRate[3] = putchar((sample >> 24) & 0xFF);

  uint bytes = BytesPerSec[0] | BytesPerSec[1] | BytesPerSec[2] | BytesPerSec[3];

	BytesPerSec[0] = putchar(bytes & 0xFF);                                                   
	BytesPerSec[1] = putchar((bytes >> 8) & 0xFF);
	BytesPerSec[2] = putchar((bytes >> 16) & 0xFF);
	BytesPerSec[3] = putchar((bytes >> 24) & 0xFF);

  uint block = BlockAlign[0] |  BlockAlign[1];

	BlockAlign[0] = putchar((block) & 0xFF);
	BlockAlign[1] = putchar((block >> 8) & 0xFF);

  uint bits = BitsPerSample[0] | BitsPerSample[1];

	BitsPerSample[0] = putchar(bits & 0xFF);
	BitsPerSample[1] = putchar((bits >> 8) & 0xFF);

	data[0] = putchar('d');
	data[1] = putchar('a');
	data[2] = putchar('t');
	data[3] = putchar('a');

  uint sd = SizeofData[0] | SizeofData[1] | SizeofData[2] | SizeofData[3];

	SizeofData[0] = putchar(sd & 0xFF);
	SizeofData[1] = putchar((sd >> 8) & 0xFF);
	SizeofData[2] = putchar((sd >> 16) & 0xFF);
	SizeofData[3] = putchar((sd >> 24) & 0xFF);

} 

void mysound(int dur, int sr, double fm, double fc, double mi, double amp){ 
	int i,j; /*Variables used for loops.*/
	int end; /*variable used for casting*/
	double result;
	double s;
	double t;
	generate(sr*2*dur+36,16,1,1,sr, sr*2, 2,16, sr*2*dur); 
	for (i=0;i<dur;i++){
		for (j=0;j<=sr;j++){
			t = i + j*(1.0/sr);
			s = sin(2.0*M_PI*fc*t-mi*sin(2.0*M_PI*fm*t));
			result = trunc(amp*s);
      end = (int)result;
			putchar(end & 0xFF);
      putchar((end >> 8) & 0xFF);
			
	  }
  }
  
}