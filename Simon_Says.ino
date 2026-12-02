/*
 * Simon Says project
 * Input:   Two buttons corresponding to colors Red or Green lights
 * Output:  LED flash, buzzer sounds at diffreent frequencies
 * Author:  Shayan Shariatmadari
 * Date:    November 29th / 2026
 * Sources: Gemini, Claude
 */






// Assignments ////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// ---- Pins ----
const int redLED = 3;
const int greenLED = 11;
const int redButton = 2;
const int greenButton = 12;
const int buzzer = 6;

// ---- Game settings ----
const int maxRounds = 10;        // Changable per player choice
const int redInput = 0;
const int greenInput = 1;
const int noInput = -1;

// ---- Game rules ----
const int lightOnMs = 250;
const int inputTimeoutMs = 3000;

// SETUP ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void setup() {
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  pinMode(redButton, INPUT_PULLUP);
  pinMode(greenButton, INPUT_PULLUP);

  Serial.begin(9600);
  randomSeed(analogRead(0));
}

// LOOP /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void loop() {
  introNotes();
  bool playerWon = playGame();

  if (playerWon) {
    Serial.println("PLAYER WINS!");
    winningNotes();
  } else {
    endGame();
  }

  delay(4000);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Full play through of the game, then send results to loop() "true for player win, false for loss" //

bool playGame() {
  int sequence[maxRounds];

  for (int r = 1; r <= maxRounds; r++) {
    sequence[r - 1] = random(0, 2);

    Serial.print("Round ");
    Serial.println(r);

    playSequence(sequence, r);

    if (checkPlayerSequence(sequence, r) == false) {
      return false;
    }

    roundWinNotes();
  }

  return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Flashes each light corresponding to each new sequence //

void playSequence(int sequence[], int roundLevel) {
  for (int i = 0; i < roundLevel; i++) {
    flashLED(sequence[i]);
    delay(400);
  }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void flashLED(int buttonChoice) {
  int ledPin;
  int toneFreq;

  if (buttonChoice == redInput) {
    ledPin = redLED;
    toneFreq = 440;
  }
  else {
    ledPin = greenLED;
    toneFreq = 880;
  }

  digitalWrite(ledPin, HIGH);
  tone(buzzer, toneFreq);
  delay(lightOnMs);
  digitalWrite(ledPin, LOW);
  noTone(buzzer);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Boolean comparison of generated sequence vs player input //

bool checkPlayerSequence(int sequence[], int length) {
  for (int i = 0; i < length; i++) {
    int pressed = buttonInput();            // important to keep the state of the button input throughout the rest of the function
                                                           //  did not work when i had buttonInput in the If statements
    if (pressed == noInput) {
      Serial.println("Timeout waiting for player input!");
      failNotes();
      return false;
    }

    if (pressed != sequence[i]) {
      Serial.println("Wrong Input!");
      failNotes();
      return false;
    }

    flashLED(pressed);
    delay(300);
  }

  return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Checks for valid button input in the set duration of player turn //

int buttonInput() {
  for (int ms = 0; ms < inputTimeoutMs; ms++) {
    if (digitalRead(redButton) == LOW) {
      return redInput;
    }
    if (digitalRead(greenButton) == LOW) {
      return greenInput;
    }
    delay(1);
  }

  return noInput;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void endGame() {
  endNotes();
  for (int i = 0; i < 3; i++) {
    digitalWrite(redLED, HIGH);
    digitalWrite(greenLED, HIGH);
    delay(250);
    digitalWrite(redLED, LOW);
    digitalWrite(greenLED, LOW);
    delay(250);
  }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// All the sounds for every case //

void playNote(int frequency, int duration) {
  tone(buzzer, frequency);
  delay(duration);
  noTone(buzzer);
  delay(20);
}

void introNotes() {
  playNote(250, 150);
  playNote(350, 150);
  playNote(470, 150);
}

// Played after each successful round
void roundWinNotes() {
  playNote(170, 40);
  playNote(170, 40);
}

void failNotes() {
  playNote(200, 400);
}


void endNotes() {
  playNote(392, 250);
  playNote(330, 250);
  playNote(262, 250);
}

// Played ONLY after player wins
void winningNotes() {
  playNote(262, 250);
  playNote(330, 250);
  playNote(392, 250);
  playNote(523, 250);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////