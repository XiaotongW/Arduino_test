#include <Arduino.h>
#include "OLED/OLED.h"

// Pin definitions
#define TRIG_PIN 2          // Ultrasonic sensor trigger pin
#define ECHO_PIN 3          // Ultrasonic sensor echo pin
#define BUZZER_PIN 8        // Passive buzzer pin

// Create OLED display
OLED display(0x3C, 128, 64);

// Musical notes frequencies (Hz)
const int NOTE_C = 262;
const int NOTE_D = 294;
const int NOTE_E = 330;
const int NOTE_F = 349;
const int NOTE_G = 392;
const int NOTE_A = 440;
const int NOTE_B = 494;
const int NOTE_C_HIGH = 523;

// Note names for display
const char* noteNames[] = {"C", "D", "E", "F", "G", "A", "B", "C'"};
const int noteFreqs[] = {NOTE_C, NOTE_D, NOTE_E, NOTE_F, NOTE_G, NOTE_A, NOTE_B, NOTE_C_HIGH};
const int numNotes = 8;

// Distance range for sensor (in cm)
const int MIN_DISTANCE = 5;
const int MAX_DISTANCE = 50;

void setup() {
  Serial.begin(115200);

  // Initialize ultrasonic sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Initialize buzzer pin
  pinMode(BUZZER_PIN, OUTPUT);

  // Initialize OLED
  if (!display.begin()) {
    Serial.println("OLED initialization failed!");
    while (1);
  }

  Serial.println("Ultrasonic Musical Instrument");

  // Initial display
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(true);
  display.setCursor(0, 0);
  display.println("Ultrasonic Music");
  display.println("Ready!");
  display.display();
}

void loop() {
  // Trigger ultrasonic sensor
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo time (timeout after 30ms for ~5m max range)
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // Calculate distance in cm (speed of sound = 343 m/s = 0.0343 cm/µs)
  int distance = duration * 0.0343 / 2;

  // Only play if object is within range (and valid reading)
  if (distance > 0 && distance >= MIN_DISTANCE && distance <= MAX_DISTANCE) {
    // Constrain and map distance to note index (0-7)
    distance = constrain(distance, MIN_DISTANCE, MAX_DISTANCE);
    int noteIndex = map(distance, MIN_DISTANCE, MAX_DISTANCE, 0, numNotes - 1);

    // Get current note frequency and name
    int frequency = noteFreqs[noteIndex];
    const char* noteName = noteNames[noteIndex];

    // Play the tone on buzzer
    tone(BUZZER_PIN, frequency);

    // Update OLED display
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(true);

    // Title
    display.setCursor(0, 0);
    display.println("Ultrasonic Music");
    display.println("===============");
    display.println("");

    // Display current note (large)
    display.setTextSize(3);
    display.setCursor(40, 16);
    display.println(noteName);

    // Display frequency and distance
    display.setTextSize(1);
    display.setCursor(0, 40);
    display.print("Freq: ");
    display.print(frequency);
    display.println(" Hz");

    display.print("Dist: ");
    display.print(distance);
    display.println(" cm");

    // Draw distance bar
    int barWidth = map(distance, MIN_DISTANCE, MAX_DISTANCE, 0, 128);
    display.fillRect(0, 62, barWidth, 2, true);

    // Update display
    display.display();

    // Debug output
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.print(" cm | Note: ");
    Serial.print(noteName);
    Serial.print(" | Freq: ");
    Serial.print(frequency);
    Serial.println(" Hz");
  } else {
    // No object detected or out of range - mute buzzer
    noTone(BUZZER_PIN);

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(true);
    display.setCursor(0, 0);
    display.println("Ultrasonic Music");
    display.println("===============");
    display.println("");
    display.setTextSize(2);
    display.setCursor(10, 25);

    // Show message based on distance
    if (distance == 0 || distance > MAX_DISTANCE) {
      display.println("Too Far");
    } else {
      display.println("Too Close");
    }

    display.setTextSize(1);
    display.setCursor(0, 50);
    display.print("Range: ");
    display.print(MIN_DISTANCE);
    display.print("-");
    display.print(MAX_DISTANCE);
    display.println(" cm");
    display.display();

    Serial.print("Out of range - Distance: ");
    Serial.print(distance);
    Serial.println(" cm - buzzer muted");
  }

  delay(50); // Small delay for stability
}
