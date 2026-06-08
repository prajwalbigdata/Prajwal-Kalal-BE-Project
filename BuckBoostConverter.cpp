// Buck-Boost Converter Voltage Regulation

const int pwmPin = 9;          // PWM output to gate driver
const int voltagePin = A0;     // Voltage feedback input

float Vref = 12.0;             // Desired output voltage (V)
float Kp = 10.0;               // Proportional gain

int dutyCycle = 128;           // Initial PWM duty cycle (0-255)

void setup() {
  pinMode(pwmPin, OUTPUT);
  Serial.begin(9600);

  // Set PWM frequency on Pin 9 (~31 kHz)
  TCCR1B = TCCR1B & 0b11111000 | 0x01;
}

void loop() {

  // Read feedback voltage
  int adcValue = analogRead(voltagePin);

  // Convert ADC reading to actual voltage
  // Assuming 5V reference and voltage divider scaling
  float Vout = (adcValue * 5.0 / 1023.0) * 5.0;

  // Calculate error
  float error = Vref - Vout;

  // Proportional control
  dutyCycle += (int)(Kp * error);

  // Limit duty cycle
  dutyCycle = constrain(dutyCycle, 0, 255);

  // Generate PWM
  analogWrite(pwmPin, dutyCycle);

  // Monitor values
  Serial.print("Vout: ");
  Serial.print(Vout);
  Serial.print(" V  Duty: ");
  Serial.println(dutyCycle);

  delay(50);
}