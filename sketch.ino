#include <IRremote.hpp>
#include <WiFi.h>
#include <WebServer.h>

// ---------------- PIN CONFIGURATION ----------------
#define IR_RECEIVE_PIN 15

#define TV_LED 18
#define AC_LED 19
#define FAN_LED 21

// ---------------- WIFI CONFIGURATION ----------------
const char* ssid = "Wokwi-GUEST";
const char* password = "";

WebServer server(80);

// ---------------- DEVICE STATUS ----------------
bool tvState = false;
bool acState = false;
bool fanState = false;

// ---------------- LED BLINK FUNCTION ----------------
void blinkLED(int pin) {
  for (int i = 0; i < 3; i++) {
    digitalWrite(pin, HIGH);
    delay(200);

    digitalWrite(pin, LOW);
    delay(200);
  }

  // Keep LED ON after blinking
  digitalWrite(pin, HIGH);
}

// ---------------- DEVICE CONTROL ----------------
void controlDevice(String device, bool state) {

  int ledPin;
  bool* deviceState;

  if (device == "TV") {
    ledPin = TV_LED;
    deviceState = &tvState;
  }
  else if (device == "AC") {
    ledPin = AC_LED;
    deviceState = &acState;
  }
  else {
    ledPin = FAN_LED;
    deviceState = &fanState;
  }

  if (state) {
    blinkLED(ledPin);
    *deviceState = true;
    Serial.println(device + " ON");
  }
  else {
    digitalWrite(ledPin, LOW);
    *deviceState = false;
    Serial.println(device + " OFF");
  }
}

// ---------------- WEBPAGE ----------------
void handleRoot() {

  String webpage = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <title>IoT IR Remote Controller</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">

    <style>
      body {
        font-family: Arial;
        text-align: center;
        background: #eeeeee;
      }

      h2 {
        color: #222;
      }

      .device {
        background: white;
        padding: 15px;
        margin: 15px;
        border-radius: 10px;
      }

      button {
        padding: 12px 22px;
        margin: 8px;
        border: none;
        border-radius: 6px;
        color: white;
        font-size: 16px;
        cursor: pointer;
      }

      .on {
        background: green;
      }

      .off {
        background: red;
      }
    </style>
  </head>

  <body>

    <h2>IoT Based IR Remote Controller</h2>

    <div class="device">
      <h3>Television</h3>
      <button class="on" onclick="control('/tv/on')">TV ON</button>
      <button class="off" onclick="control('/tv/off')">TV OFF</button>
    </div>

    <div class="device">
      <h3>Air Conditioner</h3>
      <button class="on" onclick="control('/ac/on')">AC ON</button>
      <button class="off" onclick="control('/ac/off')">AC OFF</button>
    </div>

    <div class="device">
      <h3>Fan</h3>
      <button class="on" onclick="control('/fan/on')">FAN ON</button>
      <button class="off" onclick="control('/fan/off')">FAN OFF</button>
    </div>

    <script>
      function control(url) {
        fetch(url);
      }
    </script>

  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", webpage);
}

// ---------------- WEB SERVER ROUTES ----------------
void setupWebServer() {

  server.on("/", handleRoot);

  server.on("/tv/on", []() {
    controlDevice("TV", true);
    server.send(200, "text/plain", "TV ON");
  });

  server.on("/tv/off", []() {
    controlDevice("TV", false);
    server.send(200, "text/plain", "TV OFF");
  });

  server.on("/ac/on", []() {
    controlDevice("AC", true);
    server.send(200, "text/plain", "AC ON");
  });

  server.on("/ac/off", []() {
    controlDevice("AC", false);
    server.send(200, "text/plain", "AC OFF");
  });

  server.on("/fan/on", []() {
    controlDevice("FAN", true);
    server.send(200, "text/plain", "FAN ON");
  });

  server.on("/fan/off", []() {
    controlDevice("FAN", false);
    server.send(200, "text/plain", "FAN OFF");
  });

  server.begin();

  Serial.println("HTTP Web Server Started!");
}

// ---------------- SETUP ----------------
void setup() {

  Serial.begin(115200);

  pinMode(TV_LED, OUTPUT);
  pinMode(AC_LED, OUTPUT);
  pinMode(FAN_LED, OUTPUT);

  digitalWrite(TV_LED, LOW);
  digitalWrite(AC_LED, LOW);
  digitalWrite(FAN_LED, LOW);

  IrReceiver.begin(IR_RECEIVE_PIN, DISABLE_LED_FEEDBACK);

  Serial.println();
  Serial.println("================================");
  Serial.println(" IoT IR REMOTE CONTROL SYSTEM");
  Serial.println("================================");

  // WiFi connection
  WiFi.begin(ssid, password, 6);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  setupWebServer();

  Serial.println("IR Remote Control Ready!");
  Serial.println("Waiting for IR Commands...");
}

// ---------------- MAIN LOOP ----------------
void loop() {

  server.handleClient();

  if (IrReceiver.decode()) {

    int command = IrReceiver.decodedIRData.command;

    Serial.println();
    Serial.println("========== IR RECEIVED ==========");

    Serial.print("Protocol: ");
    Serial.println(getProtocolString(IrReceiver.decodedIRData.protocol));

    Serial.print("Command (Decimal): ");
    Serial.println(command);

    Serial.print("Command (HEX): ");
    Serial.println(command, HEX);

    Serial.print("Address: ");
    Serial.println(IrReceiver.decodedIRData.address);

    Serial.println("--------------------------------");

    switch (command) {

      case 104:
        controlDevice("TV", true);
        break;

      case 48:
        controlDevice("TV", false);
        break;

      case 122:
        controlDevice("AC", true);
        break;

      case 16:
        controlDevice("AC", false);
        break;

      case 56:
        controlDevice("FAN", true);
        break;

      case 90:
        controlDevice("FAN", false);
        break;

      default:
        Serial.println("Unknown IR Command");
        break;
    }

    IrReceiver.resume();
  }
}
