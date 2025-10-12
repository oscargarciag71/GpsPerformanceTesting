#include <Arduino.h>
#include "GpsNEO6M.h"
#include <HardwareSerial.h>
#include <SparkFun_u-blox_GNSS_Arduino_Library.h>

GpsNEO6M myGPS;

#define GPS_RX_PIN 16
#define GPS_TX_PIN 17



// Define variables to hold GPS data
float lat = 0.0;
float lon = 0.0;  
int time_h = 0.0;  
int time_m = 0.0;
int time_s = 0.0;
int hdop = 0.0;


void setup() {
  Serial.begin(115200); // Start serial com
  delay(100);         // Start GPS com
  myGPS.begin();
  delay(100);
  //myGPS.sendUBXCommand(myGPS.disableVELNED, sizeof(myGPS.disableVELNED));
  //myGPS.readUBXCommand(1000);
  myGPS.sendUBXCommand(myGPS.enableSBAS, sizeof(myGPS.enableSBAS));
  myGPS.readUBXCommand(1000);
  //myGPS.sendUBXCommand(myGPS.setRate1Hz, sizeof(myGPS.setRate1Hz));
  //myGPS.readUBXCommand(1000);
  //myGPS.sendUBXCommand(myGPS.disableRMC, sizeof(myGPS.disableRMC));
  //myGPS.readUBXCommand(1000);
  //myGPS.sendUBXCommand(myGPS.disableGLL, sizeof(myGPS.disableGLL));
  //myGPS.readUBXCommand(1000);
  //myGPS.sendUBXCommand(myGPS.disableGGA, sizeof(myGPS.disableGGA));
  //myGPS.readUBXCommand(1000);
  //myGPS.sendUBXCommand(myGPS.disableVTG, sizeof(myGPS.disableVTG));
  //myGPS.readUBXCommand(1000);
  //myGPS.sendUBXCommand(myGPS.disableGSA, sizeof(myGPS.disableGSA));
  //myGPS.readUBXCommand(1000);
  //myGPS.sendUBXCommand(myGPS.disableGSV, sizeof(myGPS.disableGSV));
  //myGPS.readUBXCommand(1000);
  myGPS.sendUBXCommand(myGPS.enableVELNED, sizeof(myGPS.enableVELNED));
  myGPS.readUBXCommand(1000);
  myGPS.sendUBXCommand(myGPS.enableRMC, sizeof(myGPS.enableRMC));
  myGPS.readUBXCommand(1000);
  myGPS.sendUBXCommand(myGPS.enableVTG, sizeof(myGPS.enableVTG));
  myGPS.readUBXCommand(1000);
  myGPS.sendUBXCommand(myGPS.enableGLL, sizeof(myGPS.enableGLL));
  myGPS.readUBXCommand(1000);
  myGPS.sendUBXCommand(myGPS.enableGSV, sizeof(myGPS.enableGSV));
  myGPS.readUBXCommand(1000);
  Serial.println("Setup complete");

}

void loop() { 

  float NMEASpeed; float NMEAHeading;
  float UBXSpeed; float UBXHeading; 

    myGPS.update();  // Always feed new data to both parsers

    float speed_knots = 0.0;
    float heading_deg = 0.0;
    float lat = 0.0;
    float lon = 0.0;
    float time = 0.0;
    float hdop = 0.0;

    if (myGPS.readSpeedHeading(speed_knots, heading_deg, lat, lon, time, hdop)) {
    }

}
