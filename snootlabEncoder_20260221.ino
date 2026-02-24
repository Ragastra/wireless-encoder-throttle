
/*
  Team Antipodes' code for interpreting Snootlab Encoder knob input:
  January 21, 2013
  April 14, 2013 (revised)(as demonstrated at 2013 Bay Area Maker Faire)
  ----------------------------------------------------------------------------------------------
  Hardware (models that were available January 2013):
    Arduino Uno R3
    Official Arduino Wirless Proto Shield
    Digi International XBee Series 1
    Snootlab Encoder Board
  ----------------------------------------------------------------------------------------------
  The Encoder is wired as follows:
    GND (ground) is wired to GND (ground) on the ProtoShield
    CHA is wired to digital pin 2 on the ProtoShield
    CHB is wired to digital pin 3 on the ProtoShield
    SWI is wired to digital pin 4 on the ProtoShield
    Vcc (logic power) is wired to 5V (5 volts) on the ProtoShield
    GND (ground) is wired to GND (ground) on the ProtoShield (encoder has 2 ground connections)
  ----------------------------------------------------------------------------------------------
  Ideally, our encoder seems to want to provide the following output to the digital pins when turning LEFT:
    A=1 B=1 (this is the state when no one is touching the knob)
    A=1 B=0 (knob starts turning LEFT)
    A=0 B=0 (knob halfway to click)
    A=0 B=1 (knob continuing to be turned LEFT)
    A=1 B=1 (knob clicked and not moving)
  Ideally, our encoder seems to want to provide the following output to the digital pins when turning RIGHT:
    A=1 B=1 (this is the state when no one is touching the knob)
    A=0 B=1 (knob starts turning RIGHT)
    A=0 B=0 (knob halfway to click)
    A=1 B=0 (knob continuing to be turned RIGHT)
    A=1 B=1 (knob clicked and not moving)
  Many of these conditions will repeat, depending on how fast the knob is being turned and how long it takes
  to loop through your code and poll the pins.  Occasionally, one or more of these states
  will be skipped, or the wrong condition will creep in.  The code below attempts to mitigate that as much
  as possible.  A previous attempt was made to weigh the preponderance of the evidence of all the codes
  during a click, but it slowed down the code to the point that too little evidence was being collected.
  -----------------------------------------------------------------------------------------------
  The reason for the 8 readings is to ensure that the knob has stopped turning for a sufficient
  duration and is in the clicked position.  Fewer reads would interpret occasional errant A=1 B=1 readings
  as clicked/stopped instead of between clicks, and therefore generate multiple speed increments or decements
  from a single turn/click.
  -----------------------------------------------------------------------------------------------
  Our push button (used for immediate motor braking) seems to provide very reliable output to a digital pin:
    SWI = 0 (button is not pushed)
    SWI = 1 (button is pushed)
  -----------------------------------------------------------------------------------------------
  variable throttleMax (set below) is the maximum positive and negative integer sent wirelessly to the motor
  controller.  This corresponds to the number of encoder knob clicks you want the user to turn to go from 
  stopped to full speed, whether in forward or reverse.
  ------------------------------------------------------------------------------------------------
*/

const int throttleMax = 5;
int throttle = 0;
int throttleLast = 0;
bool brake = false;
int brakeNumber = 100;

//  -----------------------------------------------------------------------------------------------
//  The onboard LED (connected to pin13 by the manufacturer) will blink the throttle setting, though not
//  distinguish between forward and reverse.  Consequently, it will indicate whether throttle settings are
//  being transmitted wirelessly to the motor controller for troubleshooting purposes.  The variable
//  blinkInterval adjusts the rate of blinking.  The variable pauseInterval adjusts the pause betwee sets
//  of blinks.
// ------------------------------------------------------------------------------------------------

const int blinkInterval = 200;
const int pauseInterval = 1000;
unsigned long blinkPrev = 0;
unsigned long pausePrev = 0;
int blinkNum = 0;
const int aPin = 9;
const int bPin = 8;
const int swPin = 7;
const int ledPin = 13;
int aVal = 1;
int bVal = 1;
int aRecent = 1;
int bRecent = 1;
int aOld = 1;
int bOld = 1;
int aOldest = 1;
int bOldest = 1;


void setup(){
  //start serial connection
  Serial.begin(9600);
  pinMode(aPin, INPUT);
  pinMode(bPin, INPUT); 
  pinMode(swPin, INPUT);
  pinMode(ledPin, OUTPUT);
}


int getEightValues(){
  aOldest = aOld;
  bOldest = bOld;
  aOld = aRecent;
  bOld = bRecent;
  aRecent = aVal;
  bRecent = bVal;
  aVal = digitalRead(aPin);
  bVal = digitalRead(bPin);
  return aOldest + bOldest + aOld + bOld + aRecent + bRecent + aVal + bVal;
}


bool readSwitch(){
  brake = !digitalRead(swPin);
  return brake;
}


void onLED(bool choiceOn) {
  if (choiceOn) digitalWrite(ledPin, HIGH);
  else digitalWrite(ledPin, LOW);
}


void blinkReset(){
    blinkNum = throttleMax + 1;
    pausePrev = millis();
}


void blinkThrottle(){
  int pauseTest = millis() - pausePrev;
  if (blinkNum > abs(throttle)) {
    onLED(false);
    if (pauseTest > pauseInterval){
      blinkPrev = millis();
      blinkNum = 1;
    }
  }
  else {
    int blinkTest = millis() - blinkPrev;
    if (blinkTest < blinkInterval) onLED(true);
    else {
      onLED(false);
      if (blinkTest > blinkInterval * 2) {
        blinkPrev = millis();
        blinkNum++;
      }
      if (blinkNum > abs(throttle)) pausePrev = millis();
    }
  }
}


void loop(){
  int aFirst = 0;
  int bFirst = 0;
  int aLast = 0;
  int bLast = 0;
  brake = false;
  throttleLast = throttle; 
  while(getEightValues() == 8 && !readSwitch()) blinkThrottle();
  onLED(false);
  if (brake) throttle = 0;
  else {
    aFirst = aVal;
    bFirst = bVal;
    do{
      if (aVal + bVal == 1) {
        aLast = aVal;
        bLast = bVal;
      }
    } while(getEightValues() != 8 && !readSwitch());
    if (brake) throttle = 0;
    else {
      if(aFirst > bFirst && aLast < bLast) throttle --;
      if(aFirst < bFirst && aLast > bLast) throttle ++;
      if (throttle > throttleMax) throttle = throttleMax;
      if (throttle < throttleMax * -1) throttle = throttleMax * -1;
    }
  }
  if (brake) {
    Serial.write(brakeNumber);        // sends the brake integer wirelessly
  }
  else if (throttle != throttleLast){ // When there's a change to the throttle...
     Serial.write(throttle);          // send the throttle integer wirelessly
     blinkReset();
  }
}


