//Micheal Elrod-Mocek 10/02/24

#include <avr/io.h>
#include <avr/interrupt.h>

void setup() {
    // Disable global interrupts during setup
  cli();  

  // Configure Timer1 (16-bit timer) for 1 Hz (1-second interval)
  
  // Set Timer1 to CTC (Clear Timer on Compare Match) mode
  TCCR1A = 0;              // Set entire TCCR1A register to 0
  TCCR1B = 0;              // Same for TCCR1B
  TCCR1B |= (1 << WGM12);  // Configure timer to CTC mode

  // Set compare match register for 1 Hz
  OCR1A = 15624;           // (16MHz / (1024 prescaler * 1Hz)) - 1 = 15624

  // Set the prescaler to 1024 (timer clock speed divider)
  TCCR1B |= (1 << CS12) | (1 << CS10); 

  // Enable timer compare interrupt for Timer1
  TIMSK1 |= (1 << OCIE1A);

  // Enable global interrupts
  sei();
  // Initialize pin modes and set initial states
  
  // Pins 0 and 1 are NA (Not Applicable), typically used for Serial communication.
  // No configuration needed for these pins in this context.

  // Pin 2: Load B, set to HIGH
  pinMode(2, OUTPUT);
  digitalWrite(2, HIGH);

  // Pin 3: Clear B, set to LOW
  pinMode(3, OUTPUT);
  digitalWrite(3, LOW);

  // Pin 4: Inc B, set to HIGH
  pinMode(4, OUTPUT);
  digitalWrite(4, HIGH);

  // Pin 5: Dec B, set to HIGH
  pinMode(5, OUTPUT);
  digitalWrite(5, HIGH);

  // Pin 6: Load A, set to HIGH
  pinMode(6, OUTPUT);
  digitalWrite(6, HIGH);

  // Pin 7: Clear A, set to LOW
  pinMode(7, OUTPUT);
  digitalWrite(7, LOW);

  // Pin 8: Inc A, set to HIGH
  pinMode(8, OUTPUT);
  digitalWrite(8, HIGH);

  // Pin 9: Dec A, set to HIGH
  pinMode(9, OUTPUT);
  digitalWrite(9, HIGH);

  // Pin 10: B Select, set to LOW
  pinMode(10, OUTPUT);
  digitalWrite(10, LOW);

  // Pin 11: Not B Select, set to HIGH
  pinMode(11, OUTPUT);
  digitalWrite(11, HIGH);

  // Pin 12: Out B, set to HIGH
  pinMode(12, OUTPUT);
  digitalWrite(12, HIGH);

  // Pin 13: Out A, set to HIGH
  pinMode(13, OUTPUT);
  digitalWrite(13, HIGH);

  // Analog pins used as digital pins (A0 to A5)
  // Pin 14 (A0): C IN, set to LOW
  pinMode(A0, OUTPUT);
  digitalWrite(A0, LOW);

  // Pin 15 (A1): Out OR, set to LOW
  pinMode(A1, OUTPUT);
  digitalWrite(A1, LOW);

  // Pin 16 (A2): Out AND, set to HIGH
  pinMode(A2, OUTPUT);
  digitalWrite(A2, HIGH);

  // Pin 17 (A3): Out ADD, set to HIGH
  pinMode(A3, OUTPUT);
  digitalWrite(A3, HIGH);

  // Pin 18 (A3): Out CLOCK, set to HIGH
  pinMode(A4, OUTPUT);
  digitalWrite(A4, HIGH);

  // Pin 19 (A5): Out BUFF, set to HIGH
  pinMode(A5, OUTPUT);
  digitalWrite(A5, HIGH);

  // Start serial communication
  Serial.begin(9600);
}

void loop() {
  // Check if any data is available on the serial port
  if (Serial.available() > 0) {
    // Read the incoming serial data
    String command = Serial.readStringUntil('\n');
    command.trim();  // Remove any leading/trailing whitespace or newlines

    // Handle the received instruction
    if (command.equals("INCB")) {
      generateLowPulse(4);  // Inc B on pin 4
    } else if (command.equals("DECB")) {
      generateLowPulse(5);  // Dec B on pin 5
    } else if (command.equals("CLRB")) {
      generateHighPulse(3);  // Clear B on pin 3
    } else if (command.equals("INCA")) {
      generateLowPulse(8);  // Inc A on pin 8
    } else if (command.equals("DECA")) {
      generateLowPulse(9);  // Dec A on pin 9
    } else if (command.equals("CLRA")) {
      generateHighPulse(7);  // Clear A on pin 7
    } else if (command.equals("LDBADD")) {
      LoadRegB(A3);
    } else if (command.equals("LDBA")) {
      LoadRegB(13);
    } else if (command.equals("LDBB")) {
      LoadRegB(12);
    } else if (command.equals("LDBAND")) {
      LoadRegB(A2);
    } else if (command.equals("LDAADD")) {
      LoadRegA(A3);
    } else if (command.equals("LDAA")) {
      LoadRegA(13);
    } else if (command.equals("LDAB")) {
      LoadRegA(12);
    } else if (command.equals("LDAAND")) {
      LoadRegA(A2);
    } else {
      Serial.println("Invalid Instruction");
    }
  }
}

// Function to generate a LOW pulse on the specified pin
void generateLowPulse(int pin) {
  digitalWrite(pin, HIGH);  // Ensure the pin is HIGH initially
  delay(1);                // Short delay to ensure stability
  digitalWrite(pin, LOW);   // Generate the LOW pulse
  delay(1);               // Pulse duration (1 ms)
  digitalWrite(pin, HIGH);  // Set the pin back to HIGH
}

// Function to generate a HIGH pulse on the specified pin
void generateHighPulse(int pin) {
  digitalWrite(pin, LOW);   // Ensure the pin is LOW initially
  delay(1);                // Short delay to ensure stability
  digitalWrite(pin, HIGH);  // Generate the HIGH pulse
  delay(1);               // Pulse duration (1 ms)
  digitalWrite(pin, LOW);   // Set the pin back to LOW
}

// Function to Load Register B
void LoadRegB(int pin) {
  // Hold the passed pin LOW
  digitalWrite(pin, LOW);
  digitalWrite(A4, LOW);
  digitalWrite(A5, LOW);
  delay(1);  // Small delay for stability

  // Pulse Load B pin (pin 2) LOW
  digitalWrite(2, LOW);
  delay(1);
  digitalWrite(2, HIGH);
  delay(1);

  // Set the passed pin HIGH again
  digitalWrite(A5, HIGH);
  digitalWrite(A4, HIGH);
  digitalWrite(pin, HIGH);  
}

// Function to Load Register B
void LoadRegA(int pin) {
  // Hold the passed pin LOW
  digitalWrite(pin, LOW);
  digitalWrite(A4, LOW);
  digitalWrite(A5, LOW);
  delay(1);  // Small delay for stability

  // Pulse Load B pin (pin 2) LOW
  digitalWrite(6, LOW);
  delay(1);
  digitalWrite(6, HIGH);
  delay(1);

  // Set the passed pin HIGH again
  digitalWrite(A5, HIGH);
  digitalWrite(A4, HIGH);
  digitalWrite(pin, HIGH);  
}

ISR(TIMER1_COMPA_vect) {
  //generateLowPulse(8);
}