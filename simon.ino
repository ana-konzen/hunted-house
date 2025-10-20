#include <Util.h>

Util util;

// settings
unsigned long debounceDelay = 180;        // the debounce time; increase if the output flickers
const unsigned long blinkInterval = 600;  // starting blink animation

//pin setup
const int ledDif = 2;  // leds are in pins 2, 3 and 4
const int btnDif = 5;  // buttons are in pins 5, 6 and 7
const int wrongPin = 14;
const int rightPin = 15;

const int numButtons = 3;  //amount of buttons/led pairs

const int gameLength = 100;

// sequence handling
int sequence[gameLength];
int userSequence[gameLength];
int seqIndex = 0;
int userIndex = 0;


// debounce handling
unsigned long lastDebounceTimes[] = { 0, 0, 0 };  // the last time the output pin was toggled
int btnStates[] = { 0, 0, 0 };
int lastBtnStates[] = { 0, 0, 0 };
int lastButtonState = LOW;
int buttonState = LOW;

// anim delay handling
unsigned long lastBlinkAt = 0;
int ledState = LOW;

//idle checker handling

//game state handling
bool animationEnded = true;
bool gameStarted = false;

void setup() {

  Serial.begin(9600);

  randomSeed(analogRead(0));

  addToSequence();

  for (int i = 0; i < numButtons; i++) {
    pinMode(i + ledDif, OUTPUT);
    pinMode(i + btnDif, INPUT);
  }

  pinMode(wrongPin, OUTPUT);
  pinMode(rightPin, OUTPUT);
}

void loop() {

  if (!gameStarted) {
    handleGameIdle();
  }


  //TODO: code idle checker

  if (animationEnded && gameStarted) {

    for (int i = 0; i < numButtons; i++) {

      int reading = digitalRead(i + btnDif);

      if (reading != lastBtnStates[i]) {
        lastDebounceTimes[i] = millis();
      }

      if ((millis() - lastDebounceTimes[i]) > debounceDelay) {
        if (reading != btnStates[i]) {
          btnStates[i] = reading;
          digitalWrite(i + ledDif, reading);
          if (btnStates[i] == HIGH) {
            addToUserSequence(i);
            checkUserAnswer();
            delay(100);
          }
        }
      }
      lastBtnStates[i] = reading;
    }


    if (userIndex == seqIndex) {
      delay(200);
      if (util.arraysAreEqual(sequence, userSequence, seqIndex)) {
        handleGameWin();
      } else {
        handleGameLoss();
      }
    }
  }
}

void handleGameIdle() {
  unsigned long now = millis();

  //if user didnt do anything yet, blink the led
  if (animationEnded && (now - lastBlinkAt >= blinkInterval)) {
    lastBlinkAt = now;
    ledState = (ledState == LOW) ? HIGH : LOW;
    digitalWrite(sequence[0] + ledDif, ledState);
  }

  if (digitalRead(sequence[0] + btnDif) == HIGH) {
    gameStarted = true;
    addToUserSequence(sequence[0]);
    delay(600);
    digitalWrite(sequence[0] + ledDif, LOW);
    handleGameWin();
  }
}

void handleGameLoss() {
  Serial.println("YOU LOST!!!");
  delay(500);
  blinkLed(wrongPin);
  for (int i = 0; i < numButtons; i++) {
    digitalWrite(i + ledDif, LOW);
  }
  util.clearArray(userSequence, gameLength);
  userIndex = 0;
  util.clearArray(sequence, gameLength);
  seqIndex = 0;
  addToSequence();
  ledState = LOW;
  digitalWrite(sequence[0] + ledDif, LOW);
  lastBlinkAt = millis();
  gameStarted = false;
  animationEnded = true;
}

void handleGameWin() {
  Serial.println("YOU WON!!!");
  delay(500);
  blinkLed(rightPin);
  for (int i = 0; i < numButtons; i++) {
    digitalWrite(i + ledDif, LOW);
  }
  Serial.println("going to next sequence");

  util.clearArray(userSequence, gameLength);
  userIndex = 0;
  addToSequence();
  delay(100);
  animateSequence();
}

void animateSequence() {
  animationEnded = false;

  // turn off all leds (weird bug...)
  for (int i = 0; i < numButtons; i++) {
    digitalWrite(i + ledDif, LOW);
  }
  // delay(500);

  // Serial.println("animation started");
  for (int i = 0; i < seqIndex; i++) {
    int currentNum = sequence[i];
    digitalWrite(currentNum + ledDif, HIGH);
    // util.printVal("light num", currentNum);
    delay(1000);
    digitalWrite(currentNum + ledDif, LOW);
    delay(500);
  }
  // Serial.println("animation ended");
  // Serial.println("");

  delay(200);
  animationEnded = true;
}

void blinkLed(int ledPin) {
  digitalWrite(ledPin, HIGH);
  delay(600);
  digitalWrite(ledPin, LOW);
  delay(200);
}

void addToSequence() {
  int randomNum = random(0, numButtons);
  sequence[seqIndex] = randomNum;
  Serial.println("num added to sequence");
  util.printVal("random number", randomNum);
  util.printVal("added to index", seqIndex);
  seqIndex++;
}

void addToUserSequence(int num) {
  userSequence[userIndex] = num;
  util.printVal("number added to user sequence", num);
  util.printVal("correct number", sequence[userIndex]);
  userIndex++;
}

void checkUserAnswer() {
  if (userIndex > 0 && userSequence[userIndex - 1] != sequence[userIndex - 1]) {
    util.printVal("user number", userSequence[userIndex - 1]);
    util.printVal("right number", sequence[userIndex - 1]);
    handleGameLoss();
    // delay(500);
    // animateSequence();
  }
}
