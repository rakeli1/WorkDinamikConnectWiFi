#include <Arduino.h>
#include <WiFi.h>
#include  <Wire.h>
#include <TFT_eSPI.h>
#include <FT6336U.h>


TFT_eSPI tft;
FT6336U gl_touch(5, 34);

int networks = 0;
String ssidList[20];
String selectedSSID = "";

uint16_t x, y; // координаты касания

void getTouchXY(uint16_t& x, uint16_t& y) //функция согласлвующая несоответствие реальных координат нажатия с програмными
{
  
   uint16_t x_lib = gl_touch.read_touch1_x();
   uint16_t y_lib = gl_touch.read_touch1_y();

   x = (480 - y_lib);
   y = x_lib;
}

void drawWiFiList()  // Вывод списка сетей
  {
    tft.fillScreen(TFT_BLACK);

    tft.setTextSize(2);
    tft.setCursor(10, 10);
    tft.println("Select WiFi:");

    for(int i = 0; i < networks; i++)
    {
      tft.setCursor(20, 40 + (i * 30));
      tft.print(i + 1);
      tft.print(". ");
      tft.println(ssidList[i]);
    }

  }

  void connectWiFi()
  {
     tft.fillScreen(TFT_BLACK);

     tft.setCursor(10, 10);
     tft.println("Connecting to:");
     tft.println(selectedSSID);

     String password = "91891518"; // пока фиксированый
      WiFi.begin(selectedSSID.c_str(), password.c_str());

      while(WiFi.status() != WL_CONNECTED)
      {
        delay(500);
        tft.print(".");
      }

      tft.fillScreen(TFT_BLACK);
      tft.setCursor(10, 10);
      tft.println("WiFi connected!");
      tft.println(WiFi.localIP());
  }
  

  void checkTouch(uint16_t &x, uint16_t&y)
  { 
    if(gl_touch.read_touch1_event())
    {
      getTouchXY(x, y);
     for(int i = 0; i < networks; i++)
     {
       int yStart = 40 + (i * 30);
       int yEnd   = yStart + 30;
       if(y > yStart && y < yEnd)
      {
        selectedSSID = ssidList[i];
        if(WiFi.status() != WL_CONNECTED)
        {
        connectWiFi();
        }
      } 
     }
    }
    //tft.println(WiFi.localIP());
  }
    

void scanWiFi()
  {
    tft.fillScreen(TFT_BLACK);
    tft.setTextSize(2);
    tft.setCursor(10, 10);
    tft.println("Scaning WiFi...");

    networks = WiFi.scanNetworks();

    for(int i = 0; i < networks; i++)
    {
      ssidList[i] = WiFi.SSID(i); 
    }
     drawWiFiList();
  }



void setup()
{
  Serial.begin(9600);
  Wire.begin(21, 22);
  tft.init();
  tft.setRotation(3);
  scanWiFi();
}

void loop() 
{
  checkTouch(x, y);
  //Serial.setDebugOutput(false);
 // Serial.println(networks);
  Serial.println(x);
  Serial.println(y);
}

