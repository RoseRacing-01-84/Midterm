#include <Arduino.h>
#include <P1AM.h>

// Define modules
int modInput = 1;
int modOutput = 2;


// Define Input pins
int tableVac = 1;
int tableConv = 2;
int lbConv = 3;
int tableAtSaw = 4;
int TablePos = 5;
int insideOven = 6;
int outsideOven = 7;
int PickupPos = 8;
int lbKiln = 9;

// Define Output pins
int tableCW = 1;
int tableCCW = 2;
int convMotor = 3;
int SawMotor = 4;
int ovenRetract = 5;
int ovenExtend = 6;
int VactoOven = 7;
int VactoTable = 8;
int kilnLamp = 9;
int compressor = 10;
int VacValve = 11;
int LoweringValve = 12;
int kilnDoor = 13;
int ejector = 14;

enum MachineStates {
  Waiting,
  EnteringKiln,
  InKiln,
  KilntoSaw,
  Saw,
  Exit
};

MachineStates currentState = Waiting;

bool InputTriggered() {
  return !P1.readDiscrete(modInput,lbKiln);
};

bool OutputTriggered() {
  return !P1.readDiscrete(modInput,lbConv);
};

bool ToggleCompressor(bool s) {
  P1.writeDiscrete(s, modOutput, compressor);
};

void setup() {
  delay(1000);
  Serial.begin(9600);
  delay(1000);

  // Start up P1am modules!
  while(!P1.init()) {
    delay(1);
  }

  // Home machine - kiln station
  ToggleCompressor(true);
  P1.writeDiscrete(true, modOutput, kilnDoor);
  P1.writeDiscrete(true, modOutput, ovenExtend);
  while (!P1.readDiscrete(modInput, outsideOven)) {
    // Wait until the kiln is fully exited
  }
  P1.writeDiscrete(false, modOutput, ovenExtend);
  delay(100);
  P1.writeDiscrete(false, modOutput, kilnDoor);

  // Home machine - vacuum transfer car
  P1.writeDiscrete(true, modOutput, VactoTable);
  while (!P1.readDiscrete(modInput, TablePos)) {
    // Wait until the suction arm is in turntable position
  }
  P1.writeDiscrete(false, modOutput, VactoTable);

  // Home machine - turntable
  P1.writeDiscrete(true, modOutput, tableCCW);
  while (!P1.readDiscrete(modInput, tableVac)) {
    // Wait until the table is at vacuum position
  }
  P1.writeDiscrete(false, modOutput, tableCCW);
}

void loop() {
  switch(currentState) {
    case Waiting:
      if (InputTriggered()) {
        currentState = EnteringKiln;
      }
      break;

    case EnteringKiln:
      delay(500);
      P1.writeDiscrete(true, modOutput, kilnDoor);
      delay(100);
      P1.writeDiscrete(true, modOutput, ovenRetract);
      while (!P1.readDiscrete(modInput, insideOven)) {
        // Wait until the kiln is fully entered
      }
      P1.writeDiscrete(false, modOutput, ovenRetract);
      delay(100);
      P1.writeDiscrete(false, modOutput, kilnDoor);

      currentState = InKiln;

      break;

    case InKiln:
      delay(500);
      P1.writeDiscrete(true, modOutput, kilnLamp);
      delay(3000);
      P1.writeDiscrete(false, modOutput, kilnLamp);

      currentState = KilntoSaw;

      break;

    case KilntoSaw:
      P1.writeDiscrete(true, modOutput, kilnDoor);
      delay(100);
      P1.writeDiscrete(true, modOutput, ovenExtend);
      while (!P1.readDiscrete(modInput, outsideOven)) {
        // Wait until the kiln is fully exited
      }
      P1.writeDiscrete(false, modOutput, ovenExtend);
      delay(100);
      P1.writeDiscrete(false, modOutput, kilnDoor);

      P1.writeDiscrete(true, modOutput, VactoOven);
      while (!P1.readDiscrete(modInput, PickupPos)) {
        // Wait until the suction arm is in pickup position
      }
      P1.writeDiscrete(false, modOutput, VactoOven);
      P1.writeDiscrete(true, modOutput, LoweringValve);
      delay(300);
      P1.writeDiscrete(true, modOutput, VacValve);
      delay(300);
      P1.writeDiscrete(false, modOutput, LoweringValve);
      delay(300);
      P1.writeDiscrete(true, modOutput, VactoTable);
      while (!P1.readDiscrete(modInput, TablePos)) {
        // Wait until the suction arm is in turntable position
      }
      P1.writeDiscrete(false, modOutput, VactoTable);
      P1.writeDiscrete(true, modOutput, LoweringValve);
      delay(300);
      P1.writeDiscrete(false, modOutput, VacValve);
      delay(300);
      P1.writeDiscrete(false, modOutput, LoweringValve);
      delay(300);

      P1.writeDiscrete(true, modOutput, tableCW);
      while (!P1.readDiscrete(modInput, tableAtSaw)) {
        // Wait until the table is at saw position
      }
      P1.writeDiscrete(false, modOutput, tableCW);

      currentState = Saw;

      break;

    case Saw:
      P1.writeDiscrete(true, modOutput, SawMotor);
      delay(5000);
      P1.writeDiscrete(false, modOutput, SawMotor);

      currentState = Exit;

      break;

    case Exit:
      P1.writeDiscrete(true, modOutput, tableCW);

      while (!P1.readDiscrete(modInput, tableConv)) {
        // Wait until the turntable is at the conveyor position
      }

      P1.writeDiscrete(false, modOutput, tableCW);
      P1.writeDiscrete(true, modOutput, convMotor);
      P1.writeDiscrete(true, modOutput, ejector);
      delay(600);
      P1.writeDiscrete(false, modOutput, ejector);

      while (!OutputTriggered()) {
        // Wait until part has reached the end of the conveyor
      }

      delay(1650);
      P1.writeDiscrete(false, modOutput, convMotor);

      P1.writeDiscrete(true, modOutput, tableCCW);
      while (!P1.readDiscrete(modInput, tableVac)) {
        // Wait until the table is at vacuum position
      }
      P1.writeDiscrete(false, modOutput, tableCCW);
      
      currentState = Waiting;

      break;
    default:
      break;
  }
  
}