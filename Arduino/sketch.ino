#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Traffic LEDs
const int NS_RED = 2;
const int NS_YELLOW = 3;
const int NS_GREEN = 4;

const int EW_RED = 5;
const int EW_YELLOW = 6;
const int EW_GREEN = 7;

// Buttons
const int NS_BUTTON = 8;
const int EW_BUTTON = 9;
const int PED_BUTTON = 10;
const int CAMERA_FAULT_BUTTON = 11;
const int EMERGENCY_BUTTON = 12;
const int RESET_BUTTON = 13;

// Timing (milliseconds)
const unsigned long GREEN_TIME = 5000;
const unsigned long EXTENDED_GREEN_TIME = 10000;
const unsigned long YELLOW_TIME = 2000;
const unsigned long ALL_RED_TIME = 1000;
const unsigned long PED_TIME = 4000;

// Traffic states
enum TrafficState {
  ALL_RED_TO_NS,
  NS_GO,
  NS_YELLOW_STATE,
  ALL_RED_TO_EW,
  EW_GO,
  EW_YELLOW_STATE,
  ALL_RED_TO_PED,
  PEDESTRIAN
};

TrafficState currentState = ALL_RED_TO_NS;

unsigned long stateStartTime = 0;
unsigned long stateDuration = ALL_RED_TIME;
unsigned long lastLCDUpdate = 0;

bool cameraFaultLatched = false;
bool emergencyLatched = false;

bool nsDemand = false;
bool ewDemand = false;
bool pedDemand = false;

// Button debounce structure
struct Button {
  int pin;
  int stableState;
  int lastReading;
  unsigned long lastChange;
};

Button nsBtn = {NS_BUTTON, HIGH, HIGH, 0};
Button ewBtn = {EW_BUTTON, HIGH, HIGH, 0};
Button pedBtn = {PED_BUTTON, HIGH, HIGH, 0};
Button cameraBtn = {CAMERA_FAULT_BUTTON, HIGH, HIGH, 0};
Button emergencyBtn = {EMERGENCY_BUTTON, HIGH, HIGH, 0};
Button resetBtn = {RESET_BUTTON, HIGH, HIGH, 0};

const unsigned long DEBOUNCE_TIME = 30;

// Returns true when a button is newly pressed
bool buttonPressed(Button &button) {
  int reading = digitalRead(button.pin);

  if (reading != button.lastReading) {
    button.lastChange = millis();
    button.lastReading = reading;
  }

  if (millis() - button.lastChange >= DEBOUNCE_TIME) {
    if (reading != button.stableState) {
      button.stableState = reading;

      if (button.stableState == LOW) {
        return true;
      }
    }
  }

  return false;
}

// Turn traffic LEDs on or off
void setLights(bool nsR, bool nsY, bool nsG,
               bool ewR, bool ewY, bool ewG) {

  // Safety check: both roads must never be green together
  if (nsG && ewG) {
    nsR = true;
    nsY = false;
    nsG = false;

    ewR = true;
    ewY = false;
    ewG = false;

    cameraFaultLatched = true;
    Serial.println("SAFETY ERROR: Both roads requested GREEN");
  }

  digitalWrite(NS_RED, nsR);
  digitalWrite(NS_YELLOW, nsY);
  digitalWrite(NS_GREEN, nsG);

  digitalWrite(EW_RED, ewR);
  digitalWrite(EW_YELLOW, ewY);
  digitalWrite(EW_GREEN, ewG);
}

// Both roads RED
void allRedLights() {
  setLights(HIGH, LOW, LOW, HIGH, LOW, LOW);
}

// Enter a new traffic state
void enterState(TrafficState newState) {
  currentState = newState;
  stateStartTime = millis();

  switch (currentState) {

    case ALL_RED_TO_NS:
      stateDuration = ALL_RED_TIME;
      allRedLights();
      Serial.println("ALL RED - Preparing NS");
      break;

    case NS_GO:
      stateDuration = nsDemand ?
                      EXTENDED_GREEN_TIME : GREEN_TIME;
      nsDemand = false;
      setLights(LOW, LOW, HIGH, HIGH, LOW, LOW);
      Serial.println("NS GREEN");
      break;

    case NS_YELLOW_STATE:
      stateDuration = YELLOW_TIME;
      setLights(LOW, HIGH, LOW, HIGH, LOW, LOW);
      Serial.println("NS YELLOW");
      break;

    case ALL_RED_TO_EW:
      stateDuration = ALL_RED_TIME;
      allRedLights();
      Serial.println("ALL RED - Preparing EW");
      break;

    case EW_GO:
      stateDuration = ewDemand ?
                      EXTENDED_GREEN_TIME : GREEN_TIME;
      ewDemand = false;
      setLights(HIGH, LOW, LOW, LOW, LOW, HIGH);
      Serial.println("EW GREEN");
      break;

    case EW_YELLOW_STATE:
      stateDuration = YELLOW_TIME;
      setLights(HIGH, LOW, LOW, LOW, HIGH, LOW);
      Serial.println("EW YELLOW");
      break;

    case ALL_RED_TO_PED:
      stateDuration = ALL_RED_TIME;
      allRedLights();
      Serial.println("ALL RED - Preparing pedestrian phase");
      break;

    case PEDESTRIAN:
      stateDuration = PED_TIME;
      pedDemand = false;
      allRedLights();
      Serial.println("PEDESTRIAN CROSSING");
      break;
  }

  lastLCDUpdate = 0;
}

// Display system status on LCD
void updateLCD() {
  lcd.setCursor(0, 0);

  if (emergencyLatched) {
    lcd.print("EMERGENCY STOP ");
    lcd.setCursor(0, 1);
    lcd.print("SAFE MODE       ");
    return;
  }

  if (cameraFaultLatched) {
    lcd.print("CAMERA FAILURE  ");
    lcd.setCursor(0, 1);
    lcd.print("SAFE MODE       ");
    return;
  }

  const char* message = "";

  switch (currentState) {
    case ALL_RED_TO_NS: message = "ALL RED -> NS"; break;
    case NS_GO: message = "NS GREEN"; break;
    case NS_YELLOW_STATE: message = "NS YELLOW"; break;
    case ALL_RED_TO_EW: message = "ALL RED -> EW"; break;
    case EW_GO: message = "EW GREEN"; break;
    case EW_YELLOW_STATE: message = "EW YELLOW"; break;
    case ALL_RED_TO_PED: message = "ALL RED -> PED"; break;
    case PEDESTRIAN: message = "PEDESTRIAN"; break;
  }

  unsigned long elapsed = millis() - stateStartTime;
  unsigned long remaining = 0;

  if (elapsed < stateDuration) {
    remaining = (stateDuration - elapsed + 999) / 1000;
  }

  lcd.setCursor(0, 0);
  lcd.print("                ");
  lcd.setCursor(0, 0);
  lcd.print(message);

  lcd.setCursor(0, 1);
  lcd.print("Time: ");
  lcd.print(remaining);
  lcd.print(" sec       ");
}

// Handle manual reset
void manualReset() {
  // Only reset when both fault buttons are released
  if (cameraBtn.stableState == HIGH &&
      emergencyBtn.stableState == HIGH) {

    cameraFaultLatched = false;
    emergencyLatched = false;

    nsDemand = false;
    ewDemand = false;
    pedDemand = false;

    Serial.println("MANUAL RESET ACCEPTED");
    Serial.println("System returning to ALL RED");

    enterState(ALL_RED_TO_NS);

  } else {
    Serial.println("RESET DENIED");
    Serial.println("Release fault/emergency buttons first");
  }
}

void setup() {
  Serial.begin(9600);

  // LED outputs
  pinMode(NS_RED, OUTPUT);
  pinMode(NS_YELLOW, OUTPUT);
  pinMode(NS_GREEN, OUTPUT);

  pinMode(EW_RED, OUTPUT);
  pinMode(EW_YELLOW, OUTPUT);
  pinMode(EW_GREEN, OUTPUT);

  // Button inputs
  pinMode(NS_BUTTON, INPUT_PULLUP);
  pinMode(EW_BUTTON, INPUT_PULLUP);
  pinMode(PED_BUTTON, INPUT_PULLUP);
  pinMode(CAMERA_FAULT_BUTTON, INPUT_PULLUP);
  pinMode(EMERGENCY_BUTTON, INPUT_PULLUP);
  pinMode(RESET_BUTTON, INPUT_PULLUP);

  // LCD setup
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Traffic System");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  delay(1500);

  enterState(ALL_RED_TO_NS);

  Serial.println("Traffic Signal System Started");
  Serial.println("Press H for help");
}

void loop() {

  // Read all buttons
  bool nsPressed = buttonPressed(nsBtn);
  bool ewPressed = buttonPressed(ewBtn);
  bool pedPressed = buttonPressed(pedBtn);
  bool cameraPressed = buttonPressed(cameraBtn);
  bool emergencyPressed = buttonPressed(emergencyBtn);
  bool resetPressed = buttonPressed(resetBtn);

  // Emergency stop has highest priority
  if (emergencyPressed) {
    emergencyLatched = true;
    Serial.println("EMERGENCY STOP ACTIVATED");
  }

  // Camera fault
  if (cameraPressed) {
    cameraFaultLatched = true;
    Serial.println("CAMERA FAILURE DETECTED");
  }

  // Fault and emergency safe mode
  if (emergencyLatched || cameraFaultLatched) {
    allRedLights();
    updateLCD();

    if (resetPressed) {
      manualReset();
    }

    return;
  }

  // Manual reset when no fault is active
  if (resetPressed) {
    Serial.println("No active fault to reset");
  }

  // Vehicle detection requests
  if (nsPressed) {
    nsDemand = true;
    Serial.println("NS vehicle detected");

    if (currentState == NS_GO) {
      stateDuration = EXTENDED_GREEN_TIME;
      Serial.println("NS green extended to 10 seconds");
    }
  }

  if (ewPressed) {
    ewDemand = true;
    Serial.println("EW vehicle detected");

    if (currentState == EW_GO) {
      stateDuration = EXTENDED_GREEN_TIME;
      Serial.println("EW green extended to 10 seconds");
    }
  }

  // Pedestrian request
  if (pedPressed) {
    pedDemand = true;
    Serial.println("Pedestrian request received");
  }

  // Traffic signal sequence
  if (millis() - stateStartTime >= stateDuration) {

    switch (currentState) {

      case ALL_RED_TO_NS:
        enterState(NS_GO);
        break;

      case NS_GO:
        enterState(NS_YELLOW_STATE);
        break;

      case NS_YELLOW_STATE:
        enterState(ALL_RED_TO_EW);
        break;

      case ALL_RED_TO_EW:
        enterState(EW_GO);
        break;

      case EW_GO:
        enterState(EW_YELLOW_STATE);
        break;

      case EW_YELLOW_STATE:
        if (pedDemand) {
          enterState(ALL_RED_TO_PED);
        } else {
          enterState(ALL_RED_TO_NS);
        }
        break;

      case ALL_RED_TO_PED:
        enterState(PEDESTRIAN);
        break;

      case PEDESTRIAN:
        enterState(ALL_RED_TO_NS);
        break;
    }
  }

  // Update LCD once per second
  if (millis() - lastLCDUpdate >= 1000) {
    updateLCD();
    lastLCDUpdate = millis();
  }
}