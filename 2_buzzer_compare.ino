/*

Compare buzz sensor

Wire Connections
Component	Arduino Pin
Sound Sensor 1 A0	A0 (analog)
Sound Sensor 2 A0	A1 (analog)
Sound Sensor VCC	5V (or 3.3V)
Sound Sensor GND	GND
Buzzer 1 (+)	D9
Buzzer 1 (-)	GND
Buzzer 2 (+)	D10
Buzzer 2 (-)	GND

🔵 Important:
Use active buzzers (buzz when voltage HIGH).
If passive buzzer → you must use tone(pin, frequency) function.


📈 Serial Monitor Output Example
Result
Sensor1: 620 | Sensor2: 550
Sensor1 louder -> Buzzer1 ON
Sensor1: 480 | Sensor2: 700
Sensor2 louder -> Buzzer2 ON
Sensor1: 510 | Sensor2: 520
Both sensors similar -> No buzzer
Sensor 1 louder → Buzzer 1 rings.
Sensor 2 louder → Buzzer 2 rings.
Both similar → No buzzer.
  
*/

// Define pins
const int soundSensor1Pin = A0; // Sound Sensor 1 analog output connected to A0
const int soundSensor2Pin = A1; // Sound Sensor 2 analog output connected to A1

const int buzzer1Pin = 9;       // Buzzer 1 connected to D9
const int buzzer2Pin = 10;      // Buzzer 2 connected to D10

void setup() {
  Serial.begin(9600);

  pinMode(buzzer1Pin, OUTPUT);
  pinMode(buzzer2Pin, OUTPUT);

  Serial.println("System ready: Comparing two sound sensors.");
}

void loop() {
  // Read analog values from sound sensors
  int sensor1Value = analogRead(soundSensor1Pin);
  int sensor2Value = analogRead(soundSensor2Pin);

  // Print the readings
  Serial.print("Sensor1: ");
  Serial.print(sensor1Value);
  Serial.print(" | Sensor2: ");
  Serial.println(sensor2Value);

  // Compare values
  if (sensor1Value > sensor2Value + 50) {
    // Sensor 1 stronger => Activate Buzzer 1
    digitalWrite(buzzer1Pin, HIGH);
    digitalWrite(buzzer2Pin, LOW);
    Serial.println("Sensor1 louder -> Buzzer1 ON");
  }
  else if (sensor2Value > sensor1Value + 50) {
    // Sensor 2 stronger => Activate Buzzer 2
    digitalWrite(buzzer1Pin, LOW);
    digitalWrite(buzzer2Pin, HIGH);
    Serial.println("Sensor2 louder -> Buzzer2 ON");
  }
  else {
    // Almost same => Turn OFF both buzzers
    digitalWrite(buzzer1Pin, LOW);
    digitalWrite(buzzer2Pin, LOW);
    Serial.println("Both sensors similar -> No buzzer");
  }

  delay(200); // Adjust speed
}
