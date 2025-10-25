#include <LiquidCrystal.h>

LiquidCrystal lcd(10, 2, 3, 5, 6, 9);
String test;

int button = 11;
int buttonState = 0;
int redLED = 13;

void setup() {
  // put your setup code here, to run once:
  pinMode(button, INPUT_PULLUP);
  pinMode(redLED, OUTPUT);
  test = "Testing on/off!";
  lcd.begin(16,2);
  lcd.print(test);
  lcd.noDisplay();
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  int pressed = digitalRead(button);
  if (pressed == 0)
  {
    onPress();
  }
  Serial.println(buttonState);
}

void onPress()
{
  if (buttonState == 0)
  {
    buttonState = 1;
    digitalWrite(redLED, HIGH);
    lcd.display();
  }
  else
  {
    buttonState = 0;
    digitalWrite(redLED, LOW);
    lcd.noDisplay();
  }
}
