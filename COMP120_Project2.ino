const int LEFT_LED = 9;
const int RIGHT_LED = 8;

const int LEFT_BUTTON = 3;
const int RIGHT_BUTTON = 2;

const int SPEAKER = 10;

const int MAX_LEVEL = 100;
const int LIGHT_TIME = 250;
const int RESPONSE_TIME = 3000;

// plays sound
void playSound(int frequency, int duration) {
  tone(SPEAKER, frequency, duration);
  delay(duration);
  noTone(SPEAKER);
}

// plays sound when the game starts
void startTune() {
  // D 9 chord
  playSound(587, 180);   // D
  playSound(698, 180);   // F
  playSound(880, 180);   // A
  playSound(1047, 180);  // C
  playSound(1319, 500);  // E
}

// plays when the round is correct
void correctSound() {
  // G 9
  playSound(784, 100);   // G
  playSound(988, 100);   // B
  playSound(1175, 100);  // D
  playSound(1760, 250);  // A

  delay(60);
}
// plays when player makes a mistake
void wrongSound() {
  playSound(220, 300);
  playSound(165, 400);
}

// plays when the entire game ends
void gameOverSound() {
  // D 9
  playSound(1175, 120);  // D
  playSound(1047, 120);  // C
  playSound(880, 120);   // A
  playSound(698, 300);   // F

  delay(100);

  // A 7
  playSound(988, 120);   // B
  playSound(880, 120);   // A
  playSound(784, 120);   // G
  playSound(659, 300);   // E

  delay(100);

  // D
  playSound(880, 150);   // A
  playSound(698, 150);   // F
  playSound(587, 150);   // D
  playSound(523, 500);   // C
}

// turns on one led depending on the sequence value
void flashLight(int light) {
  if (light == 0) {
    digitalWrite(LEFT_LED, HIGH);
  }
  else {
    digitalWrite(RIGHT_LED, HIGH);
  }

  delay(LIGHT_TIME);

  digitalWrite(LEFT_LED, LOW);
  digitalWrite(RIGHT_LED, LOW);

  delay(150);
}

// displays the entire sequence
void showSequence(int sequence[], int length) {
  for (int i = 0; i < length; i++) {
    flashLight(sequence[i]);
  }
}

// waits for the player to press a button
// Returns 0 for left, 1 for right, and -1 for timeout
int readButton() {
  unsigned long startTime = millis();

  while (millis() - startTime < RESPONSE_TIME) {
    if (digitalRead(LEFT_BUTTON) == HIGH) {
      flashLight(0);

      while (digitalRead(LEFT_BUTTON) == HIGH) {
        delay(10);
      }

      return 0;
    }

    if (digitalRead(RIGHT_BUTTON) == HIGH) {
      flashLight(1);

      while (digitalRead(RIGHT_BUTTON) == HIGH) {
        delay(10);
      }

      return 1;
    }
  }

  return -1;
}

// runs the actual game
void playGame() {
  int sequence[MAX_LEVEL];

  int level = 1;

  Serial.println("Game starting...");
  startTune();

  while (level <= MAX_LEVEL) {
    Serial.print("\nLevel ");
    Serial.print(level);
    Serial.println(":");

     
    // add a new random light to the sequence
    sequence[level - 1] = random(0, 2);

    Serial.print("LED sequence: ");

    for (int i = 0; i < level; i++) {
      if (sequence[i] == 0) {
        Serial.print("L");
      }
      else {
        Serial.print("R");
      }
    }

    Serial.println();

    // show the sequence to the player
    showSequence(sequence, level);

    // player repeats the sequence
    Serial.print("You pressed: ");

    for (int i = 0; i < level; i++) {
      int buttonPressed = readButton();

      if (buttonPressed == -1) {
        Serial.println();
        Serial.println("Time ran out!");
        wrongSound();
        gameOverSound();
        return;
      }

      if (buttonPressed == 0) {
        Serial.print("L");
      }
      else {
        Serial.print("R");
      }

      // check if the player pressed the correct button
      if (buttonPressed != sequence[i]) {
        Serial.println();
        Serial.println("Wrong! Game Over!");
        wrongSound();
        gameOverSound();
        return;
      }
    }

    Serial.println();
    Serial.print("Correct! Move to Level ");
    Serial.print(level + 1);
    Serial.println("!");

    correctSound();

    level++;

    delay(500);
  }

  Serial.println("Maximum level reached!");
  gameOverSound();
}

void setup() {
  pinMode(LEFT_LED, OUTPUT);
  pinMode(RIGHT_LED, OUTPUT);

  pinMode(LEFT_BUTTON, INPUT);
  pinMode(RIGHT_BUTTON, INPUT);

  pinMode(SPEAKER, OUTPUT);

  Serial.begin(9600);

  randomSeed(analogRead(A0));

  digitalWrite(LEFT_LED, LOW);
  digitalWrite(RIGHT_LED, LOW);
}

void loop() {
  // wait for either button to start the round
  Serial.println("Press either button to start!");

  while (digitalRead(LEFT_BUTTON) == LOW &&
  	digitalRead(RIGHT_BUTTON) == LOW) {
   	delay(10);
    }

    // wait for the button to be released
    while (digitalRead(LEFT_BUTTON) == HIGH ||
           digitalRead(RIGHT_BUTTON) == HIGH) {
      delay(50);
    }
    
  playGame();

  delay(2000);
}