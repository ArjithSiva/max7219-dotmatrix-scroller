#include <LedControl.h>

#define DIN_PIN 12
#define CS_PIN 10
#define CLK_PIN 11

LedControl lc(DIN_PIN, CLK_PIN, CS_PIN, 1);

const char message[] = "HI ARJITH";

// 5x7 font for A-Z
const byte font[26][5] = {

  // A
  {0x7E, 0x11, 0x11, 0x11, 0x7E},

  // B
  {0x7F, 0x49, 0x49, 0x49, 0x36},

  // C
  {0x3E, 0x41, 0x41, 0x41, 0x22},

  // D
  {0x7F, 0x41, 0x41, 0x22, 0x1C},

  // E
  {0x7F, 0x49, 0x49, 0x49, 0x41},

  // F
  {0x7F, 0x09, 0x09, 0x09, 0x01},

  // G
  {0x3E, 0x41, 0x49, 0x49, 0x7A},

  // H
  {0x7F, 0x08, 0x08, 0x08, 0x7F},

  // I
  {0x00, 0x41, 0x7F, 0x41, 0x00},

  // J
  {0x20, 0x40, 0x41, 0x3F, 0x01},

  // K
  {0x7F, 0x08, 0x14, 0x22, 0x41},

  // L
  {0x7F, 0x40, 0x40, 0x40, 0x40},

  // M
  {0x7F, 0x02, 0x0C, 0x02, 0x7F},

  // N
  {0x7F, 0x04, 0x08, 0x10, 0x7F},

  // O
  {0x3E, 0x41, 0x41, 0x41, 0x3E},

  // P
  {0x7F, 0x09, 0x09, 0x09, 0x06},

  // Q
  {0x3E, 0x41, 0x51, 0x21, 0x5E},

  // R
  {0x7F, 0x09, 0x19, 0x29, 0x46},

  // S
  {0x46, 0x49, 0x49, 0x49, 0x31},

  // T
  {0x01, 0x01, 0x7F, 0x01, 0x01},

  // U
  {0x3F, 0x40, 0x40, 0x40, 0x3F},

  // V
  {0x1F, 0x20, 0x40, 0x20, 0x1F},

  // W
  {0x7F, 0x20, 0x18, 0x20, 0x7F},

  // X
  {0x63, 0x14, 0x08, 0x14, 0x63},

  // Y
  {0x07, 0x08, 0x70, 0x08, 0x07},

  // Z
  {0x61, 0x51, 0x49, 0x45, 0x43}
};


// This stores what should currently be displayed
byte displayData[8];


void updateDisplay() {

  for (int row = 0; row < 8; row++) {
    lc.setRow(0, row, displayData[row]);
  }
}


void shiftLeft(byte newColumn) {

  // Shift all existing columns left
  for (int row = 0; row < 8; row++) {

    displayData[row] = displayData[row] << 1;

    // Add new column on the right
    if (newColumn & (1 << row)) {
      displayData[row] |= 1;
    }
  }

  updateDisplay();
}


void scrollText() {

  // Start with empty display
  for (int row = 0; row < 8; row++) {
    displayData[row] = 0;
  }

  updateDisplay();

  // Scroll each character
  for (int i = 0; message[i] != '\0'; i++) {

    char c = message[i];

    // Space
    if (c == ' ') {

      shiftLeft(0);
      delay(100);

      shiftLeft(0);
      delay(100);

      continue;
    }

    // A-Z
    if (c >= 'A' && c <= 'Z') {

      int index = c - 'A';

      // Send the 5 columns of the character
      for (int col = 0; col < 5; col++) {

        shiftLeft(font[index][col]);

        delay(120);
      }

      // Blank column between characters
      shiftLeft(0);
      delay(120);
    }
  }

  // Push the final character completely off the screen
  for (int i = 0; i < 8; i++) {

    shiftLeft(0);

    delay(120);
  }
}


void setup() {

  lc.shutdown(0, false);

  lc.setIntensity(0, 8);

  lc.clearDisplay(0);

  for (int row = 0; row < 8; row++) {
    displayData[row] = 0;
  }
}


void loop() {

  scrollText();

  delay(500);
}