#include "GpsNEO6M.h"

const uint8_t GpsNEO6M::setRate1Hz[14] = {
    0xB5, 0x62,             // Header
    0x06, 0x08,             // CFG-RATE
    0x06, 0x00,             // Payload length = 6 bytes
    0xE8, 0x03,             // Measurement rate = 1000 ms
    0x01, 0x00,             // Navigation rate = 1
    0x01, 0x00,             // Time reference = UTC
    0x01, 0x39              // Checksum
};
const uint8_t GpsNEO6M::setRate2Hz[14] = {
    0xB5, 0x62,             // Header
    0x06, 0x08,             // CFG-RATE
    0x06, 0x00,             // Payload length = 6 bytes
    0xF4, 0x01,             // Measurement rate = 500 ms
    0x01, 0x00,             // Navigation rate = 1
    0x01, 0x00,             // Time reference = UTC
    0x0B, 0x77              // Checksum
};
const uint8_t GpsNEO6M::setRate5Hz[14] = {
    0xB5, 0x62,             // Header
    0x06, 0x08,             // CFG-RATE
    0x06, 0x00,             // Payload length = 6 bytes
    0xC8, 0x00,             // Measurement rate = 200 ms
    0x01, 0x00,             // Navigation rate = 1
    0x01, 0x00,             // Time reference = UTC
    0xDE, 0x6A              // Checksum
};

// UBX command to enable SBAS
const uint8_t GpsNEO6M::enableSBAS[16] = {
    0xB5, 0x62,   // Sync chars
    0x06, 0x16,   // CFG-SBAS
    0x08, 0x00,   // Payload length
    0x01, 0x03, 0x03, 0x00,   // Enable, corrections+integrity
    0x00, 0x00, 0x00, 0x00,   // PRN mask (auto)
    0x2A, 0xE6    // Checksum
};

// --------------------- Initialize GPS ---------------------
void GpsNEO6M::begin() {
    gpsSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
    delay(200);
    Serial.println("GPS initialized (NMEA mode).");

    sendUBXCommand(setRate1Hz, sizeof(setRate1Hz));
    /*
    if (!gpsUBX.begin(gpsSerial)) {
        Serial.println("UBX GPS init failed!");
    } else {
        Serial.println("UBX GPS initialized.");
    }

    gpsUBX.setNavigationFrequency(5); // 5 Hz update rate

    gpsUBX.setUART1Output(COM_TYPE_UBX);

    // 3. Disable individual NMEA sentences (for safety)
    gpsUBX.disableNMEAMessage(UBX_NMEA_GLL, COM_PORT_UART1);
    gpsUBX.disableNMEAMessage(UBX_NMEA_GSA, COM_PORT_UART1);
    gpsUBX.disableNMEAMessage(UBX_NMEA_GSV, COM_PORT_UART1);
    gpsUBX.disableNMEAMessage(UBX_NMEA_RMC, COM_PORT_UART1);
    gpsUBX.disableNMEAMessage(UBX_NMEA_VTG, COM_PORT_UART1);
    gpsUBX.disableNMEAMessage(UBX_NMEA_GGA, COM_PORT_UART1);

    // 4. Explicitly enable NAV-PVT (Position, Velocity, Time)
    gpsUBX.enableMessage(UBX_CLASS_NAV, UBX_NAV_PVT, COM_PORT_UART1, 1, 1000);
*/
}

// --------------------- Read NMEA sentences ---------------------
void GpsNEO6M::updateNMEA() {
    while (gpsSerial.available()) {
        char c = gpsSerial.read();
        gpsNMEA.encode(c);     // NMEA parser
    }
}

void GpsNEO6M::echoAscii() {
    while (gpsSerial.available()) {
        char c = gpsSerial.read();
        Serial.write(c);
    }
    
}

void GpsNEO6M::echoHex() {
    while (gpsSerial.available()) {
        uint8_t b = gpsSerial.read();
        if (b < 0x10) Serial.print("0");  // Leading 0 for readability
        Serial.print(b, HEX);
        Serial.print(" ");
    }
    Serial.println();
}

bool GpsNEO6M::isUpdated() {
    return gpsNMEA.location.isUpdated();
}

void GpsNEO6M::readData(float &lat, float &lon, int &time_h, int &time_m, int &time_s, int &hdop) {

    //updateNMEA();
    //nmea_speed = gpsNMEA.speed.isValid() ? gpsNMEA.speed.knots() : -1;
    //nmea_heading = gpsNMEA.course.isValid() ? gpsNMEA.course.deg() : -1;

    updateNMEA();
    lat = gpsNMEA.location.lat();
    lon = gpsNMEA.location.lng();

    // UTC time
    time_h = gpsNMEA.time.isValid() ? gpsNMEA.time.hour() : -1;
    time_m = gpsNMEA.time.isValid() ? gpsNMEA.time.minute() : -1;
    time_s = gpsNMEA.time.isValid() ? gpsNMEA.time.second() : -1;

    hdop = gpsNMEA.hdop.value();
    
}
/*
    // 2. UBX parsingwh
    gpsUBX.checkUblox();

    ublox_speed = gpsUBX.getFixType() >= 2 ? gpsUBX.getGroundSpeed() * MS_TO_KNOTS : -1;
    ublox_heading = (ublox_speed >= 1.0) ? gpsUBX.getHeading() : -1;

    time_m = gpsUBX.getMinute();
    time_s = gpsUBX.getSecond();
}
    */

void GpsNEO6M::sendUBXCommand(const uint8_t *cmd, uint8_t len) {
  gpsSerial.write(cmd, len);
}