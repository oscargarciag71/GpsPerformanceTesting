#include "GpsNEO6M.h"
#include <SparkFun_u-blox_GNSS_Arduino_Library.h>


const uint8_t GpsNEO6M::enableSBAS[14] = {
    0xB5, 0x62,   // Sync chars
    0x06, 0x16,   // CFG-SBAS
    0x08, 0x00,   // Payload length 8 bytes
    0x01, 0x02, 0x01, 0x00,   // Enable, corrections, max1 satellite, PRN mas (auto)
    0x00, 0x00, 0x00, 0x00,   // PRN mask (auto)
};
const uint8_t GpsNEO6M::disableSBAS[14] = {
    0xB5, 0x62,   // Sync chars
    0x06, 0x16,   // CFG-SBAS
    0x08, 0x00,   // Payload length 8 bytes
    0x00, 0x02, 0x01, 0x00,   // Enable, corrections, max1 satellite, PRN mas (auto)
    0x00, 0x00, 0x00, 0x00,   // PRN mask (auto)
};

const uint8_t GpsNEO6M::setRate1Hz[12] = {
    0xB5, 0x62,             // Header
    0x06, 0x08,             // CFG-RATE
    0x06, 0x00,             // Payload length = 6 bytes
    0xE8, 0x03,             // Measurement rate = 1000 ms
    0x01, 0x00,             // Navigation rate = 1
    0x01, 0x00,             // Time reference = UTC
};
const uint8_t GpsNEO6M::setRate2Hz[12] = {
    0xB5, 0x62,             // Header
    0x06, 0x08,             // CFG-RATE
    0x06, 0x00,             // Payload length = 6 bytes
    0xF4, 0x01,             // Measurement rate = 500 ms
    0x01, 0x00,             // Navigation rate = 1
    0x01, 0x00,             // Time reference = UTC
};
const uint8_t GpsNEO6M::setRate5Hz[12] = {
    0xB5, 0x62,             // Header
    0x06, 0x08,             // CFG-RATE
    0x06, 0x00,             // Payload length = 6 bytes
    0xC8, 0x00,             // Measurement rate = 200 ms
    0x01, 0x00,             // Navigation rate = 1
    0x01, 0x00,             // Time reference = UTC
};

const uint8_t GpsNEO6M::enableGGA[14] = {
  0xB5, 0x62,   // Header
  0x06, 0x01,   // CFG-MSG
  0x08, 0x00,   // Payload length = 8
  0xF0, 0x00,   // NMEA class, ID
  0x00,         // I2C 
  0x01,         // UART1
  0x00,         // UART2
  0x00,         // USB
  0x00,         // SPI
  0x00,         // Reserved
};
const uint8_t GpsNEO6M::enableGLL[14] = {
  0xB5, 0x62,   // Header
  0x06, 0x01,   // CFG-MSG
  0x08, 0x00,   // Payload length = 8
  0xF0, 0x01,   // NMEA class, ID
  0x00,         // I2C 
  0x01,         // UART1
  0x00,         // UART2
  0x00,         // USB
  0x00,         // SPI
  0x00,         // Reserved
};
const uint8_t GpsNEO6M::enableGSA[14] = {
  0xB5, 0x62,   // Header
  0x06, 0x01,   // CFG-MSG
  0x08, 0x00,   // Payload length = 8
  0xF0, 0x02,   // NMEA class, ID
  0x00,         // I2C 
  0x01,         // UART1
  0x00,         // UART2
  0x00,         // USB
  0x00,         // SPI
  0x00,         // Reserved
};
const uint8_t GpsNEO6M::enableGSV[14] = {
  0xB5, 0x62,   // Header
  0x06, 0x01,   // CFG-MSG
  0x08, 0x00,   // Payload length = 8
  0xF0, 0x03,   // NMEA class, ID
  0x00,         // I2C 
  0x01,         // UART1
  0x00,         // UART2
  0x00,         // USB
  0x00,         // SPI
  0x00,         // Reserved
};
const uint8_t GpsNEO6M::enableRMC[14] = {
  0xB5, 0x62,   // Header
  0x06, 0x01,   // CFG-MSG
  0x08, 0x00,   // Payload length = 8
  0xF0, 0x04,   // NMEA class, ID
  0x00,         // I2C
  0x01,         // UART1
  0x00,         // UART2
  0x00,         // USB
  0x00,         // SPI
  0x00,         // Reserved
};
const uint8_t GpsNEO6M::enableVTG[14] = {
  0xB5, 0x62,   // Header
  0x06, 0x01,   // CFG-MSG
  0x08, 0x00,   // Payload length = 8
  0xF0, 0x05,   // NMEA class
  0x00,         // I2C
  0x01,         // UART1
  0x00,         // UART2
  0x00,         // USB
  0x00,         // SPI
  0x00,         // Reserved
};
const uint8_t GpsNEO6M::disableGGA[14] = {
  0xB5, 0x62,   // Header
  0x06, 0x01,   // CFG-MSG
  0x08, 0x00,   // Payload length = 8
  0xF0, 0x00,   // NMEA class, ID
  0x00,         // I2C
  0x00,         // UART1
  0x00,         // UART2
  0x00,         // USB
  0x00,         // SPI
  0x00,         // Reserved
};
const uint8_t GpsNEO6M::disableGLL[14] = {
  0xB5, 0x62,   // Header
  0x06, 0x01,   // CFG-MSG
  0x08, 0x00,   // Payload length = 8
  0xF0, 0x01,   // NMEA class, ID
  0x00,         // I2C
  0x00,         // UART1
  0x00,         // UART2
  0x00,         // USB
  0x00,         // SPI
  0x00,         // Reserved
};
const uint8_t GpsNEO6M::disableGSA[14] = {
  0xB5, 0x62,   // Header
  0x06, 0x01,   // CFG-MSG
  0x08, 0x00,   // Payload length = 8
  0xF0, 0x02,   // NMEA class and ID
  0x00,         // I2C
  0x00,         // UART1
  0x00,         // UART2
  0x00,         // USB
  0x00,         // SPI
  0x00,         // Reserved
};
const uint8_t GpsNEO6M::disableGSV[14] = {
  0xB5, 0x62,   // Header
  0x06, 0x01,   // CFG-MSG
  0x08, 0x00,   // Payload length = 8
  0xF0, 0x03,   // NMEA class and ID
  0x00,         // I2C
  0x00,         // UART1
  0x00,         // UART2
  0x00,         // USB
  0x00,         // SPI
  0x00,         // Reserved
};
const uint8_t GpsNEO6M::disableRMC[14] = {
  0xB5, 0x62,   // Header
  0x06, 0x01,   // CFG-MSG
  0x08, 0x00,   // Payload length = 8
  0xF0, 0x04,   // NMEA class, ID
  0x00,         // I2C
  0x00,         // UART1
  0x00,         // UART2
  0x00,         // USB
  0x00,         // SPI
  0x00,         // Reserved
};
const uint8_t GpsNEO6M::disableVTG[14] = {
  0xB5, 0x62,   // Header
  0x06, 0x01,   // CFG-MSG
  0x08, 0x00,   // Payload length = 8
  0xF0, 0x05,   // NMEA class, ID
  0x00,         // I2C
  0x00,         // UART1
  0x00,         // UART2
  0x00,         // USB
  0x00,         // SPI
  0x00,         // Reserved
};

const u_int8_t GpsNEO6M::enableVELNED[14] = {
    0xB5, 0x62,   // Sync chars
    0x06, 0x01,   // CFG-MSG
    0x08, 0x00,   // Payload length 8 bytes
    0x01, 0x12,   // Message Class and ID (NAV-VELNED)
    0x00,         // i2c
    0x01,         // UART1
    0x00,         // UART2
    0x00,         // USB
    0x00,         // SPI
    0x00,         // reserved
    
};
const u_int8_t GpsNEO6M::disableVELNED[14] = {
    0xB5, 0x62,   // Sync chars
    0x06, 0x01,   // CFG-MSG
    0x08, 0x00,   // Payload length 8 bytes
    0x01, 0x12,   // Message Class and ID (NAV-VELNED)
    0x00,         // i2c
    0x00,         // UART1
    0x00,         // UART2
    0x00,         // USB
    0x00,         // SPI
    0x00,         // reserved
};

// --------------------- Initialize GPS ---------------------

void GpsNEO6M::begin() {
    gpsSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
    delay(200);
    Serial.println("GPS initialized");

    //sendUBXCommand(setRate1Hz, sizeof(setRate1Hz));
    //Serial.println("UBX command sent");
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

void GpsNEO6M::updateNMEA() {
    while (gpsSerial.available()) {
        char c = gpsSerial.read();
        gpsNMEA.encode(c);     // NMEA parser
        Serial.print(c); // For debugging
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
    return gpsNMEA.time.isUpdated();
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

void GpsNEO6M::sendUBXCommand(const uint8_t *msg, uint8_t len) {
    // Calculate checksum over CLASS, ID, LENGTH, and PAYLOAD (msg[2] to msg[len-1])
    uint8_t ckA = 0, ckB = 0;
    for (size_t i = 2; i < len; i++) {
        ckA += msg[i];
        ckB += ckA;
    }
    // Create buffer for message + checksum
    uint8_t buf[len + 2];
    memcpy(buf, msg, len);
    buf[len]     = ckA;
    buf[len + 1] = ckB;
    gpsSerial.write(buf, len + 2);
}

void GpsNEO6M::computeChecksum(uint8_t *data, uint16_t length, uint8_t &ck_a, uint8_t &ck_b) {
  ck_a = 0;
  ck_b = 0;
  for (uint16_t i = 0; i < length; i++) {
    ck_a = (ck_a + data[i]) & 0xFF;
    ck_b = (ck_b + ck_a) & 0xFF;
  }
}

int32_t GpsNEO6M::bytesToInt32(uint8_t *b) {
    return ((int32_t)b[0]) | ((int32_t)b[1] << 8) | ((int32_t)b[2] << 16) | ((int32_t)b[3] << 24);
}

int GpsNEO6M::readUBXCommand(uint16_t timeoutMs) {
  uint8_t buf[10];
  uint8_t idx = 0;
  uint32_t start = millis();

  while (millis() - start < timeoutMs) {
    if (gpsSerial.available()) {
      uint8_t b = gpsSerial.read();

      // Sync chars
      if (idx == 0 && b != 0xB5) continue;
      if (idx == 1 && b != 0x62) { idx = 0; continue; }

      buf[idx++] = b;

      // ACK/NAK messages are always 10 bytes
      if (idx == 10) {
        // Verify checksum
        uint8_t ck_a, ck_b;
        computeChecksum(buf + 2, 6, ck_a, ck_b);
        if (ck_a != buf[8] || ck_b != buf[9]) {
          Serial.println("Checksum error!");
          return -1;
        }

        // Class 0x05 = ACK
        if (buf[2] == 0x05 && buf[3] == 0x01) {
          Serial.println("ACK-ACK received");
          return 1;
        }
        else if (buf[2] == 0x05 && buf[3] == 0x00) {
          Serial.println("ACK-NAK received");
          return -1;
        }
        else {
          Serial.println("Unexpected UBX message");
          return -1;
        }
      }
    }
  }

  Serial.println("Timeout waiting for ACK");
  return 0;
}

bool GpsNEO6M::readUBXSpeedHeading(float &hSpeed, float &heading) {
    if (!gpsSerial.available()) return false;
    uint8_t c = gpsSerial.peek();
    if (state == WAIT_HEADER1 && c != UBX_HEADER1) {
        Serial.print("NMEASALS");
        return false; // let NMEA parser handle it
    }
    while (gpsSerial.available()) {
        uint8_t c = gpsSerial.read();
        switch (state) {
            case WAIT_HEADER1:
                if (c == UBX_HEADER1){
                    state = WAIT_HEADER2;
                }
                else {
                    Serial.println("Header1 not matched");
                }
                break;
            case WAIT_HEADER2:
                if (c == UBX_HEADER2){
                    state = WAIT_CLASS;
                }
                else { 
                    state = WAIT_HEADER1;
                    Serial.println("Header2 not matched");
                }
                break;
            case WAIT_CLASS:
                msgClass = c;
                state = WAIT_ID;
                break;
            case WAIT_ID:
                msgID = c;
                state = WAIT_LEN1;
                break;
            case WAIT_LEN1:
                msgLen = c;
                state = WAIT_LEN2;
                break;
            case WAIT_LEN2:
                msgLen |= (c << 8);
                if (msgLen > PAYLOAD_LEN) {
                    state = WAIT_HEADER1;
                    Serial.println("Length too long, resetting");
                    break;
                }
                payloadIndex = 0;
                state = WAIT_PAYLOAD;
                break;
            case WAIT_PAYLOAD:
                payload[payloadIndex++] = c;
                if (payloadIndex >= msgLen){
                    state = WAIT_CK_A;
                }
                break;
            case WAIT_CK_A:
                ckA = c;
                state = WAIT_CK_B;
                break;
            case WAIT_CK_B:
                ckB = c;

                // Verify checksum and correct message
                uint8_t calcA, calcB;
                uint8_t temp[4 + PAYLOAD_LEN];
                temp[0] = msgClass;
                temp[1] = msgID;
                temp[2] = msgLen & 0xFF;      // LSB
                temp[3] = (msgLen >> 8) & 0xFF; // MSB
                memcpy(&temp[4], payload, msgLen);
                computeChecksum(temp, 4 + msgLen, calcA, calcB);

                if (calcA == ckA && calcB == ckB && msgClass == NAV_CLASS && msgID == VELNED_ID) {
                    int32_t gSpeedRaw = bytesToInt32(&payload[20]);
                    int32_t headingRaw = bytesToInt32(&payload[24]);

                    hSpeed = gSpeedRaw / 100.0 * MS_TO_KNOTS;        // cm/s → m/s → knots
                    heading = headingRaw * 1e-5;       // 1e-5 deg → deg

                    state = WAIT_HEADER1;
                    return true;
                }
                else {
                    Serial.println("Checksum or message mismatch");
                    Serial.print("Received Class: "); Serial.println(msgClass, HEX);
                    Serial.print("Received ID: "); Serial.println(msgID, HEX);
                    Serial.print("Received CK_A: "); Serial.println(ckA, HEX);
                    Serial.print("Received CK_B: "); Serial.println(ckB, HEX);
                    Serial.print("Calculated CK_A: "); Serial.println(calcA, HEX);
                    Serial.print("Calculated CK_B: "); Serial.println(calcB, HEX); 
                }

                state = WAIT_HEADER1;
                break;
        }
    }
    return false;  // No valid packet parsed yet
    
}

bool GpsNEO6M::readNMEASpeedHeading(float &speed_knots, float &heading_deg) {

    updateNMEA(); // Parse new NMEA data
    bool valid = false;

    while (gpsSerial.available()) {
        Serial.print("HJAB");
        char c = gpsSerial.read();

    if (c == '\n') {
        Serial.print("RAW NMEA: ");
        Serial.println(nmeaRaw);
        nmeaRaw = "";
    } else {
        nmeaRaw += c;
    }

    gpsNMEA.encode(c);
    }
    if (gpsNMEA.speed.isUpdated()) {
        float speed_knots = gpsNMEA.speed.knots();
        valid = true;
    }
    if (gpsNMEA.course.isUpdated()) {
        float heading_deg = gpsNMEA.course.deg();
        valid = true;
    }

    return valid;
}

void GpsNEO6M::update() {
    while (gpsSerial.available()) {
        uint8_t c = gpsSerial.read();
        static bool inNMEA = false;


        // Feed to UBX parser
        parseUBXByte(c);

// Detect start of an NMEA sentence
        if (c == '$') {
            inNMEA = true;
            nmeaRaw = "";
            nmeaRaw += (char)c;
            gpsNMEA.encode(c);
        }
        else if (inNMEA) {
            // Inside an NMEA sentence
            if (c == '\n') {
                nmeaRaw += (char)c;
                gpsNMEA.encode('\r'); // TinyGPS expects CRLF
                gpsNMEA.encode('\n');
                inNMEA = false;

                //Serial.print("RAW NMEA: ");
                //Serial.println(nmeaRaw);
            } 
            else if (isprint(c) || c == ',' || c == '*' || c == '.' || c == '\r') {
                // Only feed clean printable characters
                gpsNMEA.encode(c);
                nmeaRaw += (char)c;
            } 
            else {
                // Unexpected binary junk, abort this sentence
                inNMEA = false;
                nmeaRaw = "";
            }
        }

    }
}

void GpsNEO6M::parseUBXByte(uint8_t c) {
    switch (state) {
        case WAIT_HEADER1:
            if (c == UBX_HEADER1) state = WAIT_HEADER2;
            break;

        case WAIT_HEADER2:
            if (c == UBX_HEADER2) state = WAIT_CLASS;
            else state = WAIT_HEADER1;
            break;

        case WAIT_CLASS:
            msgClass = c;
            state = WAIT_ID;
            break;

        case WAIT_ID:
            msgID = c;
            state = WAIT_LEN1;
            break;

        case WAIT_LEN1:
            msgLen = c;
            state = WAIT_LEN2;
            break;

        case WAIT_LEN2:
            msgLen |= (c << 8);
            if (msgLen > PAYLOAD_LEN) {
                state = WAIT_HEADER1;
                return;
            }
            payloadIndex = 0;
            state = WAIT_PAYLOAD;
            break;

        case WAIT_PAYLOAD:
            payload[payloadIndex++] = c;
            if (payloadIndex >= msgLen)
                state = WAIT_CK_A;
            break;

        case WAIT_CK_A:
            ckA = c;
            state = WAIT_CK_B;
            break;

        case WAIT_CK_B:
            ckB = c;
            handleUBXPacket();
            state = WAIT_HEADER1;
            break;
    }
}


void GpsNEO6M::handleUBXPacket() {
    uint8_t calcA, calcB;
    uint8_t temp[4 + PAYLOAD_LEN];
    temp[0] = msgClass;
    temp[1] = msgID;
    temp[2] = msgLen & 0xFF;
    temp[3] = (msgLen >> 8) & 0xFF;
    memcpy(&temp[4], payload, msgLen);
    computeChecksum(temp, 4 + msgLen, calcA, calcB);

    if (calcA == ckA && calcB == ckB && msgClass == NAV_CLASS && msgID == VELNED_ID) {
        int32_t gSpeedRaw = bytesToInt32(&payload[20]);
        int32_t headingRaw = bytesToInt32(&payload[24]);

        lastUBXSpeed = gSpeedRaw / 100.0 * MS_TO_KNOTS;
        lastUBXHeading = headingRaw * 1e-5;
        ubxValid = true;
    }
}

static int lastSecond = -1;
bool GpsNEO6M::readSpeedHeading(float &speed_knots, float &heading_deg, float &latitude, float &longitude, float &time, float &hdop) {
    update(); // Read both UBX and NMEA

    bool valid = false;

    // UBX
    if (ubxValid) {
        speed_knots = lastUBXSpeed;
        heading_deg = lastUBXHeading;
        ubxValid = false;
        valid = true;

        Serial.print(speed_knots, 2);
        Serial.print(",");
        Serial.print(heading_deg, 2);
        Serial.print(",");

    }


if (gpsNMEA.speed.isUpdated() || gpsNMEA.course.isUpdated()) {
    speed_knots = gpsNMEA.speed.knots();
    heading_deg = gpsNMEA.course.deg();
    latitude = gpsNMEA.location.lat();
    longitude = gpsNMEA.location.lng();
    hdop = gpsNMEA.hdop.value();
    valid = true;

    int yes = gpsNMEA.hdop.value();

    int time_h = gpsNMEA.time.isValid() ? gpsNMEA.time.hour() : -1;
    int time_m = gpsNMEA.time.isValid() ? gpsNMEA.time.minute() : -1;
    int time_s = gpsNMEA.time.isValid() ? gpsNMEA.time.second() : -1;

    Serial.print(speed_knots, 2);
    Serial.print(",");
    Serial.print(heading_deg, 2);
    Serial.print(",");
    Serial.print(latitude, 6);
    Serial.print(",");
    Serial.print(longitude, 6);
    Serial.print(",");
    Serial.print(time_h);
    Serial.print(":");
    Serial.print(time_m);
    Serial.print(":");
    Serial.print(time_s);
    Serial.print(",");
    Serial.println(hdop);



}

    return valid;
}
