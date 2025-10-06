#pragma once

#include <Arduino.h>
#include <SparkFun_u-blox_GNSS_Arduino_Library.h>
#include <TinyGPS++.h>

// Define constants
#define GPS_BAUD   9600
#define GPS_RX_PIN 16
#define GPS_TX_PIN 17
#define MS_TO_KNOTS 1.94384


class GpsNEO6M {
public:

    // Variables

    bool error_flag = false;    // true if init failed or unusable

    //bool ubx_valid;             // True if UBX GPS has 2D or 3D fix
    //double ubx_speed_knots;     // Doppler-based ground speed (knots)
    //double ubx_heading_deg;     // Heading from UBX (degrees)
    //uint8_t ubx_fixType;        // Fix type: 0=none, 2=2D, 3=3D
    //uint8_t ubx_numSats;        // Satellites used
    //double ubx_hdop;            // Horizontal Dilution of Precision
    //double ubx_vdop;            // Vertical Dilution of Precision
    //String ubx_timeUTC;         // UTC time as "hh:mm:ss"
    //String ubx_signalQuality;   // "GOOD" or "POOR" based on HDOP and fix

    bool nmea_Valid;
    double nmea_Speed_knots;
    double nmea_Heading_deg;
    double nmea_hdop;
    String nmea_signalQuality; // "GOOD" or "POOR" based on HDOP
    
    // Functions 
    void begin();               // Initialize the GPS module (UBX + NMEA)
    void readData(float &lat, float &lon, int &time_h, int &time_m, int &time_s, int &hdop);         // Read current GPS data from both UBX and NMEA
    void echoHex();
    void echoAscii();              // Echo raw NMEA data to Serial Monitor for debugging
    bool isUBX() { return false; } // True if using UBX protocol (false = NMEA)
    bool isUpdated();
    void sendUBXCommand(const uint8_t *cmd, uint8_t len);

    static const uint8_t enableSBAS[16];

private:
    SFE_UBLOX_GNSS gpsUBX;                  // UBX parser
    HardwareSerial &gpsSerial = Serial2;
    TinyGPSPlus gpsNMEA;        // NMEA parser
    void updateNMEA();          // Read bytes from GPS and feed both parsers
    //void sendUBXCommand(const uint8_t *cmd, uint8_t len);

    // Commands to change GPS rate
    static const uint8_t setRate1Hz[14];
    static const uint8_t setRate2Hz[14];
    static const uint8_t setRate5Hz[14];
};