#ifndef WAV_H
#define WAV_H

#include <stdint.h>
#include <stddef.h>

/* ----WAV FILE STRUCT---- */
typedef struct WavFile{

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

}wav;

#endif