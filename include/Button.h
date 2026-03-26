#pragma once
#include <stdint.h>
#include "FT6336U.h"

struct TouchState
{
   bool pressed = false;
   int16_t x = -2;
   int16_t y = -2;
};


class Button
{
   private:
      int btnx; 
      int btny; 
      int btnw; 
      int btnh;
   
   public:
      Button(int x, int y, int w, int h);
      bool isTouched();
};