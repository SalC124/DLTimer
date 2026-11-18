#include <Arduino.h>

// Adafruit_DotStar strip(DOTSTAR_NUM, PIN_DOTSTAR_DATA, PIN_DOTSTAR_CLK,
//                        DOTSTAR_BRG);

#define SDI 13
#define CLK 8
#define LE  12

#define Q2 3
#define Q5 4
#define Q6 5
#define Q7 6

void setup() {
  pinMode(SDI, OUTPUT);
  pinMode(CLK, OUTPUT);
  pinMode(LE, OUTPUT);

  pinMode(Q2, OUTPUT);
  pinMode(Q5, OUTPUT);
  pinMode(Q6, OUTPUT);
  pinMode(Q7, OUTPUT);

  disableSlice(Q2);
  disableSlice(Q5);
  disableSlice(Q2);
  disableSlice(Q5);
  
  digitalWrite(LE, HIGH);

  // enableSlice(Q2);

  // // digitalWrite(LE, LOW);

  // // // 0
  // // // GFEDCBA
  // // // 
  // // digitalWrite(SDI, HIGH);

  // // // CLK's rising edge is when data is taken in
  // // digitalWrite(CLK, HIGH);
  // // delay(100);
  // // digitalWrite(CLK, LOW);
  // // delay(100);

  // // digitalWrite(CLK, HIGH);
  // // delay(100);
  // // digitalWrite(CLK, LOW);
  // // delay(100);

  // // digitalWrite(CLK, HIGH);
  // // delay(100);
  // // digitalWrite(CLK, LOW);
  // // delay(100);

  // // digitalWrite(CLK, HIGH);
  // // digitalWrite(CLK, LOW);

  // // digitalWrite(CLK, HIGH);
  // // delay(100);
  // // digitalWrite(CLK, LOW);
  // // delay(100);

  // // digitalWrite(CLK, HIGH);
  // // delay(100);
  // // digitalWrite(CLK, LOW);
  // // delay(100);

  // // digitalWrite(CLK, HIGH);
  // // delay(100);
  // // digitalWrite(CLK, LOW);
  // // delay(100);

  // // digitalWrite(SDI, LOW);
  // // digitalWrite(LE, HIGH);
  // // digitalWrite(LE, LOW);

  // // uint16_t zero = 0b0;
  
  // // writeBits(zero);

  // // enableSlice(Q2);
  // // disableSlice(Q2);

  // digitalWrite(LE, HIGH);
}

void loop() {
  displayNumbers(6, 7, 6, 7);
  displaySmallNumbers(4, 2);
}

void displayNumbers(int HT, int HO, int MT, int MO) {
  disableSlice(Q7); // from displaySmallNumbers()
  disableSlice(Q6);
  writeBits(numToBits(HT) | (0b11 << 10));
  enableSlice(Q2);
  
  delay(1);

  disableSlice(Q2);
  writeBits(numToBits(HO));
  enableSlice(Q5);

  delay(1);

  disableSlice(Q5);
  writeBits(numToSpecialBits(MT));
  enableSlice(Q5);

  delay(1);

  disableSlice(Q5);
  writeBits(numToBits(MO));
  enableSlice(Q6);

  delay(1);
}

void displaySmallNumbers(int tens, int ones) {
  disableSlice(Q6); // from displayNumbers()
  disableSlice(Q7);
  writeBits(numToSpecialBits(tens));
  enableSlice(Q6);
  
  delay(1);

  disableSlice(Q6);
  writeBits(numToBits(ones));
  enableSlice(Q7);

  delay(1);
}

void enableSlice(int pin) {
  digitalWrite(pin, LOW);
}

void disableSlice(int pin) {
  digitalWrite(pin, HIGH);
}

void writeBits(uint16_t data) {
  // takes in data when LOW
  digitalWrite(LE, LOW);
  
  for (int i = 15; i >= 0; i--) {
    // go from left (MSB) to right (LSB)
    /* |  i |   data   | output |
     * --------------------------
     * | 15 | 0b1010.. |  HIGH  |
     * |    |   ^      |        |
     * | 14 | 0b1010.. |  LOW   |
     * |    |    ^     |        |
     *           ...
     */
    // this means that OUT0 is 0b...0001
    // OUTX = 0b1 << X
    digitalWrite(SDI, (data >> i) & 0b1);
    
    digitalWrite(CLK, HIGH);
    digitalWrite(CLK, LOW);
  }

  // lock the output so ghosts cant haunt it
  digitalWrite(LE, HIGH);
}

uint16_t numToBitsHelper(int x, int offset) {
  uint16_t temp = 0b0;
  switch (x) {
    case 0:
      o(temp, 0 + offset);
      o(temp, 1 + offset);
      o(temp, 2 + offset);
      o(temp, 3 + offset);
      o(temp, 4 + offset);
      o(temp, 5 + offset);
      break;

    case 1:
      o(temp, 1);
      o(temp, 2);
      break;

    case 2:
      o(temp, 0 + offset);
      o(temp, 1 + offset);
      o(temp, 6 + offset);
      o(temp, 4 + offset);
      o(temp, 3 + offset);
      break;

    case 3:
      o(temp, 0 + offset);
      o(temp, 1 + offset);
      o(temp, 6 + offset);
      o(temp, 2 + offset);
      o(temp, 3 + offset);
      break;
    
    case 4:
      o(temp, 5 + offset);
      o(temp, 1 + offset);
      o(temp, 6 + offset);
      o(temp, 2 + offset);
      break;

    case 5:
      o(temp, 0 + offset);
      o(temp, 5 + offset);
      o(temp, 6 + offset);
      o(temp, 2 + offset);
      o(temp, 3 + offset);
      break;

    case 6:
      o(temp, 0 + offset);
      o(temp, 2 + offset);
      o(temp, 3 + offset);
      o(temp, 4 + offset);
      o(temp, 5 + offset);
      o(temp, 6 + offset);
      break;

    case 7:
      o(temp, 0 + offset);
      o(temp, 1 + offset);
      o(temp, 2 + offset);
      break;

    case 8:
      o(temp, 0 + offset);
      o(temp, 1 + offset);
      o(temp, 2 + offset);
      o(temp, 3 + offset);
      o(temp, 4 + offset);
      o(temp, 5 + offset);
      o(temp, 6 + offset);

      break;

    case 9:
      o(temp, 0 + offset);
      o(temp, 1 + offset);
      o(temp, 2 + offset);
      o(temp, 3 + offset);
      o(temp, 5 + offset);
      o(temp, 6 + offset);
      break;

    default:
      break;
    
  }

  return temp;
}

void o(uint16_t &bits, int x) {
  bits |= (0b1 << x);
}

uint16_t numToBits(int x) {
  return numToBitsHelper(x, 0);
}

uint16_t numToSpecialBits(int x) {
  return numToBitsHelper(x, 7);
}