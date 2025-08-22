#include <Servo.h>
#include <Keypad.h>
#include <EEPROM.h>

#define buzzer 11
#define RED_LED 13
#define GREEN_LED 12
#define ULTRASONIC_PIN A0  // Ultrasonic sensor signal pin

Servo servo;
char password[5];
char guess[5];
bool isDoorLocked = true;  // Track the door's lock status
const byte maxPasswordLength = 4;
byte currentPasswordLength = 0;
const byte ROWS = 4;
const byte COLS = 4;
byte attempts = 0;
const byte maxAttempts = 3;
bool passwordChangeMode = false; // Track if we're in password change mode
byte newPasswordIndex = 0;

char keys[ROWS][COLS] = {
  {'D', 'C', 'B', 'A'},
  {'#', '9', '6', '3'},
  {'0', '8', '5', '2'},
  {'*', '7', '4', '1'},
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void savePasswordToEEPROM(const char* newPassword) {
  for (int i = 0; i < maxPasswordLength; i++) {
    EEPROM.write(i, newPassword[i]);
  }
  // Ensure that the password is properly written to EEPROM
  EEPROM.write(maxPasswordLength, '\0');
}

void loadPasswordFromEEPROM() {
  for (int i = 0; i < maxPasswordLength; i++) {
    password[i] = EEPROM.read(i);
  }
  password[maxPasswordLength] = '\0';  // Ensure the password is null-terminated
}

void setup() {
  Serial.begin(9600); // Communication with Arduino2
  pinMode(buzzer, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(ULTRASONIC_PIN, OUTPUT);
  servo.attach(10);
  servo.write(0); // Set initial position to 0 degrees (door locked)
  digitalWrite(RED_LED, HIGH);  // Red LED lights up when door is locked
  digitalWrite(GREEN_LED, LOW); // Green LED is off

  // Check if EEPROM has a valid password
  if (EEPROM.read(0) < '0' || EEPROM.read(0) > '9') {
    // Save the default password "0123" to EEPROM
    savePasswordToEEPROM("0123");
  }

  // Load password from EEPROM
  loadPasswordFromEEPROM();
}

long readUltrasonicDistance() {
  pinMode(ULTRASONIC_PIN, OUTPUT);
  digitalWrite(ULTRASONIC_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(ULTRASONIC_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASONIC_PIN, LOW);

  pinMode(ULTRASONIC_PIN, INPUT);
  long duration = pulseIn(ULTRASONIC_PIN, HIGH);
  return duration / 58;  // Convert to distance in cm
}

void lockDoor() {
  servo.write(0); // Lock the door
  digitalWrite(RED_LED, HIGH);  // Red LED lights up when door is locked
  digitalWrite(GREEN_LED, LOW); // Green LED is off
  isDoorLocked = true;
  Serial.println("Door locked.");
}

void unlockDoor() {
  servo.write(90); // Unlock the door
  digitalWrite(RED_LED, LOW);   // Red LED is off
  digitalWrite(GREEN_LED, HIGH); // Green LED lights up when door is unlocked
  isDoorLocked = false;
  Serial.println("Door unlocked.");
}

void loop() {
  char key = keypad.getKey();
  long distance = readUltrasonicDistance();

  // Automatically lock the door if it's unlocked and distance < 10 cm
  if (distance < 10 && !isDoorLocked) {
    lockDoor();
    passwordChangeMode = false; // Exit password change mode if door is locked
    delay(1000); // Add a short delay for stability
  }

  if (key != NO_KEY) {
    Serial.write(key); // Send the key press to Arduino2
    delay(60);

    // Enter password change mode when 'C' is pressed while the door is unlocked
    if (key == 'C' && !isDoorLocked) {
      passwordChangeMode = true;
      Serial.println("Enter new password:");
      newPasswordIndex = 0; // Reset the new password index
      memset(password, '\0', sizeof(password)); // Clear the old password
    } 

    // If in password change mode, handle the new password entry
    if (passwordChangeMode) {
      if (newPasswordIndex < maxPasswordLength && key != 'D') {
        password[newPasswordIndex++] = key;
        Serial.print("*");  // Masked input
      } 
      else if (key == 'D') { // Save the new password when 'D' is pressed
        if (newPasswordIndex == maxPasswordLength) {
          savePasswordToEEPROM(password);
          loadPasswordFromEEPROM(); // Reload the saved password
          Serial.println("\nNew password saved!");
          passwordChangeMode = false; // Exit password change mode
          digitalWrite(buzzer, HIGH);
          delay(300);
          digitalWrite(buzzer, LOW);
          memset(guess, 0, sizeof(guess)); // Clear the guess array
        } else {
          Serial.println("\nPassword must be 4 digits!");
        }
      }
    } 
    // Normal password entry mode
    else {
      if (key == 'C') {
        currentPasswordLength = 0;
      } 
      else if (key == 'D') {
        guess[currentPasswordLength] = '\0'; // Ensure the guess is null-terminated
        if (isDoorLocked) {
          if (strcmp(password, guess) == 0) {
            unlockDoor();
            digitalWrite(buzzer, HIGH);
            delay(300);
            digitalWrite(buzzer, LOW);
            attempts = 0; // Reset attempts on successful entry
          } else {
            attempts++;
            for (int i = 0; i < 5; i++) {
              digitalWrite(buzzer, HIGH);
              delay(200);
              digitalWrite(buzzer, LOW);
              delay(200);
            }
            Serial.print("Wrong password. Attempt ");
            Serial.println(attempts);
            if (attempts >= maxAttempts) {
              Serial.println("Too many wrong attempts. System locked for 30 seconds.");
              delay(30000); // Lock out the user for 30 seconds
              attempts = 0; // Reset attempts after lockout
            }
          }
          currentPasswordLength = 0;
        } else {
          lockDoor();
          digitalWrite(buzzer, HIGH);
          delay(300);
          digitalWrite(buzzer, LOW);
          attempts = 0; // Reset attempts on successful entry
        }
      } 
      else {
        if (currentPasswordLength < maxPasswordLength) {
          guess[currentPasswordLength++] = key;
        }
      }
    }
  }
}