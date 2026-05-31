/*
 * ESP32 TWAI/CAN Transmitter Example
 * 
 * Functionality:
 * - Initializes CAN controller at 500kbps
 * - Transmits standard CAN frames with ID 0x123
 * - Sends 8-byte payload (0x01-0x08) every second
 * - Prints transmission details to serial monitor
 * 
 * Hardware Connections:
 * - TX: GPIO7, RX: GPIO6
 * 
 * Usage:
 * - Connect to CAN bus with proper termination
 * - Monitor output at 115200 baud
 */


#include <driver/twai.h>

#define CAN1_TX_PIN GPIO_NUM_7
#define CAN1_RX_PIN GPIO_NUM_6

struct CANFrame {
  uint32_t id;         // 32-bit identifier (4 bytes)
  uint8_t data[8];     // 8-byte preset array
};

unsigned long lastDiagSent = millis(); //
unsigned long lastDistanceSent = millis(); //

const CANFrame FRAME_DIAGNOSTIC = {0x718, {0x33, 0x51, 0x18, 0x0B, 0x04, 0x00, 0x00, 0x00}};
const CANFrame FRAME_DIRECTION = {0x44B, {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}};
const CANFrame FRAME_DISTANCE = {0x44A, {0xFF, 0x27, 0xFF, 0x07, 0xFF, 0x47, 0xFF, 0x27}};
//CANFrame FRAME_Status = {0x14A, {0x00, 0x00, 0x00, 0x00, 0xFE, 0xFE, 0x01, 0x83}};
CANFrame FRAME_Status = {0x14A, {0x00, 0x02, 0x00, 0x00, 0xFE, 0xFE, 0x01, 0x83}};


//CANFrame FRAME_WheelSpeed = {0x24A, {0x01, 0x16, 0x01, 0x16, 0x01, 0x16, 0x01, 0x16}};
CANFrame FRAME_WheelSpeed = {0x24A, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}};


bool setupCAN1()
{
  twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT((gpio_num_t)CAN1_TX_PIN, (gpio_num_t)CAN1_RX_PIN, TWAI_MODE_NORMAL);
  twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();  // 500 kbps
  twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

  if (twai_driver_install(&g_config, &t_config, &f_config) != ESP_OK) {
    Serial.println("Failed to install TWAI driver");
    return false;
  }

  if (twai_start() != ESP_OK) {
    Serial.println("Failed to start TWAI driver");
    return false;
  }

  Serial.println("TWAI (CAN1) sender started...");
  return true;
}

void sendCAN1Message(CANFrame frame)
{
   twai_message_t message = {};  
  message.identifier = frame.id;     // Standard CAN1 ID
  message.flags = TWAI_MSG_FLAG_NONE;
  message.extd = 0;               // Standard frame
  message.rtr = 0;                // Not a remote frame
  message.data_length_code = 8;  // 8-byte data frame

  for (int i = 0; i < 8; i++) {
    message.data[i] = frame.data[i];
  }

  esp_err_t result = twai_transmit(&message, pdMS_TO_TICKS(100));
  if (result == ESP_OK) {
    //Serial.print("Message sent: [0x");
    //Serial.print(message.identifier, HEX);
    //Serial.print("] ");
    //for (int i = 0; i < message.data_length_code; i++) {
    //  Serial.printf("0x%02X", message.data[i]);
    //  if (i < message.data_length_code - 1) Serial.print(", ");
    //}
    //Serial.println();
  } else if (result == ESP_ERR_TIMEOUT) {
    Serial.println("Transmit timeout – bus busy or buffer full");
  } else {
    Serial.printf("Transmit error: %s\n", esp_err_to_name(result));
  }
}

void setup()
{
  Serial.begin(115200);
  delay(1000);
  Serial.println("Initializing CAN1 sender...");
  if (!setupCAN1()) {
    Serial.println("Setup failed. Halting.");
    while (1);
  };
  

}

void loop()
{
  unsigned long now = millis();

  if (now - lastDiagSent >= 1000) {
    lastDiagSent = now;
    sendCAN1Message(FRAME_DIAGNOSTIC);
  }

  // Leave off unless needed
  // if (now - lastDistanceSent >= 100) {
  //   lastDistanceSent = now;
  //   sendCAN1Message(FRAME_DISTANCE);
  // }

  FRAME_Status.data[6]++;

  sendCAN1Message(FRAME_Status);
  sendCAN1Message(FRAME_DIRECTION);
  sendCAN1Message(FRAME_WheelSpeed);

  delay(10);
}
























