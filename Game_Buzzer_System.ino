#define PRESSED LOW

int led1 = 2;
int led2 = 4;

int btn1 = 6;
int btn2 = 7;

int buz = 9;

int latchPin = 11;  // pin 12 on 595
int dataPin = 13;   // pin 14 on 595
int clkPin = 12;    // pin 11 on 595

int nums[10] = { 64, 121, 36, 48, 25, 18, 2, 120, 0, 24 };

bool counting = false;         // Are we in countdown mode?
unsigned long countStart = 0;  // When countdown started
unsigned long lastSecond = 0;  // Last time we printed a number
int remaining = 0;             // Seconds left

void setup() {
  Serial.begin(9600);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(btn1, INPUT_PULLUP);
  pinMode(btn2, INPUT_PULLUP);
  pinMode(buz, OUTPUT);
  pinMode(latchPin, OUTPUT);
  pinMode(dataPin, OUTPUT);
  pinMode(clkPin, OUTPUT);

  // For common anode, HIGH means OFF
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clkPin, MSBFIRST, 0xFF);  // 0xFF = 11111111 (all HIGH)
  digitalWrite(latchPin, HIGH);
}

void loop() {
  int state1 = digitalRead(btn1);
  int state2 = digitalRead(btn2);

  if (!counting) {
    if (state1 == PRESSED) {
      digitalWrite(led1, HIGH);
      digitalWrite(led2, LOW);
      tone(buz, 440, 50);
      startCountdown();
    } else if (state2 == PRESSED) {
      digitalWrite(led2, HIGH);
      digitalWrite(led1, LOW);
      tone(buz, 440, 50);
      startCountdown();
    }
  } else {
    runCountdown();
  }
}

void startCountdown() {
  counting = true;
  countStart = millis();
  lastSecond = millis();
  remaining = 10;
  Serial.println("Countdown started");
}

void runCountdown() {
  unsigned long now = millis();

  // Check if 1 second passed since last print
  if (now - lastSecond >= 1000) {
    remaining--;
    lastSecond = now;

    if (remaining >= 0) {
      Serial.println(remaining);
      digitalWrite(latchPin, LOW);
      shiftOut(dataPin, clkPin, MSBFIRST, nums[remaining]);
      digitalWrite(latchPin, HIGH);
    }
  }

  // Countdown finished
  if (remaining < 0) {
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    counting = false;
    Serial.println("Ready for next press");
  }
}
