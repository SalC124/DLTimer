#line 1 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/DLTimer.ino"
#include <Adafruit_DotStar.h>
#include <Arduino.h>

// Adafruit_DotStar strip(DOTSTAR_NUM, PIN_DOTSTAR_DATA, PIN_DOTSTAR_CLK, DOTSTAR_BRG);


#line 7 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/DLTimer.ino"
void setup();
#line 14 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/DLTimer.ino"
void loop();
#line 7 "/home/saltcal/Code/School/26-27/Engineering/Mean-time/DLTimer/DLTimer.ino"
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  // strip.begin();
  // strip.show();

}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(125);
  digitalWrite(LED_BUILTIN, LOW);
  delay(375);
}

