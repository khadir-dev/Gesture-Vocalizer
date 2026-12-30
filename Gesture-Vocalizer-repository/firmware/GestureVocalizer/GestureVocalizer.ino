#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>
#include "Wire.h"

// ==================== MPU6050 ====================
const int MPU_ADDR = 0x68;
int16_t a_x, a_y, a_z;
int16_t gyro_x, gyro_y, gyro_z;
int16_t temperature;

// ==================== FLEX SENSOR PINS ====================
#define FLEX_1 A6  // Thumb
#define FLEX_2 A3  // Index
#define FLEX_3 A2  // Middle
#define FLEX_4 A1  // Ring
#define FLEX_5 A0  // Little

// ==================== 2-LANGUAGE SWITCH PINS ====================
#define LANG_SWITCH_1 3  // D3 - Switch 1 (connected to VCC)
#define LANG_SWITCH_2 5  // D4 - Switch 2 (connected to VCC)

// Language selection (1=English, 2=Hindi, 3=Tamil, 4=Telugu)
int currentLanguage = 1;  // Start with English

// Switch combination mapping with 2 switches (VCC connection):
// S1 S2 -> Language
// 0  0  -> English (default)
// 1  0  -> Hindi
// 0  1  -> Tamil
// 1  1  -> Telugu

// Flex Sensor Thresholds
#define FLEX_1_STRAIGHT 782
#define FLEX_1_BEND 782
#define FLEX_2_STRAIGHT 855
#define FLEX_2_BEND 855
#define FLEX_3_STRAIGHT 782
#define FLEX_3_BEND 782
#define FLEX_4_STRAIGHT 718
#define FLEX_4_BEND 718
#define FLEX_5_STRAIGHT 825
#define FLEX_5_BEND 825

// ==================== AUDIO TRACK MAPPING ====================
// Gesture track numbers (base tracks in English)
const int gestureTracks[] = {
  0,   // index 0 unused
  1,   // gesture 1: "stop"
  2,   // gesture 2: "how are you"
  0,   // gesture 3: (not used)
  4,   // gesture 4: "it hurts"
  5,   // gesture 5: "i love you"
  6,   // gesture 6: "super"
  7,   // gesture 7: "you are beautiful"
  8,   // gesture 8: "come back"
  9,   // gesture 9: "got it"
  10  // gesture 10: "I NEED WATER"
};

// Language announcement tracks
const int languageAnnouncements[] = {
  0,   // index 0 unused
  41,  // English: "English language selected"
  42,  // Hindi: "Hindi language selected"
  43,  // kanada: "kanada language selected"
  44   // Telugu: "Telugu language selected"
};

// Language track starting numbers
const int languageStartTracks[] = {
  0,   // index 0 unused
  1,   // English starts at track 1
  11,  // Hindi starts at track 16
  21,  // kanada starts at track 31
  31   // Telugu starts at track 46
};

// Track calculation function
int calculateActualTrack(int gestureNumber, int language) {
  int baseTrack = gestureTracks[gestureNumber];
  if (baseTrack == 0) return 0;  // Invalid gesture
  
  // Calculate: (language start track) + (base track - 1)
  return languageStartTracks[language] + (baseTrack - 1);
}

void waituntil(){
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 7*2, true);
  
  a_x = Wire.read()<<8 | Wire.read();
  a_y = Wire.read()<<8 | Wire.read();
  a_z = Wire.read()<<8 | Wire.read();
  temperature = Wire.read()<<8 | Wire.read();
  gyro_x = Wire.read()<<8 | Wire.read();
  gyro_y = Wire.read()<<8 | Wire.read();
  gyro_z = Wire.read()<<8 | Wire.read();
  
  // Print MPU6050 data
  Serial.print("aX = "); Serial.print(convert_int16_to_str(a_x));
  Serial.print(" | aY = "); Serial.print(convert_int16_to_str(a_y));
  Serial.print(" | aZ = "); Serial.print(convert_int16_to_str(a_z));
}

// ==================== DFPlayer Mini ====================
SoftwareSerial mySoftwareSerial(9, 10); // RX, TX
DFRobotDFPlayerMini myDFPlayer;

// ==================== GESTURE TRACKING ====================
unsigned long lastGestureTime = 0;
const unsigned long GESTURE_COOLDOWN = 3000;

// ==================== HELPER FUNCTIONS ====================
char tmp_str[7];
char* convert_int16_to_str(int16_t i) {
  sprintf(tmp_str, "%6d", i);
  return tmp_str;
}

// ==================== UPDATED LANGUAGE FUNCTIONS FOR VCC SWITCHES ====================
void initializeLanguageSwitches() {
  // Set both language switches as INPUT (NO pullup - using external resistor)
  pinMode(LANG_SWITCH_1, INPUT);
  pinMode(LANG_SWITCH_2, INPUT);
}

int readLanguageSelection() {
  // Read both switches (HIGH = connected to VCC, LOW = not connected)
  int sw1 = digitalRead(LANG_SWITCH_1);
  int sw2 = digitalRead(LANG_SWITCH_2);
  
  Serial.print(F("Switch States: D3="));
  Serial.print(sw1 == HIGH ? "1 (VCC)" : "0 (GND)");
  Serial.print(F(", D4="));
  Serial.print(sw2 == HIGH ? "1 (VCC)" : "0 (GND)");
  Serial.println();
  
  // Determine selected language based on switch combinations
  // With VCC connection: HIGH = Switch ON (connected to VCC)
  
  // Both switches OFF (connected to GND through resistor)
  if (sw1 == LOW && sw2 == LOW) {
    return 1;  // English
  }
  
  // Switch D3 ON only (connected to VCC)
  if (sw1 == HIGH && sw2 == LOW) {
    return 2;  // Hindi
  }
  
  // Switch D4 ON only (connected to VCC)
  if (sw1 == LOW && sw2 == HIGH) {
    return 3;  // Tamil
  }
  
  // Both switches ON (both connected to VCC)
  if (sw1 == HIGH && sw2 == HIGH) {
    return 4;  // Telugu
  }
  
  // Default to English
  return 1;
}

String getLanguageName(int langCode) {
  switch(langCode) {
    case 1: return "English";
    case 2: return "Hindi";
    case 3: return "Tamil";
    case 4: return "Telugu";
    default: return "Unknown";
  }
}

void announceLanguage(int language) {
  String langName = getLanguageName(language);
  Serial.print(F("Selected Language: "));
  Serial.println(langName);
  
  int announcementTrack = languageAnnouncements[language];
  Serial.print(F("Playing announcement track: "));
  Serial.println(announcementTrack);
  
  myDFPlayer.play(announcementTrack);
  delay(2000);  // Wait for announcement to finish
}

// ==================== AUDIO PLAY FUNCTIONS ====================
void playGesture(int gestureNumber, String gestureName) {
  // Get actual track number
  int actualTrack = calculateActualTrack(gestureNumber, currentLanguage);
  
  // Ensure we don't play if gestureNumber is invalid
  if (actualTrack == 0) {
    Serial.print(F("ERROR: Invalid gesture number: "));
    Serial.println(gestureNumber);
    return;
  }
  
  myDFPlayer.stop();
  delay(200);
  myDFPlayer.play(actualTrack);
  
  lastGestureTime = millis();
  
  Serial.print(F(">>> GESTURE DETECTED: "));
  Serial.print(gestureName);
  Serial.print(F(" | Language: "));
  Serial.print(getLanguageName(currentLanguage));
  Serial.print(F(" | Gesture Base: "));
  Serial.print(gestureTracks[gestureNumber]);
  Serial.print(F(" | Language Start: "));
  Serial.print(languageStartTracks[currentLanguage]);
  Serial.print(F(" | Playing track "));
  Serial.println(actualTrack);
  Serial.println(F("--------------------------------"));
}

void setup() {
  Serial.begin(9600);
  mySoftwareSerial.begin(9600);
  
  // Initialize MPU6050
  Wire.begin();
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
  
  // Initialize language switches (UPDATED for VCC connection)
  initializeLanguageSwitches();
  
  Serial.println(F("Initializing DFPlayer..."));
  
  if (!myDFPlayer.begin(mySoftwareSerial)) {
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1. Check DFPlayer Mini connections"));
    Serial.println(F("2. Insert SD card"));
    Serial.println(F("3. Check audio file naming (001.mp3, 002.mp3, etc.)"));
    while(true);
  }
  
  Serial.println(F("DFPlayer Mini online!"));
  myDFPlayer.volume(50);  // Start with lower volume
  
  // ==================== LANGUAGE SELECTION ====================
  Serial.println(F("\n========================================"));
  Serial.println(F("        GESTURE VOCALIZER SYSTEM"));
  Serial.println(F("========================================"));
  Serial.println(F("Language Selection Guide:"));
  Serial.println(F("Use 2 slide switches on D3 and D4:"));
  Serial.println(F("D3  D4  -> Language"));
  Serial.println(F("0   0   -> English (Default)"));
  Serial.println(F("1   0   -> Hindi"));
  Serial.println(F("0   1   -> Tamil"));
  Serial.println(F("1   1   -> Telugu"));
  Serial.println(F("Note: 1 = Connected to VCC, 0 = Connected to GND"));
  Serial.println(F("========================================"));
  Serial.println(F("Current switch states:"));
  
  // Display initial switch states
  Serial.print(F("D3:"));
  Serial.print(digitalRead(LANG_SWITCH_1) == HIGH ? "1 (VCC)  " : "0 (GND) ");
  Serial.print(F(" D4:"));
  Serial.print(digitalRead(LANG_SWITCH_2) == HIGH ? "1 (VCC)" : "0 (GND)");
  Serial.println();
  
  Serial.println(F("Waiting for language selection..."));
  
  // Wait for user to select language
  delay(1000);  // Give time to set switches
  
  // Read language selection
  currentLanguage = readLanguageSelection();
  
  // Announce selected language
  announceLanguage(currentLanguage);
  
  // Increase volume after language selection
  myDFPlayer.volume(50);
  
  // Initialize flex sensor pins
  pinMode(FLEX_1, INPUT);
  pinMode(FLEX_2, INPUT);
  pinMode(FLEX_3, INPUT);
  pinMode(FLEX_4, INPUT);
  pinMode(FLEX_5, INPUT);
  
  // Display audio track information
  Serial.println(F("\n========================================"));
  Serial.println(F("AUDIO TRACK INFORMATION:"));
  Serial.println(F("English  : Tracks 001-015"));
  Serial.println(F("Hindi    : Tracks 016-030"));
  Serial.println(F("Tamil    : Tracks 031-045"));
  Serial.println(F("Telugu   : Tracks 046-060"));
  Serial.println(F("Announce : Tracks 101-104"));
  Serial.println(F("========================================"));
  
  Serial.println(F("\nGesture Vocalizer System Ready!"));
  Serial.println(F("=== Testing Gestures ==="));
  delay(1000);
}

void loop() {
  // ==================== READ MPU6050 ====================
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 7*2, true);
  
  a_x = Wire.read()<<8 | Wire.read();
  a_y = Wire.read()<<8 | Wire.read();
  a_z = Wire.read()<<8 | Wire.read();
  temperature = Wire.read()<<8 | Wire.read();
  gyro_x = Wire.read()<<8 | Wire.read();
  gyro_y = Wire.read()<<8 | Wire.read();
  gyro_z = Wire.read()<<8 | Wire.read();
  
  // Print MPU6050 data
  Serial.print("aX = "); Serial.print(convert_int16_to_str(a_x));
  Serial.print(" | aY = "); Serial.print(convert_int16_to_str(a_y));
  Serial.print(" | aZ = "); Serial.print(convert_int16_to_str(a_z));
  Serial.print(" | tmp = "); Serial.print(temperature/340.00+36.53);
  Serial.print(" | gX = "); Serial.print(convert_int16_to_str(gyro_x));
  Serial.print(" | gY = "); Serial.print(convert_int16_to_str(gyro_y));
  Serial.print(" | gZ = "); Serial.print(convert_int16_to_str(gyro_z));
  Serial.println();
  
  // ==================== READ FLEX SENSORS ====================
  int flex1Value = analogRead(FLEX_1); // Thumb
  int flex2Value = analogRead(FLEX_2); // Index
  int flex3Value = analogRead(FLEX_3); // Middle
  int flex4Value = analogRead(FLEX_4); // Ring
  int flex5Value = analogRead(FLEX_5); // Little
  
  // SIMPLIFIED LOGIC: Use only one state (bent) and assume opposite is straight
  bool thumbBent = flex1Value >= FLEX_1_BEND;
  bool indexBent = flex2Value >= FLEX_2_BEND;
  bool middleBent = flex3Value >= FLEX_3_BEND;
  bool ringBent = flex4Value >= FLEX_4_BEND;
  bool littleBent = flex5Value >= FLEX_5_BEND;
  
  // If not bent, then it's straight
  bool thumbStraight = !thumbBent;
  bool indexStraight = !indexBent;
  bool middleStraight = !middleBent;
  bool ringStraight = !ringBent;
  bool littleStraight = !littleBent;

  // Check for gestures (only if cooldown period has passed)
  if (millis() - lastGestureTime > GESTURE_COOLDOWN) {
    
    if (thumbStraight && indexStraight && middleStraight && ringStraight && littleStraight && a_y<0)
      {
        delay(2000);
        waituntil();
 
        if (thumbStraight && indexStraight && middleStraight && ringStraight && littleStraight && a_y>0)
          playGesture(11, "bye");
      }
    
    // GESTURE 2: POINT (Only index finger straight, others bent)
    else if (thumbStraight && indexStraight && middleStraight && ringStraight && littleStraight && a_y>10000&&a_x<8000&&a_x>0) {
      playGesture(15, "hello");
    }
    
    // GESTURE 3: THUMBS UP (Only thumb straight, others bent)
    else if (thumbStraight && indexStraight && middleStraight && ringStraight && littleStraight  && a_x<0 &&a_y>11000&& a_z>3000) {
      playGesture(12, "hungry");
    }
    
    // GESTURE 4: PEACE SIGN (Index and middle straight, others bent)
    else if (thumbStraight && indexStraight && middleStraight && ringStraight && littleStraight && a_z<-10000) {
      playGesture(13, "thank you");
    }
    
    // GESTURE 5: ROCK SIGN (Index and little straight, others bent)
    else if (thumbStraight && indexStraight && middleStraight && ringStraight && littleStraight && a_y<14000&&a_z>-9000&&a_z<-1000) {
      playGesture(14, "i will slap you");
    }
    
    // GESTURE 6: OK SIGN (Thumb and index straight, others bent)
    else if (thumbBent && indexStraight && middleBent && ringBent && littleBent  &&a_z<0) {
      playGesture(13, "I WANT TO TELL SOMETHING");
    }
    
    // GESTURE 7: CALL ME (Thumb and little straight, others bent)
    else if (thumbStraight && indexBent && middleBent && ringBent && littleBent  && a_y>0) {
      playGesture(10, "I NEED WATER");
    }
    
    // GESTURE 8: THREE FINGERS (Thumb, index, middle straight)
    else if (thumbBent && indexBent && middleBent && ringBent && littleBent) {
      playGesture(1, "stop");
    }
    
    else if (indexBent && thumbBent && middleStraight && ringStraight && littleStraight) {
      playGesture(6, "super");
    }
    
    else if (indexStraight && thumbBent && middleBent && ringBent && littleBent&&a_x<5000) {
      Serial.print(F(""));
      delay(2000);
      waituntil();
 
      if (thumbStraight && indexStraight && middleStraight && ringStraight && littleStraight && a_z<-5000){
        Serial.print(F(""));
        playGesture(7, "you are beautiful");
      }
    }

    else if (indexStraight && thumbBent && middleBent && ringBent && littleStraight) {
      playGesture(5, "i love you");
    }

    else if (indexBent && thumbStraight && middleBent && ringBent&& littleBent&&a_x<5000&&a_z<0) {
      playGesture(2, "how are you");
    }
    
    else if (indexStraight && thumbStraight && middleBent && ringBent && littleBent&&a_y<0) {
      Serial.print(F(""));
      delay(2000);
      waituntil();
 
      if (indexStraight && thumbStraight && middleBent && ringBent && littleBent&&a_y>0){
        Serial.print(F(""));
        playGesture(9, "got it");
      }
    }
    
    else if (thumbBent && indexStraight && middleStraight && ringStraight && littleStraight && a_z<0)
    {
      delay(2000);
      waituntil();
 
      if (thumbBent && indexStraight && middleStraight && ringStraight && littleStraight && a_z>10000)
        playGesture(8, "come back");
    }
    
    else if (thumbBent && indexBent && middleBent && ringBent && littleBent && a_y>10000&&a_x<8000&&a_x>0) {
      playGesture(4, "it hurts");
    }
    
    // OPEN HAND - No audio (all straight) - WITH MPU6050 CHECK
    else if (thumbStraight && indexStraight && middleStraight && ringStraight && littleStraight) {
      // Do nothing - no audio for open hand
      Serial.println(F("OPEN HAND - No audio (hand is still)"));
    }
    
    // DEBUG: Show why no gesture detected
    else {
      Serial.println(F("No gesture matched - Check finger states above"));
    }
  }
  
  // Print flex sensor values and states for debugging
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 1000) {
    lastPrint = millis();
    Serial.print(F("Flex Raw: "));
    Serial.print(flex1Value);
    Serial.print("|");
    Serial.print(flex2Value);
    Serial.print("|");
    Serial.print(flex3Value);
    Serial.print("|");
    Serial.print(flex4Value);
    Serial.print("|");
    Serial.print(flex5Value);
    
    Serial.print(F("  Bent: T:"));
    Serial.print(thumbBent ? "YES" : "NO ");
    Serial.print(" I:");
    Serial.print(indexBent ? "YES" : "NO ");
    Serial.print(" M:");
    Serial.print(middleBent ? "YES" : "NO ");
    Serial.print(" R:");
    Serial.print(ringBent ? "YES" : "NO ");
    Serial.print(" L:");
    Serial.print(littleBent ? "YES" : "NO ");
    
    // Display current language and switch states (UPDATED for VCC)
    Serial.print(F(" | Lang: "));
    Serial.print(getLanguageName(currentLanguage));
    Serial.print(F(" ("));
    Serial.print(currentLanguage);
    Serial.print(F(") | Switches D3:"));
    Serial.print(digitalRead(LANG_SWITCH_1) == HIGH ? "1" : "0");
    Serial.print(F(" D4:"));
    Serial.print(digitalRead(LANG_SWITCH_2) == HIGH ? "1" : "0");
    Serial.println();
  }
  
  delay(1000);
}