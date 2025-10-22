#include <Arduino.h>
#include <P1Am.h>
#include <MotorEncoder.h>

// Define modules
int modInput = 1;
int modOutput = 2;

// Define inputs
int vertRef = 1;
int horizRef = 2;
int turnRef = 3;
int EVP1 = 5;
int EVP2 = 6;
int EHP1 = 7;
int EHP2 = 6;
int ETP1 = 9;
int ETP2 = 10;
int wReady = 11;
int bReady = 13;
int rReady = 12;
int WHReady = 14;

// Define outputs
int vertUp = 1;
int vertDown = 2;
int horzBack = 3;
int horzFwd = 4;
int turnCW = 5;
int turnCCW = 6;
int Comp = 7;
int Vacuum = 8;
int WHSignal = 9;


// Define positions
// Positions are in order {blue, red, white, drop}
int rotPos[] = {150, 185, 220, 670};
int vertPos[] = {385, 385, 385, 90};
int horzPos[] = {290, 215, 190, 80};

int i = 0;

// Define encoder motors
MotorEncoder vertMotor(modInput, modOutput, vertDown, vertUp, EVP1, vertRef);
MotorEncoder horizMotor(modInput, modOutput, horzFwd, horzBack, EHP1, horizRef);
MotorEncoder turnMotor(modInput, modOutput, turnCCW, turnCW, ETP1, turnRef);

enum MachineState {
  Pickup,
  Dropoff
};

MachineState currentState = Pickup;

bool ToggleCompressor(bool s) {
  P1.writeDiscrete(s, modOutput, Comp);
};

void setup() {
  delay(1000);
  Serial.begin(9600);
  delay(1000);

  // Start up P1am modules!
  while(!P1.init()) {
    delay(1);
  }

  // Home vertical axis
  vertMotor.Home();

  // Home horizontal axis
  horizMotor.Home();

  // Home turntable
  turnMotor.Home();

  // Turn on compressor
  ToggleCompressor(true);
}

void loop() {
  switch(currentState) {

    case Pickup:
    P1.writeDiscrete(false, modOutput, WHSignal);
    
    turnMotor.Home();

    while(!P1.readDiscrete(modInput, bReady) && !P1.readDiscrete(modInput, rReady) && !P1.readDiscrete(modInput, wReady)) {
      // No bins ready, go to home position
      delay(500);
    }

    while(!P1.readDiscrete(modInput, WHReady)) {
      // Wait for warehouse to be ready
      delay(500);
    }
      
    if (P1.readDiscrete(modInput, bReady)) {
      i = 0;
    } else if (P1.readDiscrete(modInput, rReady)) {
      i = 1;
    } else if (P1.readDiscrete(modInput, wReady)) {
      i = 2;
    }

    while (!turnMotor.MoveTo(rotPos[i])) {
      // Wait until turntable is in position
    }
    while (!horizMotor.MoveTo(horzPos[i])) {
      // Wait until extender is in position
    }
    while (!vertMotor.MoveTo(vertPos[i])) {
      // Wait until vertical axis is in position
    }
    P1.writeDiscrete(true, modOutput, Vacuum);
    delay(500);
    vertMotor.Home();
    horizMotor.Home();
    currentState = Dropoff;

      break;
    case Dropoff:
      while (!turnMotor.MoveTo(rotPos[3])) {
        // Wait until turntable is in position
      }
      while (!horizMotor.MoveTo(horzPos[3])) {
      // Wait until extender is in position
    }
      while (!vertMotor.MoveTo(vertPos[3])) {
        // Wait until vertical axis is in position
    }
    P1.writeDiscrete(false, modOutput, Vacuum);
    delay(500);

    P1.writeDiscrete(true, modOutput, WHSignal);

    vertMotor.Home();
    P1.writeDiscrete(true, modOutput, WHSignal);
    horizMotor.Home();
    currentState = Pickup;
      break;
    default:
    
      break;
  }
}