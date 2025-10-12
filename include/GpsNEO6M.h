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
    int readUBXCommand(uint16_t timeoutMs = 1000);
    bool readUBXSpeedHeading(float &hSpeed, float &heading);
    bool readNMEASpeedHeading(float &speed_knots, float &heading_deg);
    void update();    
    bool readSpeedHeading(float &speed_knots, float &heading_deg, float &latitude, float &longitude, float &time, float &hdop);


    static const uint8_t enableSBAS[14];
    static const uint8_t disableSBAS[14];
    static const uint8_t setRate1Hz[12];
    static const uint8_t setRate2Hz[12];
    static const uint8_t setRate5Hz[12];
    static const uint8_t disableNMEA[][16];
    static const uint8_t setVELNED_2Hz[11];
    static const uint8_t enableRMC[14];
    static const uint8_t disableRMC[14];
    static const uint8_t enableGGA[14];
    static const uint8_t disableGGA[14];
    static const uint8_t enableGSA[14];
    static const uint8_t disableGSA[14];
    static const uint8_t enableGSV[14];
    static const uint8_t disableGSV[14];
    static const uint8_t enableGLL[14];
    static const uint8_t disableGLL[14];
    static const uint8_t enableVTG[14];
    static const uint8_t disableVTG[14];
    static const uint8_t enableVELNED[14];
    static const uint8_t disableVELNED[14];

private:
    SFE_UBLOX_GNSS gpsUBX;                  // UBX parser
    HardwareSerial &gpsSerial = Serial2;
    TinyGPSPlus  gpsNMEA;        // NMEA parser
    void updateNMEA();     
    void computeChecksum(uint8_t *data, uint16_t length, uint8_t &ck_a, uint8_t &ck_b);     // Read bytes from GPS and feed both parsers
    int32_t bytesToInt32(uint8_t *b);

    enum ParserState { WAIT_HEADER1, WAIT_HEADER2, WAIT_CLASS, WAIT_ID, WAIT_LEN1, WAIT_LEN2, WAIT_PAYLOAD, WAIT_CK_A, WAIT_CK_B };
    ParserState state;
    void parseUBXByte(uint8_t c);
    void handleUBXPacket();

    // UBX result storage
    float lastUBXSpeed = 0.0;
    float lastUBXHeading = 0.0;
    bool ubxValid = false;


    // Constants
    const uint8_t UBX_HEADER1 = 0xB5;
    const uint8_t UBX_HEADER2 = 0x62;
    const uint8_t NAV_CLASS = 0x01;
    const uint8_t VELNED_ID = 0x12;
    static constexpr uint8_t PAYLOAD_LEN = 36;

    // Parser variables
    uint8_t payload[PAYLOAD_LEN];
    uint8_t payloadIndex = 0;
    uint8_t msgClass, msgID;
    uint16_t msgLen;
    uint8_t ckA, ckB;
    String nmeaRaw = "";
};

