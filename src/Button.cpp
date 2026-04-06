#include "Button.h"


extern TouchState structtouch;
extern uint16_t tX;
extern uint16_t tY;
extern FT6336U gl_touch;
Button::Button(int x_, int y_, int w_, int h_) : btnx(x_), btny(y_), btnw(w_), btnh(h_)
{

}




bool Button::isTouched()
{  
   
   if(gl_touch.read_td_status() == 1)
   { 
     if(tX >= btnx && tX <= btnx + btnw && tY >= btny && tY <= btny + btnh)
     {
     return (tX >= btnx && tX <= btnx + btnw && tY >= btny && tY <= btny + btnh);
     }
     
   }else
   {
     tX = -1;
     tY = -1;
     
     return false;
   }
}