
/* Using FSR to switch on and off LEDs, when LED on, it blinks and fade.*/

// initialize variables
int sensorValue = 0;
int sensorPin = A0;
int LEDpin_nose = 2;
int LEDpin_eyes = 3;
int baseline = 0;            // baseline value for idle (no press)
int thresholds = 20;          // how much above baseline counts as a press
// change this number if a higher or lower threshold is needed

int LED_minBrightness = 0;    // Minimum brightness for oscillating LED (0-255)
int LED_maxBrightness = 150;  // Maximum brightness for oscillating LED (0-255)
int LED_oscillationTime = 1000; // Time for one complete oscillation (milliseconds)


void setup() {
  // initialize serial communication:
  Serial.begin(9600);
  pinMode(LEDpin_nose, OUTPUT);
  pinMode(LEDpin_eyes, OUTPUT);

// Take multiple readings to establish a stable baseline
  long sum = 0;
  for (int i = 0; i < 20; i++) {
    sum += analogRead(sensorPin);
    delay(10);
  }
  baseline = sum / 20;  // average baseline
  Serial.print("Baseline set to: ");
  Serial.println(baseline);
}
void loop() {
// Read the FSR value
  sensorValue = analogRead(sensorPin);

  // Check if the pressure is above the threshold
  if (sensorValue > baseline + thresholds) {
    // If pressed, make LEDs oscillate
  int led_brightness = oscillate(LED_minBrightness, LED_maxBrightness, LED_oscillationTime);
  analogWrite(LEDpin_nose, led_brightness);
  analogWrite(LEDpin_eyes, led_brightness);
  } else {
    // If not pressed, turn LEDs off
    analogWrite(LEDpin_nose, 0);
    analogWrite(LEDpin_eyes, 0);
 
  }


  // delay between readings:
  delay(50);
}


// Function to calculate oscillating values
// Uses sine wave mathematics to create smooth fading
// minVal = minimum brightness level
// maxVal = maximum brightness level
// oscillationTime = how long one complete fade cycle takes
int oscillate(int minVal, int maxVal, int oscillationTime) {
  // Calculate current position in oscillation cycle (0.0 to 1.0)
  float cyclePosition = (millis() % oscillationTime) / (float)oscillationTime;
  
  // Calculate sine value (-1 to 1) for current cycle position
  float sineValue = sin(cyclePosition * 2 * PI);

  // Map sine wave (-1 to 1) to desired range (minVal to maxVal)
  // Because the map function only returns integers, the value is multiplied by 1000
  int brightness = map(sineValue * 1000, -1000, 1000, minVal, maxVal);
  
  // Output the value
  return brightness;


}
