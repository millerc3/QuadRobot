#include <Arduino.h>

#include <array>

#include "drivers/Button.h"
#include "app/Robot.h"

//#define RUN_SERVO_HOMING

uint32_t lastMillis;

bool robotEnabled = false;
Button enablePrintingButton(32, Button::Mode_t::EXTERNAL_PULLDOWN);
Robot robot;


void setup() {
  Serial.begin(115200);
  lastMillis = millis();

  robot.init();

  #ifdef RUN_SERVO_HOMING
    robot.ApplyServoHome();
  #endif

  enablePrintingButton.init();


  
}

bool once = false;

void loop() {
  // DEBUG REMOVE

  static unsigned long lastPrint = 0;
  static unsigned long loopCount = 0;

  loopCount++;

  unsigned long _now = millis();
  if (_now - lastPrint >= 1000)
  {
      Serial.print("Loop Hz: ");
      Serial.println(loopCount);
      loopCount = 0;
      lastPrint = _now;
  }

  // DEBUG REMOVE




    uint32_t now = millis();
    uint32_t dt = now - lastMillis;
    lastMillis = now;

    


    enablePrintingButton.update();
    if (enablePrintingButton.wasPressed()) {
      robotEnabled = !robotEnabled;
      if (robotEnabled) {
        Serial.println("Robot ENABLED");
      }
      else {
        Serial.println("Robot DISABLED");
      }
    }


    /// PUT ALL ROBOT LOGIC AFTER THIS - THIS WILL PREVENT IT FROM HAPPENING
    ///   IF ONLY DOING HOMING
    #ifdef RUN_SERVO_HOMING
    return;
    #endif

    if (!robotEnabled) return;

    // if (!once) {
    //   robot.setRightFrontLegPos(70.0f, 5.0f, 0.0f);
    //   once = true;
    // }
  

    robot.update(dt);
}
