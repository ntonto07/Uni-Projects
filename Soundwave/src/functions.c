#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#include "WAV.h"

uint Endianchange(uint32_t array[]){  /*fuction used to change Little endian bytes to big endian.*/
  uint output = ((uint32_t)array[0] |(uint32_t)array[1] << 8 | (uint32_t)array[2] << 16 |(uint32_t)array[3] << 24);
  return output;
}
  


uint Endianchange16(uint16_t array[]){  /*Same usage as the one above, but for unsigned 16-bit integer.*/
  uint output = ((uint16_t)array[0] |(uint16_t)array[1] << 8);
  return output;
}