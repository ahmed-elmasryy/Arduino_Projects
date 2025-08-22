//Arduino Stopwatch With LCD Display 
//Author: Eng.Ahmed Elmasry  
//Date: 16/8/2025

//Explanation:
/*LCD displays a start message, the circuit contains 2 push buttons,
the user presses the start button to start counting time the this same button to pause 
and to continue presses it again, the other button comes to end the counting display the time then 
to start over press the start/pause button again */


//Components: 
//Arduino Uno - LCD 16*2 - 2 push buttons - buzzer - potentiometer 

//Connections: 

// include the library
#include <LiquidCrystal.h>

// Creates an LCD object. Parameters: (rs, enable, d4, d5, d6, d7)
LiquidCrystal lcd(11, 12, 4, 5, 6, 7);

void setup() {
  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);

  // Clears the LCD screen
  lcd.clear();
  Serial.begin(9600);
}

void loop() {
  // Print a message to the LCD.
  lcd.print(" Hello world!");

  // set the cursor to column 0, line 1
  // (note: line 1 is the second row, since counting begins with 0):
  lcd.setCursor(0, 1);
  // Print a message to the LCD.
  lcd.print(" LCD Tutorial");
 }