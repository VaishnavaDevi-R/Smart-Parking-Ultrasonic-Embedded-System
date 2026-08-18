#include <Arduino.h>

// ==========================================
// SMART PARKING SYSTEM
// ESP32 + 4 HC-SR04 Ultrasonic Sensors
// ==========================================

#define TOTAL_SLOTS 4

// -----------------------------
// Ultrasonic Sensor Pins
// -----------------------------

const int TRIG_PINS[TOTAL_SLOTS] = {
  5, 16, 27, 25
};

const int ECHO_PINS[TOTAL_SLOTS] = {
  17, 4, 26, 33
};

// -----------------------------
// LED Pins
// Green = FREE
// Red   = OCCUPIED
// -----------------------------

const int GREEN_LEDS[TOTAL_SLOTS] = {
  12, 14, 32, 15
};

const int RED_LEDS[TOTAL_SLOTS] = {
  2, 13, 23, 18
};

// -----------------------------
// Buzzer
// -----------------------------

const int BUZZER_PIN = 19;

// -----------------------------
// Parking Threshold
// -----------------------------

const float OCCUPIED_THRESHOLD = 35.0;

// -----------------------------
// Variables
// -----------------------------

float distanceCM[TOTAL_SLOTS];

bool slotOccupied[TOTAL_SLOTS];


// ==========================================
// READ ULTRASONIC DISTANCE
// ==========================================

float readDistance(int trigPin, int echoPin)
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  // Invalid reading
  if (duration == 0)
  {
    return 999.0;
  }

  // Distance calculation
  float distance = (duration * 0.0343) / 2.0;

  return distance;
}


// ==========================================
// UPDATE LED STATUS
// ==========================================

void updateLED(int slot)
{
  if (slotOccupied[slot])
  {
    // OCCUPIED
    digitalWrite(GREEN_LEDS[slot], LOW);
    digitalWrite(RED_LEDS[slot], HIGH);
  }
  else
  {
    // FREE
    digitalWrite(GREEN_LEDS[slot], HIGH);
    digitalWrite(RED_LEDS[slot], LOW);
  }
}


// ==========================================
// COUNT AVAILABLE SLOTS
// ==========================================

int getAvailableSlots()
{
  int available = 0;

  for (int i = 0; i < TOTAL_SLOTS; i++)
  {
    if (!slotOccupied[i])
    {
      available++;
    }
  }

  return available;
}


// ==========================================
// PRINT PARKING STATUS
// ==========================================

void printStatus(int available)
{
  Serial.println();
  Serial.println("================================");
  Serial.println("       SMART PARKING SYSTEM");
  Serial.println("================================");

  for (int i = 0; i < TOTAL_SLOTS; i++)
  {
    Serial.print("Slot ");
    Serial.print(i + 1);

    Serial.print(" | Distance: ");
    Serial.print(distanceCM[i], 1);
    Serial.print(" cm");

    Serial.print(" | Status: ");

    if (slotOccupied[i])
    {
      Serial.println("OCCUPIED");
    }
    else
    {
      Serial.println("FREE");
    }
  }

  Serial.println("--------------------------------");

  Serial.print("Available Slots: ");
  Serial.print(available);
  Serial.println(" / 4");

  if (available == 0)
  {
    Serial.println("STATUS: PARKING FULL");
    Serial.println("BUZZER: ON");
  }
  else
  {
    Serial.println("STATUS: SPACE AVAILABLE");
    Serial.println("BUZZER: OFF");
  }

  Serial.println("================================");
}


// ==========================================
// SETUP
// ==========================================

void setup()
{
  Serial.begin(115200);

  // Configure sensors and LEDs
  for (int i = 0; i < TOTAL_SLOTS; i++)
  {
    pinMode(TRIG_PINS[i], OUTPUT);
    pinMode(ECHO_PINS[i], INPUT);

    pinMode(GREEN_LEDS[i], OUTPUT);
    pinMode(RED_LEDS[i], OUTPUT);

    digitalWrite(TRIG_PINS[i], LOW);

    // Initially all slots are free
    slotOccupied[i] = false;

    updateLED(i);
  }

  // Buzzer
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println();
  Serial.println("********************************");
  Serial.println("   SMART PARKING SYSTEM");
  Serial.println("        ESP32 READY");
  Serial.println("********************************");
  Serial.println();

  delay(1000);
}


// ==========================================
// MAIN LOOP
// ==========================================

void loop()
{
  // Read all four sensors
  for (int i = 0; i < TOTAL_SLOTS; i++)
  {
    distanceCM[i] = readDistance(
      TRIG_PINS[i],
      ECHO_PINS[i]
    );

    // Determine parking status
    if (distanceCM[i] < OCCUPIED_THRESHOLD)
    {
      slotOccupied[i] = true;
    }
    else
    {
      slotOccupied[i] = false;
    }

    // Update LEDs
    updateLED(i);

    // Small delay between ultrasonic sensors
    delay(60);
  }

  // Calculate available slots
  int available = getAvailableSlots();

  // Parking full alert
  if (available == 0)
  {
    digitalWrite(BUZZER_PIN, HIGH);
  }
  else
  {
    digitalWrite(BUZZER_PIN, LOW);
  }

  // Show results
  printStatus(available);

  delay(1000);
}