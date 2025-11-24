#include <Wire.h>
#include <AS5600.h>
#ifdef ARDUINO_SAMD_VARIANT_COMPLIANCE
  #define SERIAL SerialUSB
  #define SYS_VOL   3.3
#else
  #define SERIAL Serial
  #define SYS_VOL   5
#endif
#define MAX_VALORI 5

AMS_5600 ams5600;

int ang, lang = 0;
int counter = 0;
float media = 0.0;

void discretizza(float angolo)
{

    media += angolo;
    
}

void setup()
{
  
  SERIAL.begin(115200);
  Wire.begin();
  SERIAL.println("Pronto!!!");

    
        delay(500);
      
        if(ams5600.detectMagnet() == 1)
        {
          
            SERIAL.print("Current Magnitude: ");
            SERIAL.println(ams5600.getMagnitude());
            
        
        }
        
        else
        {
        
            SERIAL.println("Can not detect magnet");
          
        
        }
        
        delay(500);
    
    
  
  

}
/*******************************************************
/* Function: convertRawAngleToDegrees
/* In: angle data from AMS_5600::getRawAngle
/* Out: human readable degrees as float
/* Description: takes the raw angle and calculates
/* float value in degrees.
/*******************************************************/
float convertRawAngleToDegrees(word newAngle)
{
  
  /* Raw data reports 0 - 4095 segments, which is 0.087890625 of a degree */
  float retVal = newAngle * 0.087890625;
  
  return retVal;

}
void loop()
{
  
    //SERIAL.println("Gradi: " + String(convertRawAngleToDegrees(ams5600.getRawAngle()),DEC));
    while(counter <= MAX_VALORI)
    {  
      
      discretizza(convertRawAngleToDegrees(ams5600.getRawAngle()));
      media = media/MAX_VALORI;
      SERIAL.println(String(media, DEC));
      counter++;

    }
    media = 0;
    counter = 0;
    //SERIAL.println("\tRadianti: " + String(ams5600.getRawAngle()));
    delay(50);

}
