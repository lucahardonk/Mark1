// to add encoder, load simple example from library on pin 32,33
// move pin 5 to 16 for boot random pwm


// the number of the LED pin
const int l_pwm = 17;  // 16 corresponds to GPIO16
const int r_pwm = 16; // 17 corresponds to GPIO17

// setting PWM properties
const int freq = 5000;
const int channel_l = 0;
const int channel_r = 1;
const int resolution = 8;
 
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
}
 
void loop(){


  // increase the LED brightness
  for(int dutyCycle = 0; dutyCycle <=255; dutyCycle++){
    ledcWrite(channel_l,dutyCycle );
    ledcWrite(channel_r,0 );
    Serial.println(dutyCycle);
    delay(10);

    
  }
  ledcWrite(channel_r,0);
  ledcWrite(channel_l,0);

  delay(500);

  
}
