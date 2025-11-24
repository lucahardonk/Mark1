// to add encoder, load simple example from library on pin 32,33
// move pin 5 to 16 for boot random pwm

#include <Encoder.h>
bool debug = false; 

String inputString;

// the number of the LED pin
const int l_pwm = 17;  // 16 corresponds to GPIO16
const int r_pwm = 5; // 17 corresponds to GPIO17

// setting PWM properties
const int freq = 5000;
const int channel_l = 0;
const int channel_r = 1;
const int resolution = 8;

Encoder myEnc(32, 33);

long oldPosition  = -999;

long updateEncoder()
{

  long newPosition = myEnc.read();
  if (newPosition != oldPosition) {
    oldPosition = newPosition;
    if(debug) Serial.println(newPosition);
  }

  return newPosition;

}


void motorBraccioStop(){

  ledcWrite(channel_r,0);
  ledcWrite(channel_l,0);
 /* if(debug)*/ 
 Serial.print("position stopping: "); Serial.println(updateEncoder());

  ledcWrite(channel_r,0);
  ledcWrite(channel_l,0);
  ledcWrite(channel_r,0);
  ledcWrite(channel_l,0);

}

void motorBraccioMoveClockwise(int speed){

  ledcWrite(channel_l,0);
  ledcWrite(channel_r,speed);
  if(debug) Serial.println("moving clockwise");
}

void motorBraccioMoveCounterClockwise(int speed){

  ledcWrite(channel_l,speed);
  ledcWrite(channel_r,0 );
  if(debug) Serial.println("moving antiClockwise");
}


void moveBraccio(String s){


  String input = s;
  char command = input[0];
  input.remove(0,1);
  int velocita = input.toInt();
  Serial.print("comando: ");Serial.print(command);Serial.print(" :: "); Serial.print("velocita: ");Serial.println(input);
  input = "";

  int currentPosition;
    

  switch(command)
  {

      case 'a':
        // return to 0 
        if(debug) Serial.println("return to 0 ");
        currentPosition = abs(updateEncoder());
        while(updateEncoder() < 3 || updateEncoder() >= -3){
          if(updateEncoder() < 0 ){motorBraccioMoveClockwise(velocita);}
          else {motorBraccioMoveCounterClockwise(velocita);}

        }
        
        motorBraccioStop();
      break;
      case 'b':
        // move clockwise 2000 steps
        if(debug) Serial.println("move clockwise 2000 steps");
        currentPosition = abs(updateEncoder());
        motorBraccioMoveClockwise(velocita);
        while(abs(currentPosition - abs(updateEncoder())) <= 2000){}
        
        motorBraccioStop();
      break;
      case 'c':
      // move clockwise -2000 steps
      if(debug) Serial.println("move clockwise -2000 steps");
        currentPosition = abs(updateEncoder());
        motorBraccioMoveCounterClockwise(velocita);
        while(abs(currentPosition - abs(updateEncoder())) <= 2000){}
        
        motorBraccioStop();        
      break;
      case 'd':
      // move clockwise 6000 stepcs
      if(debug) Serial.println("move clockwise 6000 steps");
        currentPosition = abs(updateEncoder());
        while(abs(currentPosition - abs(updateEncoder())) <= 6000){
          motorBraccioMoveClockwise(velocita);

        }
        
        motorBraccioStop();        
      break;
      case 'e':
        // move clockwise -6000 steps
        if(debug){ Serial.println("move clockwise -6000 steps");}
        
        currentPosition = abs(updateEncoder());
        while(abs(currentPosition - abs(updateEncoder())) <= 6000){
          motorBraccioMoveCounterClockwise(velocita);

        }
        
        motorBraccioStop();
        break;

         case 'f':
        // print position
        Serial.print("position: "); Serial.println(updateEncoder());
        break;

         
      default:
        Serial.println("no command found");
        motorBraccioStop();
        break;

  }

}
 
void setup(){
  Serial.begin(9600);
  delay(1000);
  Serial.println("pronto");
  // configure LED PWM functionalitites
  ledcSetup(channel_l, freq, resolution);
  ledcSetup(channel_r, freq, resolution);
  
  // attach the channel to the GPIO to be controlled
  ledcAttachPin(l_pwm, channel_l);
  ledcAttachPin(r_pwm, channel_r);


   Serial.println(updateEncoder());
}
 
void loop(){

  


  while(Serial.available()){
    char  s = Serial.read();
    inputString += s;
    //delay(3);
    Serial.println(updateEncoder());
  }
  if(inputString != ""){moveBraccio(inputString); inputString = "";}

  
}