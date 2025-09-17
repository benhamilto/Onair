#include <bluefruit.h>

// Custom service and characteristic UUIDs
#define USB_CONTROL_SERVICE_UUID    "12345678-1234-1234-1234-123456789abc"
#define USB_CONTROL_CHAR_UUID       "87654321-4321-4321-4321-cba987654321"

// BLE Service and Characteristic
BLEService        usbService(USB_CONTROL_SERVICE_UUID);
BLECharacteristic usbCharacteristic(USB_CONTROL_CHAR_UUID);

const int USB_OFF_PIN = 31;
const int USB_ON_PIN = 11;

const unsigned long PULSE_DURATION = 10;     // Pin pulse duration in ms

BLEUart bleuart; // uart over ble

// Define hardware: LED and Button pins and states
const int LED_PIN = 7;
#define LED_OFF LOW
#define LED_ON HIGH

const int BUTTON_PIN = 13;
#define BUTTON_ACTIVE LOW
int lastButtonState = -1;

// Debug mode flag
bool debug_mode = true;

// Dummy methods for USB control
void turnUsbOn() {
  if (debug_mode) {
    Serial.print("Activating USB ON pin ");
    Serial.print(USB_ON_PIN);
    Serial.print(" for ");
    Serial.print(PULSE_DURATION);
    Serial.println("ms");
  }
  Serial.println("USB turned ON");
  
  digitalWrite(USB_ON_PIN, HIGH);
  delay(PULSE_DURATION);
  digitalWrite(USB_ON_PIN, LOW);
  
  if (debug_mode) {
    Serial.println("USB ON pulse complete");
  }
}

void turnUsbOff() {
  if (debug_mode) {
    Serial.print("Activating USB OFF pin ");
    Serial.print(USB_OFF_PIN);
    Serial.print(" for ");
    Serial.print(PULSE_DURATION);
    Serial.println("ms");
  }
  Serial.println("USB turned OFF");
  
  digitalWrite(USB_OFF_PIN, HIGH);
  delay(PULSE_DURATION);
  digitalWrite(USB_OFF_PIN, LOW);
  
  if (debug_mode) {
    Serial.println("USB OFF pulse complete");
  }
}

void setup() {
  Serial.begin(115200);
  
  // Wait for serial if connected
  while (!Serial) delay(10);
  
  // Initialize pins
  pinMode(USB_ON_PIN, OUTPUT);
  pinMode(USB_OFF_PIN, OUTPUT);
  digitalWrite(USB_ON_PIN, LOW);
  digitalWrite(USB_OFF_PIN, LOW);

  turnUsbOff(); // Ensure USB is off at startup
  
  Serial.println("Starting nRF52832 USB Control Service...");

 Bluefruit.begin();
  // Set max power. Accepted values are: -40, -30, -20, -16, -12, -8, -4, 0, 4
  Bluefruit.setTxPower(4);
  Bluefruit.setName("Onair");
  bleuart.begin();

  // Start advertising device and bleuart services
  Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
  Bluefruit.Advertising.addTxPower();
  Bluefruit.Advertising.addService(bleuart);
  Bluefruit.ScanResponse.addName();

  Bluefruit.Advertising.restartOnDisconnect(true);
  // Set advertising interval (in unit of 0.625ms):
  Bluefruit.Advertising.setInterval(32, 244);
  // number of seconds in fast mode:
  Bluefruit.Advertising.setFastTimeout(30);
  Bluefruit.Advertising.start(0);  
}


void loop() {
  // Check for Serial commands for debugging
 if (bleuart.available()) {
    uint8_t c;
    // use bleuart.read() to read a character sent over BLE
    c = (uint8_t) bleuart.read();
    // Print out the character for debug purposes:
    Serial.write(c);

    // If the character is one of our expected values,
    // do something:
    switch (c) {
      // 0 number or character, turn the LED off:
      case 0:
      case '0':
        turnUsbOff();
        break;
      // 1 number or character, turn the LED on:
      case 1:
      case '1':
        turnUsbOn();
        break;
      default:
        break;
    }
  }
  delay(1000);
}
