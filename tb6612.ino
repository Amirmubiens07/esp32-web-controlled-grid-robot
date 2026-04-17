#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>
// === SERVO CONFIGURATION ===
Servo gripperServo;
const int SERVO_PIN = 23;
int currentServoAngle = 90;
const int SERVO_OPEN_ANGLE = 0;
const int SERVO_CLOSE_ANGLE = 90;
// ACCESS POINT CONFIGURATION
const char* ssid = "Brrrrr";
const char* password = "12345678";
// TB6612FNG Pin Configuration
const int PWMA = 26;
const int AIN1 = 13;
const int AIN2 = 14;
const int PWMB = 25;
const int BIN1 = 12;
const int BIN2 = 27;
#define St 32
// Robot Position & Orientation (Grid-based)
int robotX = 4;
int robotY = 4;
int robotOrientation = 0;
String lastDirection = "stop";
// Finish system - top-left (0,0)
int finishX = 0;
int finishY = 0;
bool finishReached = false;
// Obstacle Map
const bool OBSTACLE_MAP[5][5] = {
  {false, false, false, false, false},
  {false, false, true,  false, false},
  {true,  false, false, true,  false},
  {false, false, false, false, false},
  {false, false, false, false, false}
};
// Movement timing
enum MovementState { IDLE, MOVING, TURNING_LEFT, TURNING_RIGHT };
MovementState currentState = IDLE;
unsigned long movementStartTime = 0;
const unsigned long FORWARD_DURATION = 1000;
const unsigned long TURN_LEFT_DURATION = 700;
const unsigned long TURN_RIGHT_DURATION = 550;
WebServer server(80);
// OLED Display Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
// OLED Display Variables
bool initialStartup = true;
unsigned long startupTime = 0;
String temporaryMessage = "";
unsigned long temporaryMessageTime = 0;
const unsigned long STARTUP_DURATION = 5000;
const unsigned long TEMPORARY_MESSAGE_DURATION = 2500;
bool oledConnected = false;
#include "Logo.h"
#include "WebPage.h"
void setup() {
  Serial.begin(115200);
  pinMode(St, OUTPUT);
  digitalWrite(St, HIGH);
  delay(1000);
  Serial.println("\n\n╔════════════════════════════════════════════════════════╗");
  Serial.println("║   ESP32 ROBOT - DEBUG MODE ENABLED                   ║");
  Serial.println("╚════════════════════════════════════════════════════════╝\n");
  setupMotors();
  setupWiFiAP();
  setupWebServer();
  server.begin();
  Serial.println("✓ Web server started on port 80");
  Serial.println("✓ Access Point ready: http://192.168.4.1");
  Serial.println("\n[DEBUG] Waiting for connections...\n");
  setupOLED();
  gripperServo.setPeriodHertz(50);
  gripperServo.attach(SERVO_PIN, 500, 2400);
  gripperServo.write(currentServoAngle);
  Serial.println("✓ Gripper servo initialized");
}
void setupOLED() {
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
      Serial.println("✗ OLED not connected");
      oledConnected = false;
      return;
    }
  }
  display.clearDisplay();
  display.ssd1306_command(SSD1306_SETCONTRAST);
  display.ssd1306_command(0xCF);
  display.drawBitmap(0, 0, epd_bitmap_logokidorobot__2_, 128, 64, SSD1306_WHITE);
  display.display();
  oledConnected = true;
  Serial.println("✓ OLED Display initialized");
  initialStartup = true;
  startupTime = millis();
}
void updateOLED() {
  if (!oledConnected) return;
  display.clearDisplay();
  if (initialStartup && millis() - startupTime < STARTUP_DURATION) {
    display.drawBitmap(0, 0, epd_bitmap_logokidorobot__2_, 128, 64, SSD1306_WHITE);
  } 
  else if (!temporaryMessage.isEmpty() && millis() - temporaryMessageTime < TEMPORARY_MESSAGE_DURATION) {
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(5, 25);
    display.print(temporaryMessage);
  } 
  else {
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(45, 25);
    display.print("READY");
    display.setCursor(35, 45);
    display.print("KIDOROBOT");
  }
  display.display();
}
void setupWiFiAP() {
  Serial.print("[WiFi] Creating AP: ");
  Serial.println(ssid);
  boolean result = WiFi.softAP(ssid, password);
  if(result) {
    Serial.println("✓ WiFi AP created");
    Serial.print("✓ IP Address: ");
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println("✗ WiFi AP creation FAILED!");
  }
}
void loop() {
  server.handleClient();
  updateOLED();
  static unsigned long lastUpdate = 0;
  if(millis() - lastUpdate > 5000) {
    int clients = WiFi.softAPgetStationNum();
    Serial.print("[INFO] Connected clients: ");
    Serial.println(clients);
    lastUpdate = millis();
  }
  if (currentState != IDLE) {
    unsigned long currentTime = millis();
    unsigned long duration = FORWARD_DURATION;
    if (currentState == TURNING_LEFT) duration = TURN_LEFT_DURATION;
    else if (currentState == TURNING_RIGHT) duration = TURN_RIGHT_DURATION;  
    if (currentTime - movementStartTime >= duration) {
      stopMotors();
      currentState = IDLE;
      Serial.println("[MOTOR] Movement completed, motors stopped");
      if (isObstacle(robotX, robotY)) {
        Serial.println("[WARNING] Obstacle detected! Resetting...");
        resetToStartPosition();
      }
    }
  }
}
void setupMotors() {
  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMB, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  stopMotors();
  Serial.println("✓ Motor pins configured");
}
bool isObstacle(int x, int y) {
  if (x >= 0 && x < 5 && y >= 0 && y < 5) return OBSTACLE_MAP[y][x];
  return false;
}
void resetToStartPosition() {
  robotX = 4;
  robotY = 4;
  robotOrientation = 0;
  finishReached = false;
  stopMotors();
  currentState = IDLE;
  initialStartup = true;
  startupTime = millis();
  temporaryMessage = "";
  Serial.println("[RESET] Robot reset to start position (4,4)");
}
void setupWebServer() {
  server.on("/", handleRoot);
  server.on("/forward", handleForward);
  server.on("/backward", handleBackward);
  server.on("/left", handleLeft);
  server.on("/right", handleRight);
  server.on("/stop", handleStop);
  server.on("/position", handlePosition);
  server.on("/finish-reached", handleFinishReached);
  server.on("/reset", handleReset);
  server.on("/emergency-stop", handleEmergencyStop);
  server.on("/servo/open", handleServoOpen);
  server.on("/servo/close", handleServoClose);
  server.onNotFound(handleNotFound);
  Serial.println("✓ Web server routes registered");
}
void handleRoot() {
  Serial.println("[HTTP] GET / - Sending main page");
  server.send_P(200, "text/html", WEBSITE);
}
void handleForward() {
  Serial.println("[HTTP] GET /forward");
  if (finishReached) {
    Serial.println("[BLOCKED] Finish already reached");
    server.send(200, "text/plain", "BLOCKED");
    return;
  }
  int speed = getSpeedParameter();
  Serial.print("[MOTOR] Moving FORWARD, speed=");
  Serial.println(speed);
  moveForward(speed);
  lastDirection = "forward";
  currentState = MOVING;
  movementStartTime = millis();
  switch(robotOrientation) {
    case 0: if (robotY > 0) robotY--; break;
    case 1: if (robotX < 4) robotX++; break;
    case 2: if (robotY < 4) robotY++; break;
    case 3: if (robotX > 0) robotX--; break;
  }
  if (robotX == finishX && robotY == finishY) {
    finishReached = true;
    Serial.println("[FINISH] Finish line reached!");
  }
  Serial.print("[POSITION] Robot at (");
  Serial.print(robotX);
  Serial.print(",");
  Serial.print(robotY);
  Serial.println(")");
  server.send(200, "text/plain", "OK");
  temporaryMessage = "MAJU";
  temporaryMessageTime = millis();
  initialStartup = false;
}
void handleBackward() {
  Serial.println("[HTTP] GET /backward");
  if (finishReached) {
    Serial.println("[BLOCKED] Finish already reached");
    server.send(200, "text/plain", "BLOCKED");
    return;
  }
  int speed = getSpeedParameter();
  Serial.print("[MOTOR] Moving BACKWARD, speed=");
  Serial.println(speed);
  moveBackward(speed);
  lastDirection = "backward";
  currentState = MOVING;
  movementStartTime = millis();
  switch(robotOrientation) {
    case 0: if (robotY < 4) robotY++; break;
    case 1: if (robotX > 0) robotX--; break;
    case 2: if (robotY > 0) robotY--; break;
    case 3: if (robotX < 4) robotX++; break;
  }
  if (robotX == finishX && robotY == finishY) {
    finishReached = true;
    Serial.println("[FINISH] Finish line reached!");
  }
  Serial.print("[POSITION] Robot at (");
  Serial.print(robotX);
  Serial.print(",");
  Serial.print(robotY);
  Serial.println(")");
  server.send(200, "text/plain", "OK");
  temporaryMessage = "MUNDUR";
  temporaryMessageTime = millis();
  initialStartup = false;
}
void handleLeft() {
  Serial.println("[HTTP] GET /left");
  int speed = getSpeedParameter();
  Serial.print("[MOTOR] Turning LEFT, speed=");
  Serial.println(speed);
  turnLeft(speed);
  lastDirection = "left";
  currentState = TURNING_LEFT;
  movementStartTime = millis();
  robotOrientation = (robotOrientation + 3) % 4;
  Serial.print("[ORIENTATION] Now facing: ");
  Serial.println(robotOrientation);
  server.send(200, "text/plain", "OK");
  temporaryMessage = "KIRI";
  temporaryMessageTime = millis();
  initialStartup = false;
}
void handleRight() {
  Serial.println("[HTTP] GET /right");
  int speed = getSpeedParameter();
  Serial.print("[MOTOR] Turning RIGHT, speed=");
  Serial.println(speed);
  turnRight(speed);
  lastDirection = "right";
  currentState = TURNING_RIGHT;
  movementStartTime = millis();
  robotOrientation = (robotOrientation + 1) % 4;
  Serial.print("[ORIENTATION] Now facing: ");
  Serial.println(robotOrientation);
  server.send(200, "text/plain", "OK");
  temporaryMessage = "KANAN";
  temporaryMessageTime = millis();
  initialStartup = false;
}
void handleStop() {
  Serial.println("[HTTP] GET /stop");
  stopMotors();
  currentState = IDLE;
  lastDirection = "stop";
  temporaryMessage = "";
  Serial.println("[MOTOR] Motors STOPPED");
  server.send(200, "text/plain", "OK");
}
void handleEmergencyStop() {
  Serial.println("[HTTP] GET /emergency-stop");
  Serial.println("[EMERGENCY] EMERGENCY STOP ACTIVATED!");
  stopMotors();
  currentState = IDLE;
  lastDirection = "emergency_stop";
  temporaryMessage = "";
  server.send(200, "text/plain", "EMERGENCY_STOP");
}
void handleServoOpen() {
  Serial.println("[HTTP] GET /servo/open");
  gripperServo.write(SERVO_OPEN_ANGLE);
  currentServoAngle = SERVO_OPEN_ANGLE;
  Serial.print("[SERVO] OPEN (");
  Serial.print(SERVO_OPEN_ANGLE);
  Serial.println("°)");
  server.send(200, "text/plain", "OPEN");
}
void handleServoClose() {
  Serial.println("[HTTP] GET /servo/close");
  gripperServo.write(SERVO_CLOSE_ANGLE);
  currentServoAngle = SERVO_CLOSE_ANGLE;
  Serial.print("[SERVO] CLOSE (");
  Serial.print(SERVO_CLOSE_ANGLE);
  Serial.println("°)");
  server.send(200, "text/plain", "CLOSE");
}
void handlePosition() {
  Serial.println("[HTTP] GET /position");
  String json = "{\"x\":" + String(robotX) + ",\"y\":" + String(robotY) +
                ",\"orientation\":" + String(robotOrientation) +
                ",\"direction\":\"" + lastDirection + "\"" +
                ",\"finishReached\":" + String(finishReached ? "true" : "false") +
                ",\"obstacle\":" + String(isObstacle(robotX, robotY) ? "true" : "false") + "}";
  Serial.print("[POSITION] Sending: ");
  Serial.println(json);
  server.send(200, "application/json", json);
}
void handleFinishReached() {
  Serial.println("[HTTP] GET /finish-reached");
  finishReached = true;
  Serial.println("[FINISH] Finish acknowledged from web");
  server.send(200, "text/plain", "Finish acknowledged");
}
void handleReset() {
  Serial.println("[HTTP] GET /reset");
  robotX = 4;
  robotY = 4;
  robotOrientation = 0;
  finishReached = false;
  stopMotors();
  currentState = IDLE;
  initialStartup = true;
  startupTime = millis();
  temporaryMessage = "";
  Serial.println("[RESET] System reset to defaults");
  server.send(200, "text/plain", "Reset OK");
}
void handleNotFound() {
  String uri = server.uri();
  Serial.print("[HTTP] 404 Not Found: ");
  Serial.println(uri);
  server.send(404, "text/plain", "404: Not Found");
}
int getSpeedParameter() {
  if (server.hasArg("speed")) {
    int speed = server.arg("speed").toInt();
    return constrain(speed, 0, 255);
  }
  return 255;
}
void moveForward(int speed) {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  analogWrite(PWMA, speed);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
  analogWrite(PWMB, speed);
}
void moveBackward(int speed) {
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, speed);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMB, speed);
}
void turnLeft(int speed) {
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, speed / 2);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMB, speed);
}
void turnRight(int speed) {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  analogWrite(PWMA, speed);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
  analogWrite(PWMB, speed / 2);
}
void stopMotors() {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, 0);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMB, 0);
}
