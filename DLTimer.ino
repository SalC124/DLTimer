#include <Arduino.h>

#include <avr/io.h>
#include <avr/interrupt.h>

#define SDI 13
#define CLK 8
#define LE 12

#define Q2 3
#define Q5 4
#define Q6 5
#define Q7 6

// volatile bc i dont trust the compiler to keep it in
volatile int8_t remainingMinutesTens = 0;
volatile int8_t remainingMinutesOnes = 0;

volatile int8_t remainingSecondsTens = 0;
volatile int8_t remainingSecondsOnes = 3;

volatile int8_t remainingCentosecondsTens = 0;
volatile int8_t remainingCentosecondsOnes = 0;

volatile bool blinkOn = false;
volatile uint8_t blinkCounter = 0;

enum TimerState { IDLE,
                  RUNNING,
                  STOPPED,
                  FINISHED };

volatile TimerState state = RUNNING;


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
  disableSlice(Q6);
  disableSlice(Q7);

  Serial.begin(9600);

  setupTimerB2();
}

void setupTimerB2() {
  // set compare/capture register for 10ms (2500 ticks * 4us)
  // 0..2500 == 0..=2500-1
  TCB2.CCMP = 2500 - 1;

  // set TCB2 to Periodic Interrupt Mode
  TCB2.CTRLB = TCB_CNTMODE_INT_gc;

  // enable compare/capture interrupt
  TCB2.INTCTRL = TCB_CAPT_bm;

  // select TCA clock (250kHz / 4us tick) and enable timer
  TCB2.CTRLA = TCB_CLKSEL_CLKTCA_gc | TCB_ENABLE_bm;
}

ISR(TCB2_INT_vect) {
  if (state == RUNNING) {
    if (remainingCentosecondsOnes == 0) {
      remainingCentosecondsOnes = 9;
      remainingCentosecondsTens--;
    } else {
      remainingCentosecondsOnes--;
    }

    if (remainingCentosecondsTens < 0) {
      remainingCentosecondsTens = 9;
      remainingSecondsOnes--;
    }

    if (remainingSecondsOnes < 0) {
      remainingSecondsOnes = 9;
      remainingSecondsTens--;
    }

    if (remainingSecondsTens < 0) {
      remainingSecondsTens = 5;
      remainingMinutesOnes--;
    }

    if (remainingMinutesOnes < 0) {
      remainingMinutesOnes = 9;
      remainingMinutesTens--;
    }

    if (remainingMinutesTens < 0) {
      remainingMinutesTens = 5;
      // nothing to cascade further
    }

    if (remainingMinutesTens
        + remainingMinutesOnes
        + remainingSecondsTens
        + remainingSecondsOnes
        + remainingCentosecondsTens
        + remainingCentosecondsOnes == 0) {
      state = FINISHED;
    }
  }
  if (state == FINISHED) {
    if (++blinkCounter >= 50) {
      blinkCounter = 0;
      blinkOn = !blinkOn;
    }
  }

  // clear the interrupt flag manually
  TCB2.INTFLAGS = TCB_CAPT_bm;
}

void loop() {
  Serial.println(state);
  cli();  // do NOT get interrupted here!
  int mt = remainingMinutesTens;
  int mo = remainingMinutesOnes;

  int st = remainingSecondsTens;
  int so = remainingSecondsOnes;

  int ct = remainingCentosecondsTens;
  int co = remainingCentosecondsOnes;
  sei();  // ok, you can interrupt me now.. :/

  if (state == RUNNING) {
    displayNumbers(mt, mo, st, so);
    displaySmallNumbers(ct, co);
  } else {
    if (blinkOn) {
      displayNumbers(mt, mo, st, so);
      displaySmallNumbers(ct, co);
    } else {
      disableSlice(Q2);
      disableSlice(Q5);
      disableSlice(Q6);
      disableSlice(Q7);
    }
  }
}


void displayNumbers(int HT, int HO, int MT, int MO) {
  disableSlice(Q7);  // from displaySmallNumbers()
  disableSlice(Q6);
  writeBits(numToBits(HT) | (0b11 << 10));
  enableSlice(Q2);

  delayMicroseconds(1500);

  disableSlice(Q2);
  writeBits(numToBits(HO));
  enableSlice(Q5);

  delayMicroseconds(1500);

  disableSlice(Q5);
  writeBits(numToSpecialBits(MT));
  enableSlice(Q5);

  delayMicroseconds(1500);

  disableSlice(Q5);
  writeBits(numToBits(MO));
  enableSlice(Q6);

  delayMicroseconds(1500);
}

void displaySmallNumbers(int tens, int ones) {
  disableSlice(Q6);  // from displayNumbers()
  disableSlice(Q7);
  writeBits(numToSpecialBits(tens));
  enableSlice(Q6);

  delayMicroseconds(1500);

  disableSlice(Q6);
  writeBits(numToBits(ones));
  enableSlice(Q7);

  delayMicroseconds(1500);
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
      o(temp, 1 + offset);
      o(temp, 2 + offset);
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
