#include <Keypad.h>   // library that scans the keypad

// ---------- Keypad setup ----------
const byte ROWS = 4;  // 4 rows
const byte COLS = 4;  // 4 columns

char keys[ROWS][COLS] = {   // characters on each button
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6};  // Row 1-4 wires
byte colPins[COLS] = {5, 4, 3, 2};  // Column 1-4 wires

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ---------- Pins and settings ----------
const int RELAY_PIN = 10;   // controls the relay through the transistor
const int GREEN_LED = 12;   // on while unlocked
const int BLUE_LED  = 11;   // blinks on wrong code

const String PASSWORD = "1234";          // correct code
const unsigned long UNLOCK_TIME = 5000;  // stay unlocked 5 seconds

// ---------- DoorLock class ----------
// Controls the relay (the lock) and the green LED together
class DoorLock {
  private:
    int relayPin;               // pin connected to the relay
    int ledPin;                 // green status LED
    bool unlocked;              // true while the door is open
    unsigned long unlockStart;  // time the door was unlocked

  public:
    // constructor: saves the pins when the object is made
    DoorLock(int relay, int led) {
      relayPin = relay;
      ledPin = led;
      unlocked = false;
      unlockStart = 0;
    }

    // set up the pins and start locked
    void begin() {
      pinMode(relayPin, OUTPUT);
      pinMode(ledPin, OUTPUT);
      lock();
    }

    // turn the relay on = open the lock
    void unlock() {
      digitalWrite(relayPin, HIGH);
      digitalWrite(ledPin, HIGH);
      unlocked = true;
      unlockStart = millis();   // remember when it opened
      Serial.println("Relay ON - Door Unlocked");
    }

    // turn the relay off = close the lock
    void lock() {
      digitalWrite(relayPin, LOW);
      digitalWrite(ledPin, LOW);
      unlocked = false;
      Serial.println("Relay OFF - Door Locked");
    }

    // call every loop: re-locks after UNLOCK_TIME
    void update() {
      if (unlocked && millis() - unlockStart >= UNLOCK_TIME) {
        lock();
      }
    }
};

// ---------- Objects ----------
DoorLock door(RELAY_PIN, GREEN_LED);  // make the lock object
String entered = "";                  // code typed so far

// ---------- Setup ----------
void setup() {
  Serial.begin(9600);          // start Serial Monitor
  pinMode(BLUE_LED, OUTPUT);
  door.begin();                // set up relay, start locked
  Serial.println("Enter code, press # to submit, * to clear");
}

// ---------- Main loop ----------
void loop() {
  door.update();                  // check if it is time to re-lock
  char key = keypad.getKey();     // read a key (if any)
  if (key) {
    handleKey(key);               // only act when pressed
  }
}

// decides what each key does
void handleKey(char key) {
  if (key == '#') {               // submit
    checkCode();
  } else if (key == '*') {        // clear
    entered = "";
    Serial.println(" Cleared");
  } else if (entered.length() < 4) {
    entered += key;               // add digit
    Serial.print('*');            // hide the real digit
  }
}

// compares the typed code to the password
void checkCode() {
  Serial.println();
  if (entered == PASSWORD) {
    Serial.println("Access Granted");
    door.unlock();                // relay clicks, motor spins
  } else {
    Serial.println("Access Denied");
    blinkDenied();
  }
  entered = "";                   // reset for next try
}

// blinks the blue LED 3 times
void blinkDenied() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(BLUE_LED, HIGH);
    delay(200);
    digitalWrite(BLUE_LED, LOW);
    delay(200);
  }
}