// ============================================================================
// Arduino Voice Recognition & Bluetooth Motor Control System - OPTIMIZED
// ============================================================================
// Fast motor response with IMPROVED BB-8 Sound Effects
// ============================================================================

#include <AFMotor.h>
#include <SoftwareSerial.h>

// ============================================================================
// PIN DEFINITIONS
// ============================================================================
const int SOUND_SENSOR_PIN = A0;
const int SPEAKER_PIN = 9;
const int LD3320_RX = 2;
const int LD3320_TX = 3;
const int BT_RX = 10;
const int BT_TX = 11;

// ============================================================================
// CONFIGURATION CONSTANTS
// ============================================================================
const int SOUND_THRESHOLD = 500;
const int SOUND_READ_INTERVAL = 100;
const int RECOGNITION_TIMEOUT = 3000;
const int BAUD_RATE_LD3320 = 9600;
const int BAUD_RATE_HC05 = 9600;
const int BAUD_RATE_SERIAL = 9600;
const int RANDOM_SOUND_INTERVAL = 8000;

// ============================================================================
// GLOBAL VARIABLES
// ============================================================================
SoftwareSerial ld3320Serial(LD3320_RX, LD3320_TX);
SoftwareSerial BTSerial(BT_RX, BT_TX);

AF_DCMotor motor1(2);
AF_DCMotor motor2(1);

unsigned long lastSoundReadTime = 0;
unsigned long lastRandomSoundTime = 0;
int currentSoundLevel = 0;
String recognizedCommand = "";
char btCommand = 'S';
char lastCommand = 'S';

// Non-blocking sound state
unsigned long soundEndTime = 0;
bool soundPlaying = false;

// ============================================================================
// SETUP FUNCTION
// ============================================================================
void setup() {
  Serial.begin(BAUD_RATE_SERIAL);
  Serial.println("\n========================================");
  Serial.println("Voice + Bluetooth Motor Control System");
  Serial.println("BB-8 Sound Effects - Improved Version");
  Serial.println("========================================");

  ld3320Serial.begin(BAUD_RATE_LD3320);
  BTSerial.begin(BAUD_RATE_HC05);
  
  Serial.println("Bluetooth module initialized");
  BTSerial.println("System Ready - Fast Response Mode");

  pinMode(SPEAKER_PIN, OUTPUT);
  playBB8Startup();
  
  randomSeed(analogRead(A1));
}

// ============================================================================
// MAIN LOOP FUNCTION - OPTIMIZED FOR INSTANT MOTOR RESPONSE
// ============================================================================
void loop() {
  // CRITICAL: Stop any playing sound when new command arrives
  if (BTSerial.available() > 0) {
    btCommand = BTSerial.read();
    lastCommand = btCommand;
    
    // INSTANTLY execute motor command (no waiting)
    executeCommand(lastCommand);
    
    // Start sound in background (non-blocking)
    startSound_Listening();
    
    Serial.print("BT: ");
    Serial.println(btCommand);
  }

  // Check sound sensor
  if (millis() - lastSoundReadTime >= SOUND_READ_INTERVAL) {
    lastSoundReadTime = millis();
    readSoundLevel();

    if (currentSoundLevel > SOUND_THRESHOLD) {
      Serial.print("Sound: ");
      Serial.println(currentSoundLevel);
      startSound_Listening();
      listenForCommand();
    }
  }

  // Random sounds
  if (millis() - lastRandomSoundTime >= RANDOM_SOUND_INTERVAL) {
    lastRandomSoundTime = millis();
    playRandomBB8Sound();
  }

  // Stop sound when time expires
  if (soundPlaying && millis() >= soundEndTime) {
    noTone(SPEAKER_PIN);
    soundPlaying = false;
  }

  // Keep motors running
  executeCommand(lastCommand);

  delay(10);
}

// ============================================================================
// NON-BLOCKING SOUND FUNCTIONS
// ============================================================================

void startSound_Listening() {
  // Quick chirp - BB-8 acknowledging input
  quickSweep(800, 1200, 30);
  delay(20);
  quickSweep(1200, 1500, 25);
}

// ============================================================================
// SOUND SENSOR READING FUNCTION
// ============================================================================
void readSoundLevel() {
  currentSoundLevel = analogRead(SOUND_SENSOR_PIN);
}

// ============================================================================
// LISTEN FOR LD3320 COMMAND FUNCTION
// ============================================================================
void listenForCommand() {
  recognizedCommand = "";
  unsigned long listeningStartTime = millis();
  bool commandReceived = false;

  while (millis() - listeningStartTime < RECOGNITION_TIMEOUT) {
    // Keep checking Bluetooth even while listening
    if (BTSerial.available()) {
      btCommand = BTSerial.read();
      lastCommand = btCommand;
      executeCommand(lastCommand);
    }

    if (ld3320Serial.available()) {
      char receivedChar = ld3320Serial.read();

      if (receivedChar != '\n' && receivedChar != '\r') {
        recognizedCommand += receivedChar;
      }

      if (receivedChar == '\n' || receivedChar == '\r') {
        recognizedCommand.trim();
        if (recognizedCommand.length() > 0) {
          commandReceived = true;
          break;
        }
      }
    }
    delay(10);
  }

  if (commandReceived) {
    processVoiceCommand(recognizedCommand);
  } else {
    Serial.println("Timeout");
    playBB8Confused();
  }
}

// ============================================================================
// VOICE COMMAND PROCESSING FUNCTION
// ============================================================================
void processVoiceCommand(String command) {
  command.toUpperCase();
  Serial.print("Voice: ");
  Serial.println(command);

  if (command == "HELLO") {
    playBB8Happy();
  }
  else if (command == "FORWARD") {
    lastCommand = 'A';
    playBB8Excited();
  }
  else if (command == "BACK") {
    lastCommand = 'B';
    playBB8Acknowledge();
  }
  else if (command == "LEFT") {
    lastCommand = 'C';
    playBB8Processing();
  }
  else if (command == "RIGHT") {
    lastCommand = 'D';
    playBB8Processing();
  }
  else if (command == "STOP") {
    lastCommand = 'S';
    playBB8Relief();
  }
  else {
    Serial.println("Unknown");
    playBB8Confused();
  }
}

// ============================================================================
// MOTOR CONTROL EXECUTION FUNCTION
// ============================================================================
void executeCommand(char cmd) {
  switch (cmd) {
    case 'A':
    case 'a':
      forward();
      break;
    case 'B':
    case 'b':
      back();
      break;
    case 'C':
    case 'c':
      left();
      break;
    case 'D':
    case 'd':
      right();
      break;
    case 'S':
    case 's':
      Stop();
      break;
    default:
      Stop();
      break;
  }
}

// ============================================================================
// MOTOR CONTROL FUNCTIONS
// ============================================================================
void forward() {
  motor1.setSpeed(50);
  motor1.run(FORWARD);
  motor2.setSpeed(50);
  motor2.run(BACKWARD);
}

void back() {
  motor1.setSpeed(50);
  motor1.run(BACKWARD);
  motor2.setSpeed(50);
  motor2.run(FORWARD);
}

void left() {
  motor1.setSpeed(50);
  motor1.run(FORWARD);
  motor2.setSpeed(0);
  motor2.run(RELEASE);
}

void right() {
  motor1.setSpeed(0);
  motor1.run(RELEASE);
  motor2.setSpeed(50);
  motor2.run(BACKWARD);
}

void Stop() {
  motor1.setSpeed(0);
  motor1.run(RELEASE);
  motor2.setSpeed(0);
  motor2.run(RELEASE);
}

// ============================================================================
// IMPROVED BB-8 SOUND HELPER FUNCTIONS
// ============================================================================

// Quick frequency sweep for warbling effect
void quickSweep(int startFreq, int endFreq, int duration) {
  int steps = 10;
  int stepDelay = duration / steps;
  int freqStep = (endFreq - startFreq) / steps;
  
  for (int i = 0; i < steps; i++) {
    tone(SPEAKER_PIN, startFreq + (freqStep * i));
    delay(stepDelay);
  }
  noTone(SPEAKER_PIN);
}

// Warble effect - BB-8's signature wobble
void warble(int centerFreq, int wobbleAmount, int duration, int wobbleSpeed) {
  unsigned long startTime = millis();
  while (millis() - startTime < duration) {
    int freq = centerFreq + random(-wobbleAmount, wobbleAmount);
    tone(SPEAKER_PIN, freq);
    delay(wobbleSpeed);
  }
  noTone(SPEAKER_PIN);
}

// Short chirp with quick frequency change
void chirp(int freq1, int freq2, int duration) {
  tone(SPEAKER_PIN, freq1);
  delay(duration / 2);
  tone(SPEAKER_PIN, freq2);
  delay(duration / 2);
  noTone(SPEAKER_PIN);
}

// ============================================================================
// RANDOM BB-8 SOUND FUNCTION
// ============================================================================
void playRandomBB8Sound() {
  int randomSound = random(0, 6);
  
  Serial.println("Random BB-8 sound");
  
  switch (randomSound) {
    case 0:
      playBB8Curious();
      break;
    case 1:
      playBB8Question();
      break;
    case 2:
      playBB8Content();
      break;
    case 3:
      playBB8Whistle();
      break;
    case 4:
      playBB8Chirp();
      break;
    case 5:
      playBB8Wobble();
      break;
  }
}

// ============================================================================
// IMPROVED BB-8 SOUND EFFECT FUNCTIONS
// ============================================================================

void playBB8Startup() {
  // Startup: rising sweep with warble
  quickSweep(600, 1000, 80);
  delay(30);
  warble(1200, 50, 100, 15);
  delay(20);
  quickSweep(1000, 1400, 60);
}

void playBB8Happy() {
  // Happy: excited rising chirps with wobble
  chirp(900, 1400, 60);
  delay(40);
  warble(1500, 80, 90, 12);
  delay(30);
  chirp(1200, 1600, 70);
  delay(40);
  quickSweep(1400, 1800, 80);
}

void playBB8Excited() {
  // Excited: rapid warbles going up
  warble(1000, 60, 80, 10);
  delay(25);
  warble(1300, 70, 80, 10);
  delay(25);
  warble(1600, 80, 80, 10);
  delay(20);
  quickSweep(1400, 1900, 60);
}

void playBB8Processing() {
  // Processing: wobbling mid-tone
  warble(900, 40, 120, 18);
  delay(50);
  warble(850, 35, 100, 18);
  delay(50);
  warble(800, 30, 80, 18);
}

void playBB8Acknowledge() {
  // Acknowledgment: quick double chirp
  chirp(1000, 1300, 50);
  delay(40);
  chirp(1200, 1500, 50);
}

void playBB8Confused() {
  // Confused: descending warble with question
  warble(1200, 60, 100, 15);
  delay(40);
  quickSweep(1000, 700, 80);
  delay(30);
  warble(800, 40, 80, 20);
}

void playBB8Relief() {
  // Relief: descending smooth sweep
  quickSweep(1400, 1000, 100);
  delay(50);
  warble(900, 30, 120, 20);
}

void playBB8Curious() {
  // Curious: rising question tone
  warble(800, 40, 80, 15);
  delay(30);
  quickSweep(900, 1200, 70);
  delay(20);
  chirp(1100, 1300, 40);
}

void playBB8Question() {
  // Question: warble ending high
  warble(900, 50, 90, 15);
  delay(40);
  quickSweep(1000, 1400, 60);
}

void playBB8Content() {
  // Content: gentle wobble
  warble(1000, 30, 150, 25);
  delay(50);
  warble(950, 25, 100, 25);
}

void playBB8Whistle() {
  // Whistle: smooth sweep up and down
  quickSweep(800, 1600, 100);
  delay(20);
  quickSweep(1600, 1000, 80);
}

void playBB8Chirp() {
  // Quick chirp sequence
  chirp(1100, 1400, 40);
  delay(30);
  chirp(1000, 1300, 40);
  delay(30);
  chirp(1200, 1500, 40);
}

void playBB8Wobble() {
  // Extended wobble sound
  warble(1100, 70, 200, 12);
}

// ============================================================================
// END OF CODE
// ============================================================================
