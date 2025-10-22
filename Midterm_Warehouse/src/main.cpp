#include <Arduino.h>
#include <P1Am.h>
#include <MotorEncoder.h>

// Define modules
int modInput = 1;
int modOutput = 2;

// Define inputs
int horizRef = 1;
int LBin = 2;
int LBout = 3;
int vertRef = 4;
int EHP1 = 5;
int EHP2 = 6;
int EVP1 = 7;
int EVP2 = 8;
int armExt = 9;
int armRet = 10;
int VacBotInput = 11;

// Define outputs
int convFwd = 1;
int convRev = 2;
int motorToRack = 3;
int motorToBelt = 4;
int vertDown = 5;
int vertUp = 6;
int armFWD = 7;
int armBWD = 8;
int VacBotOutput = 13;

// Define encoder motors
MotorEncoder horizMotor(modInput, modOutput, motorToRack, motorToBelt, EHP1, horizRef);
MotorEncoder vertMotor(modInput, modOutput, vertDown, vertUp, EVP1, vertRef);

//Defiewarehousepositios
int horizPos[]={952,662,367,952,662,367,952,662,367,0};
int vertPos[]={40,40,40,210,210,210,400,400,400,400};

int i=0;

//Defiemachiestates
enum MachineStates {
  GetBox,
  ReturnBox
};

MachineStates currentState = GetBox;

void setup() {
  delay(1000);
  Serial.begin(9600);
  delay(1000);

  // Start up P1am modules!
  while(!P1.init()) {
    delay(1);
  }

  //Homeextesioarm
  P1.writeDiscrete(true,modOutput,armBWD);
  while(!P1.readDiscrete(modInput,armRet)){
    //Doothig
  }
  P1.writeDiscrete(false,modOutput,armBWD);

  // Home horizontal axis
  horizMotor.Home();

  // Home vertical axis
  vertMotor.Home();

  
}

void loop() {
switch(currentState) {

    case GetBox:
    while(!horizMotor.MoveTo(horizPos[i]));
    while(!vertMotor.MoveTo(vertPos[i]));

    P1.writeDiscrete(true,modOutput,armFWD);
    while(!P1.readDiscrete(modInput,armExt)){
      //Doothig
    }
    P1.writeDiscrete(false,modOutput,armFWD);

    while(!vertMotor.MoveTo(vertPos[i]-30));

    P1.writeDiscrete(true,modOutput,armBWD);
    while(!P1.readDiscrete(modInput,armRet)){
      //Doothig
    }
    P1.writeDiscrete(false,modOutput,armBWD);

    horizMotor.Home();

    while(!vertMotor.MoveTo(vertPos[9]-100));

    P1.writeDiscrete(true,modOutput,armFWD);
    while(!P1.readDiscrete(modInput,armExt)){
      //Doothig
    }
    P1.writeDiscrete(false,modOutput,armFWD);

    while(!vertMotor.MoveTo(vertPos[9]));

    P1.writeDiscrete(true,modOutput,convFwd);
    while(P1.readDiscrete(modInput,LBout)){
      //Doothig
    }
    delay(300);
    P1.writeDiscrete(false,modOutput,convFwd);

    P1.writeDiscrete(true,modOutput,VacBotOutput);


    currentState = ReturnBox;
    

      break;

    case ReturnBox:

    while(!P1.readDiscrete(modInput,VacBotInput)) {
      // Wait for ready signal from vacuum bot
      delay(500);
    }

    P1.writeDiscrete(false,modOutput,VacBotOutput);

    P1.writeDiscrete(true,modOutput,convRev);
    while(P1.readDiscrete(modInput,LBin)){
      //Doothig
    }
    P1.writeDiscrete(false,modOutput,convRev);

    while(!vertMotor.MoveTo(vertPos[9]-100));

    P1.writeDiscrete(true,modOutput,armBWD);
    while(!P1.readDiscrete(modInput,armRet)){
      //Doothig
    }
    P1.writeDiscrete(false,modOutput,armBWD);

    while(!horizMotor.MoveTo(horizPos[i]));

    vertMotor.Home();
    while(!vertMotor.MoveTo(vertPos[i]-30));

    P1.writeDiscrete(true,modOutput,armFWD);
    while(!P1.readDiscrete(modInput,armExt)){
      //Doothig
    }
    P1.writeDiscrete(false,modOutput,armFWD);

    while(!vertMotor.MoveTo(vertPos[i]));

    P1.writeDiscrete(true,modOutput,armBWD);
    while(!P1.readDiscrete(modInput,armRet)){
      //Doothig
    }
    P1.writeDiscrete(false,modOutput,armBWD);

    i++;
    if (i>8){
      i=0;
    }

    currentState = GetBox;

    break;
    default:
    
      break;
  }
}
