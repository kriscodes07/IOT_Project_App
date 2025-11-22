// /*
//   ESP32 <-> Arduino Rover Controller (Dual Mode)
//   ----------------------------------------------
//   Features:
//   - Bluetooth + Serial Monitor control
//   - Communicates with Arduino via Serial2
//   - Commands: F, B, L, R, S, RS, SS, SON, SOFF, etc.
//   - LED (D15) lights up only when actually connected via Bluetooth
// */

// #include "BluetoothSerial.h"

// BluetoothSerial SerialBT;

// // ====== Pin Config ======
// #define RXp2 16   // ESP32 RX2 <-- Arduino TX
// #define TXp2 17   // ESP32 TX2 --> Arduino RX
// #define BT_LED 15 // Status LED

// // ====== Variables ======
// bool isBTConnected = false;

// // ====== Callback Function ======
// void btCallback(esp_spp_cb_event_t event, esp_spp_cb_param_t *param) {
//   if (event == ESP_SPP_SRV_OPEN_EVT) {
//     // Connected
//     isBTConnected = true;
//     digitalWrite(BT_LED, HIGH);
//     Serial.println("✅ Bluetooth Connected!");
//   } else if (event == ESP_SPP_CLOSE_EVT) {
//     // Disconnected
//     isBTConnected = false;
//     digitalWrite(BT_LED, LOW);
//     Serial.println("Bluetooth Disconnected!");
//   }
// }

// // ====== Setup ======
// void setup() {
//   pinMode(BT_LED, OUTPUT);
//   digitalWrite(BT_LED, LOW);

//   Serial.begin(115200);
//   Serial2.begin(9600, SERIAL_8N1, RXp2, TXp2);
//   Serial.println("\n=== ESP32 Dual Control Rover Link Started ✅ ===");

//   // Start Bluetooth with callback
//   if (!SerialBT.begin("ESP32_Rover", true)) {  // true = enable master/slave mode
//     Serial.println("❌ Bluetooth initialization failed!");
//   } else {
//     Serial.println("✅ Bluetooth ready, name: ESP32_Rover");
//   }

//   SerialBT.register_callback(btCallback);

//   delay(1000);
//   Serial.println("You can control via Bluetooth or Serial Monitor now!");
// }

// // ====== Main Loop ======
// void loop() {
//   // 🔹 1️⃣ Handle Bluetooth Commands
//   if (SerialBT.available()) {
//     String btData = SerialBT.readStringUntil('\n');
//     btData.trim();
//     if (btData.length() > 0) {
//       Serial.print("[BT Command] ");
//       Serial.println(btData);
//       sendToArduino(btData);
//     }
//   }

//   // 🔹 2️⃣ Handle Serial Monitor Commands
//   if (Serial.available()) {
//     String serialData = Serial.readStringUntil('\n');
//     serialData.trim();
//     if (serialData.length() > 0) {
//       Serial.print("[Serial Command] ");
//       Serial.println(serialData);
//       sendToArduino(serialData);
//     }
//   }

//   // 🔹 3️⃣ Handle Arduino Responses
//   if (Serial2.available()) {
//     String fromArduino = Serial2.readStringUntil('\n');
//     fromArduino.trim();
//     if (fromArduino.length() > 0) {
//       Serial.print("[Arduino] ");
//       Serial.println(fromArduino);
//       if (isBTConnected) {
//         SerialBT.println(fromArduino);
//       }
//     }
//   }
// }

// // ====== Helper Function ======
// void sendToArduino(String cmd) {
//   Serial2.println(cmd);
// }



#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// ====== Pin Config ======
#define RXp2 16   // ESP32 RX2 <-- Arduino TX
#define TXp2 17   // ESP32 TX2 --> Arduino RX
#define BT_LED 15 // Status LED

// ====== Variables ======
bool isBTConnected = false;

// ====== Bluetooth Callback ======
void btCallback(esp_spp_cb_event_t event, esp_spp_cb_param_t *param) {
  if (event == ESP_SPP_SRV_OPEN_EVT) {
    isBTConnected = true;
    digitalWrite(BT_LED, HIGH);
    Serial.println("✅ Bluetooth Connected!");
  } else if (event == ESP_SPP_CLOSE_EVT) {
    isBTConnected = false;
    digitalWrite(BT_LED, LOW);
    Serial.println("Bluetooth Disconnected!");
  }
}

// ====== Setup ======
void setup() {
  pinMode(BT_LED, OUTPUT);
  digitalWrite(BT_LED, LOW);

  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXp2, TXp2);

  Serial.println("\n=== ESP32 Rover Link Started ✅ ===");

  if (!SerialBT.begin("ESP32_Rover", true)) {
    Serial.println("❌ Bluetooth initialization failed!");
  } else {
    Serial.println("✅ Bluetooth ready, name: ESP32_Rover");
  }

  SerialBT.register_callback(btCallback);
  delay(1000);
  Serial.println("You can control via Bluetooth now!");
}

// ====== Main Loop ======
void loop() {
  // --- 1️⃣ Bluetooth Commands to Arduino ---
  if (SerialBT.available()) {
    String btData = SerialBT.readStringUntil('\n');
    btData.trim();
    if (btData.length() > 0) {
      Serial.print("[BT CMD] "); Serial.println(btData);
      sendToArduino(btData);
    }
  }

  // --- 2️⃣ Serial Monitor Commands to Arduino ---
  if (Serial.available()) {
    String serialData = Serial.readStringUntil('\n');
    serialData.trim();
    if (serialData.length() > 0) {
      Serial.print("[Serial CMD] "); Serial.println(serialData);
      sendToArduino(serialData);
    }
  }

  // --- 3️⃣ Read Arduino Responses & Forward to Bluetooth ---
  if (Serial2.available()) {
    String fromArduino = Serial2.readStringUntil('\n');
    fromArduino.trim();
    if (fromArduino.length() > 0) {
      Serial.print("[Arduino] "); Serial.println(fromArduino);
      if (isBTConnected) {
        SerialBT.println(fromArduino);
      }
    }
  }
}

// ====== Send Command to Arduino ======
void sendToArduino(String cmd) {
  if (cmd.length() == 0) return;
  Serial2.println(cmd);
}

