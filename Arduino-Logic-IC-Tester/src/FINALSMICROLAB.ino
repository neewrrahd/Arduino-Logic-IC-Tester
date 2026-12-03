#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Gate pins (used for both regular gates and NOT gates)
const int GATE1_A = 2;    // Input A1 / NOT1_IN
const int GATE1_B = 3;    // Input B1
const int GATE1_Y = 4;    // Output Y1 / NOT1_OUT

const int GATE2_A = 5;    // Input A2 / NOT2_IN
const int GATE2_B = 6;    // Input B2
const int GATE2_Y = 7;    // Output Y2 / NOT2_OUT

const int GATE3_A = 8;    // Input A3 / NOT3_IN
const int GATE3_B = 9;    // Input B3
const int GATE3_Y = 10;   // Output Y3 / NOT3_OUT

const int GATE4_A = 11;   // Input A4 / NOT4_IN
const int GATE4_B = 12;   // Input B4
const int GATE4_Y = 13;   // Output Y4 / NOT4_OUT

// Additional NOT Gate pins (using analog pins)
const int NOT5_IN = A2;   // Input 5
const int NOT5_OUT = A3;  // Output 5

// Control pins
const int TEST_BUTTON = A0;
const int RESET_BUTTON = A1;

// Timing constants
const int TEST_DELAY = 100;     // Delay between pin state changes
const int RESULT_DELAY = 2000;  // Delay to show results
const int DEBOUNCE_DELAY = 200; // Button debounce delay
const int PROGRESS_DELAY = 500; // Delay to show progress

// Button state variables
int lastButtonState = HIGH;
int buttonState = HIGH;
int lastResetState = HIGH;
int resetState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long lastResetDebounceTime = 0;
bool isTesting = false;

// IC type detection
int icType = 0;  // 0: unknown, 1: 7408 (AND), 2: 7432 (OR), 3: 7400 (NAND), 4: 7404 (NOT)

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  
  // Initialize Gate 1 pins
  pinMode(GATE1_A, OUTPUT);
  pinMode(GATE1_B, OUTPUT);
  pinMode(GATE1_Y, INPUT);
  
  // Initialize Gate 2 pins
  pinMode(GATE2_A, OUTPUT);
  pinMode(GATE2_B, OUTPUT);
  pinMode(GATE2_Y, INPUT);
  
  // Initialize Gate 3 pins
  pinMode(GATE3_A, OUTPUT);
  pinMode(GATE3_B, OUTPUT);
  pinMode(GATE3_Y, INPUT);
  
  // Initialize Gate 4 pins
  pinMode(GATE4_A, OUTPUT);
  pinMode(GATE4_B, OUTPUT);
  pinMode(GATE4_Y, INPUT);
  
  // Initialize additional NOT Gate pins
  pinMode(NOT5_IN, OUTPUT);
  pinMode(NOT5_OUT, INPUT);
  
  // Initialize control pins
  pinMode(TEST_BUTTON, INPUT_PULLUP);
  pinMode(RESET_BUTTON, INPUT_PULLUP);
  
  // Initial display
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IC Tester");
  lcd.setCursor(0, 1);
  lcd.print("Press to start");
  
  Serial.println("System started");
  Serial.println("Test button state: " + String(digitalRead(TEST_BUTTON)));
  Serial.println("Reset button state: " + String(digitalRead(RESET_BUTTON)));
  
  // Startup delay
  delay(1000);
}

void detectIC() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Detecting IC...");
  delay(PROGRESS_DELAY);
  
  // First try to detect NOT gate
  Serial.println("Testing for NOT gate...");
  
  // Reset all pins first
  digitalWrite(GATE1_A, LOW);
  digitalWrite(GATE1_B, LOW);
  delay(TEST_DELAY);
  
  // Test NOT gate pattern 1: Input HIGH
  digitalWrite(GATE1_A, HIGH);  // Using GATE1_A as NOT1_IN
  delay(TEST_DELAY);
  bool notResult1 = digitalRead(GATE1_Y);  // Using GATE1_Y as NOT1_OUT
  Serial.print("NOT Gate Test 1 - Input HIGH, Output: ");
  Serial.println(notResult1);
  
  // Test NOT gate pattern 2: Input LOW
  digitalWrite(GATE1_A, LOW);
  delay(TEST_DELAY);
  bool notResult2 = digitalRead(GATE1_Y);
  Serial.print("NOT Gate Test 2 - Input LOW, Output: ");
  Serial.println(notResult2);
  
  // Check for NOT gate pattern (HIGH→LOW, LOW→HIGH)
  if (notResult1 == LOW && notResult2 == HIGH) {
    icType = 4;  // 7404 (NOT)
    Serial.println("Detected: 7404 (NOT) - Pattern matches!");
    return;
  } else {
    Serial.println("NOT gate pattern not detected, checking other gates...");
  }
  
  // If not a NOT gate, test for other gates
  // Test Gate 1 with specific patterns to identify IC
  // Test pattern 1: A=1, B=1
  digitalWrite(GATE1_A, HIGH);
  digitalWrite(GATE1_B, HIGH);
  delay(TEST_DELAY);
  bool result1 = digitalRead(GATE1_Y);
  
  // Test pattern 2: A=0, B=1
  digitalWrite(GATE1_A, LOW);
  digitalWrite(GATE1_B, HIGH);
  delay(TEST_DELAY);
  bool result2 = digitalRead(GATE1_Y);
  
  // Test pattern 3: A=0, B=0
  digitalWrite(GATE1_A, LOW);
  digitalWrite(GATE1_B, LOW);
  delay(TEST_DELAY);
  bool result3 = digitalRead(GATE1_Y);
  
  Serial.print("Other gates detection results - Pattern 1: ");
  Serial.print(result1);
  Serial.print(", Pattern 2: ");
  Serial.print(result2);
  Serial.print(", Pattern 3: ");
  Serial.println(result3);
  
  // Determine IC type based on test results
  if (result1 == HIGH && result2 == LOW && result3 == LOW) {
    icType = 1;  // 7408 (AND)
    Serial.println("Detected: 7408 (AND)");
  } else if (result1 == HIGH && result2 == HIGH && result3 == LOW) {
    icType = 2;  // 7432 (OR)
    Serial.println("Detected: 7432 (OR)");
  } else if (result1 == LOW && result2 == HIGH && result3 == HIGH) {
    icType = 3;  // 7400 (NAND)
    Serial.println("Detected: 7400 (NAND)");
  } else {
    icType = 0;  // Unknown
    Serial.println("Detected: Unknown IC type");
  }
  
  // Reset inputs
  digitalWrite(GATE1_A, LOW);
  digitalWrite(GATE1_B, LOW);
  delay(TEST_DELAY);
}

void showTestingProgress(int gateNum, int testNum) {
  lcd.clear();
  switch (icType) {
    case 1:
      lcd.print("7408 Gate ");
      break;
    case 2:
      lcd.print("7432 Gate ");
      break;
    case 3:
      lcd.print("7400 Gate ");
      break;
    case 4:
      lcd.print("7404 Gate ");
      break;
    default:
      lcd.print("Unknown Gate ");
  }
  lcd.print(gateNum);
  lcd.setCursor(0, 1);
  if (icType == 4) {
    lcd.print("Test ");
    lcd.print(testNum);
    lcd.print("/2");
  } else {
    lcd.print("Test ");
    lcd.print(testNum);
    lcd.print("/4");
  }
  delay(PROGRESS_DELAY);
}

void resetAllStates() {
  // Reset all button states
  lastButtonState = HIGH;
  buttonState = HIGH;
  lastResetState = HIGH;
  resetState = HIGH;
  lastDebounceTime = 0;
  lastResetDebounceTime = 0;
  isTesting = false;
  
  // Reset all gate outputs
  digitalWrite(GATE1_A, LOW);
  digitalWrite(GATE1_B, LOW);
  digitalWrite(GATE2_A, LOW);
  digitalWrite(GATE2_B, LOW);
  digitalWrite(GATE3_A, LOW);
  digitalWrite(GATE3_B, LOW);
  digitalWrite(GATE4_A, LOW);
  digitalWrite(GATE4_B, LOW);
  
  // Reset additional NOT gate outputs
  digitalWrite(NOT5_IN, LOW);
  
  Serial.println("All states reset");
}

void runTest() {
  Serial.println("Starting test...");
  // Detect IC type
  detectIC();
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Testing...");
  delay(PROGRESS_DELAY);
  
  bool result = testAllGates();
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Result:");
  lcd.setCursor(0, 1);
  
  if (result) {
    lcd.print("ALL GATES OK");
    Serial.println("Test result: ALL GATES OK");
  } else {
    lcd.print("GATE ERROR");
    Serial.println("Test result: GATE ERROR");
  }
  
  delay(RESULT_DELAY);
  
  // Return to initial display
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IC Tester");
  lcd.setCursor(0, 1);
  lcd.print("Press to start");
  
  resetAllStates();
  Serial.println("Test completed, ready for next test");
}

void checkResetButton() {
  int reading = digitalRead(RESET_BUTTON);
  
  // If the button state has changed
  if (reading != lastResetState) {
    lastResetDebounceTime = millis();
    Serial.println("Reset button state changed to: " + String(reading));
  }
  
  // If the button state has been stable for the debounce period
  if ((millis() - lastResetDebounceTime) > DEBOUNCE_DELAY) {
    // If the button state has changed
    if (reading != resetState) {
      resetState = reading;
      
      // If reset button is pressed (LOW)
      if (resetState == LOW) {
        Serial.println("Reset button pressed - resetting system");
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Resetting...");
        delay(1000);
        asm volatile ("jmp 0");  // Software reset
      }
    }
  }
  
  lastResetState = reading;
}

void loop() {
  // Check reset button
  checkResetButton();
  
  // Read the test button state
  int reading = digitalRead(TEST_BUTTON);
  
  // If the button state has changed
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
    Serial.println("Test button state changed to: " + String(reading));
  }
  
  // If the button state has been stable for the debounce period
  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
    // If the button state has changed
    if (reading != buttonState) {
      buttonState = reading;
      
      // If button is pressed (LOW) and we're not already testing
      if (buttonState == LOW && !isTesting) {
        Serial.println("Test button pressed - starting test");
        isTesting = true;
        runTest();
      }
    }
  }
  
  lastButtonState = reading;
}

bool testANDGate(int pinA, int pinB, int pinY, int gateNum) {
  bool gateOK = true;
  
  // Test all input combinations for AND gate
  const bool testCases[][3] = {
    {LOW,  LOW,  LOW},   // A=0, B=0
    {LOW,  HIGH, LOW},   // A=0, B=1
    {HIGH, LOW,  LOW},   // A=1, B=0
    {HIGH, HIGH, HIGH}   // A=1, B=1
  };
  
  // Expected outputs for AND gate
  const bool expectedOutputs[] = {
    LOW,   // 0,0 → 0
    LOW,   // 0,1 → 0
    LOW,   // 1,0 → 0
    HIGH   // 1,1 → 1
  };
  
  for (int i = 0; i < 4; i++) {
    showTestingProgress(gateNum, i + 1);
    
    digitalWrite(pinA, testCases[i][0]);
    digitalWrite(pinB, testCases[i][1]);
    delay(TEST_DELAY);
    
    bool expected = expectedOutputs[i];
    if (digitalRead(pinY) != expected) {
      Serial.print("AND Gate ");
      Serial.print(gateNum);
      Serial.print(" test failed: A=");
      Serial.print(testCases[i][0]);
      Serial.print(", B=");
      Serial.print(testCases[i][1]);
      Serial.print(", Expected Y=");
      Serial.print(expected);
      Serial.print(", Got Y=");
      Serial.println(digitalRead(pinY));
      gateOK = false;
    }
    delay(TEST_DELAY);
  }
  
  return gateOK;
}

bool testNANDGate(int pinA, int pinB, int pinY, int gateNum) {
  bool gateOK = true;
  
  // Test all input combinations for NAND gate
  const bool testCases[][3] = {
    {LOW,  LOW,  HIGH},  // A=0, B=0
    {LOW,  HIGH, HIGH},  // A=0, B=1
    {HIGH, LOW,  HIGH},  // A=1, B=0
    {HIGH, HIGH, LOW}    // A=1, B=1
  };
  
  // Expected outputs for NAND gate
  const bool expectedOutputs[] = {
    HIGH,  // 0,0 → 1
    HIGH,  // 0,1 → 1
    HIGH,  // 1,0 → 1
    LOW    // 1,1 → 0
  };
  
  for (int i = 0; i < 4; i++) {
    showTestingProgress(gateNum, i + 1);
    
    digitalWrite(pinA, testCases[i][0]);
    digitalWrite(pinB, testCases[i][1]);
    delay(TEST_DELAY);
    
    bool expected = expectedOutputs[i];
    if (digitalRead(pinY) != expected) {
      Serial.print("NAND Gate ");
      Serial.print(gateNum);
      Serial.print(" test failed: A=");
      Serial.print(testCases[i][0]);
      Serial.print(", B=");
      Serial.print(testCases[i][1]);
      Serial.print(", Expected Y=");
      Serial.print(expected);
      Serial.print(", Got Y=");
      Serial.println(digitalRead(pinY));
      gateOK = false;
    }
    delay(TEST_DELAY);
  }
  
  return gateOK;
}

bool testNOTGate(int pinIn, int pinOut, int gateNum) {
  bool gateOK = true;
  
  // Test both input states for NOT gate
  const bool testCases[] = {
    LOW,   // Input = 0
    HIGH   // Input = 1
  };
  
  // Expected outputs for NOT gate
  const bool expectedOutputs[] = {
    HIGH,  // 0 → 1
    LOW    // 1 → 0
  };
  
  for (int i = 0; i < 2; i++) {
    showTestingProgress(gateNum, i + 1);
    
    digitalWrite(pinIn, testCases[i]);
    delay(TEST_DELAY);
    
    bool expected = expectedOutputs[i];
    if (digitalRead(pinOut) != expected) {
      Serial.print("NOT Gate ");
      Serial.print(gateNum);
      Serial.print(" test failed: Input=");
      Serial.print(testCases[i]);
      Serial.print(", Expected Output=");
      Serial.print(expected);
      Serial.print(", Got Output=");
      Serial.println(digitalRead(pinOut));
      gateOK = false;
    }
    delay(TEST_DELAY);
  }
  
  return gateOK;
}

bool testGate(int pinA, int pinB, int pinY, int gateNum) {
  switch (icType) {
    case 1:  // 7408 (AND)
      return testANDGate(pinA, pinB, pinY, gateNum);
    case 2:  // 7432 (OR)
      return testORGate(pinA, pinB, pinY, gateNum);
    case 3:  // 7400 (NAND)
      return testNANDGate(pinA, pinB, pinY, gateNum);
    case 4:  // 7404 (NOT)
      return testNOTGate(pinA, pinY, gateNum);
    default:
      return false;
  }
}

bool testORGate(int pinA, int pinB, int pinY, int gateNum) {
  bool gateOK = true;
  
  // Test all input combinations for OR gate
  const bool testCases[][3] = {
    {LOW,  LOW,  LOW},   // A=0, B=0
    {LOW,  HIGH, HIGH},  // A=0, B=1
    {HIGH, LOW,  HIGH},  // A=1, B=0
    {HIGH, HIGH, HIGH}   // A=1, B=1
  };
  
  // Expected outputs for OR gate
  const bool expectedOutputs[] = {
    LOW,   // 0,0 → 0
    HIGH,  // 0,1 → 1
    HIGH,  // 1,0 → 1
    HIGH   // 1,1 → 1
  };
  
  for (int i = 0; i < 4; i++) {
    showTestingProgress(gateNum, i + 1);
    
    digitalWrite(pinA, testCases[i][0]);
    digitalWrite(pinB, testCases[i][1]);
    delay(TEST_DELAY);
    
    bool expected = expectedOutputs[i];
    if (digitalRead(pinY) != expected) {
      Serial.print("OR Gate ");
      Serial.print(gateNum);
      Serial.print(" test failed: A=");
      Serial.print(testCases[i][0]);
      Serial.print(", B=");
      Serial.print(testCases[i][1]);
      Serial.print(", Expected Y=");
      Serial.print(expected);
      Serial.print(", Got Y=");
      Serial.println(digitalRead(pinY));
      gateOK = false;
    }
    delay(TEST_DELAY);
  }
  
  return gateOK;
}

bool testAllGates() {
  bool allGatesOK = true;
  
  if (icType == 4) {  // NOT gates
    // Test all 5 NOT gates using existing pins
    if (!testNOTGate(GATE1_A, GATE1_Y, 1)) {  // Gate 1
      allGatesOK = false;
    }
    if (!testNOTGate(GATE2_A, GATE2_Y, 2)) {  // Gate 2
      allGatesOK = false;
    }
    if (!testNOTGate(GATE3_A, GATE3_Y, 3)) {  // Gate 3
      allGatesOK = false;
    }
    if (!testNOTGate(GATE4_A, GATE4_Y, 4)) {  // Gate 4
      allGatesOK = false;
    }
    if (!testNOTGate(NOT5_IN, NOT5_OUT, 5)) {  // Gate 5
      allGatesOK = false;
    }
  } else {  // Other gates
    // Test Gate 1
    if (!testGate(GATE1_A, GATE1_B, GATE1_Y, 1)) {
      allGatesOK = false;
    }
    
    // Test Gate 2
    if (!testGate(GATE2_A, GATE2_B, GATE2_Y, 2)) {
      allGatesOK = false;
    }
    
    // Test Gate 3
    if (!testGate(GATE3_A, GATE3_B, GATE3_Y, 3)) {
      allGatesOK = false;
    }
    
    // Test Gate 4
    if (!testGate(GATE4_A, GATE4_B, GATE4_Y, 4)) {
      allGatesOK = false;
    }
  }
  
  return allGatesOK;
}

