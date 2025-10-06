#include <Arduino.h>
#include "GpsNEO6M.h"
#include <HardwareSerial.h>

GpsNEO6M myGPS;

// Define variables to hold GPS data
float lat = 0.0;
float lon = 0.0;  
int time_h = 0.0;  
int time_m = 0.0;
int time_s = 0.0;
int hdop = 0.0;


void setup() {
  Serial.begin(115200); // Start serial com
  myGPS.begin();
}

void loop() {

  myGPS.sendUBXCommand(myGPS.enableSBAS, sizeof(myGPS.enableSBAS));
  delay(500); // Enable SBAS (WAAS/EGNOS)
  myGPS.echoHex(); 

  delay(1000);

  //myGPS.readData(lat, lon, time_h, time_m, time_s,hdop); 

  //if (myGPS.isUpdated()) {
    // New GPS data is available 
    /*
    if (!myGPS.error_flag){
      
      Serial.print(lat,6);
      Serial.print(",");
      Serial.print(lon,6);
      Serial.print(",");
      Serial.print(time_h);
      Serial.print(":");
      Serial.print(time_m);
      Serial.print(":");
      Serial.print(time_s);
      Serial.print(",");
      Serial.println(hdop); // Horizontal Dim. of Precision (100ths-i32)
      Serial.flush();
      
    } else {
      Serial.println("GPS error");
    }
    */
  //}


}