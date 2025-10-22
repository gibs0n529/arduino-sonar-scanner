#include <Servo.h>

// All pin assignment values
Servo myservo;
int button = 11;
int pot = A4;
int trig = 5;
int echo = 3;
int blueLED = 12;
int redLED = 13;

// Configuring pins to type and seeding the serial
void setup()
{
  pinMode(button, INPUT_PULLUP);
  pinMode(pot, INPUT);

  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  myservo.attach(6);

  pinMode(blueLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  Serial.begin(9600);
}

// Run sonar program
void loop()
{
  int potVal;
  int buttonState;
  float angle;
  
  potVal = analogRead(pot);
  angle = map(potVal, 0, 1023, 0, 180);
  myservo.write(angle);


  buttonState = digitalRead(button);
  handlePressed(buttonState);
}

// Check if button was pressed and light the distance lights accordingly
void handlePressed(int buttonState)
{
  if (buttonState == 0)
  {
    float distance = calcDistance();
    if (distance <= 20.0)
    {
      digitalWrite(redLED, HIGH);
      digitalWrite(blueLED, LOW);
    }
    else if (distance > 20.0)
    {
      digitalWrite(redLED, LOW);
      digitalWrite(blueLED, HIGH);
    }
  }
  else
  {
    digitalWrite(redLED, LOW);
    digitalWrite(blueLED, LOW);
  }
}

// Find the distance between the ultrasonic sensor and the object in front of it
float calcDistance()
{
  long duration;

  // Ensure there is no noise
  digitalWrite(trig, LOW);
  delay(10);

  // Send signal and allow echo to recieve it
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  duration = pulseIn(echo, HIGH);

  return duration * 0.017;
}