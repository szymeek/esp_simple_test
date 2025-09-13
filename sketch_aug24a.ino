// USB mode >> USB-OTG(TinyUSB)

#include <Arduino.h>
#include "USB.h"
#include "USBHIDKeyboard.h"

USBHIDKeyboard Keyboard;

void humanPause(int minMs, int maxMs) {
  // simple jittered pause between keystrokes
  int span = maxMs - minMs;
  int pause = minMs + (span > 0 ? (esp_random() % (span + 1)) : 0);
  delay(pause);
}

void typeHumanHello() {
  const char* text = "hello";
  for (const char* p = text; *p; ++p) {
    // Human-like delay between 90–220 ms per key
    humanPause(90, 220);
    Keyboard.print(*p);
  }
}

void setup() {
  USB.begin();
  Keyboard.begin();
  Serial.begin(115200);
  Serial.println("Ready. Send 'GO' to run sequence.");
}

void runSequence() {
  // 10-second countdown on Serial
  for (int i = 10; i >= 1; --i) {
    Serial.printf("Starting in %d...\n", i);
    delay(1000);
  }

  // Type 'u'
  Keyboard.print('u');

  // Wait 1 second
  delay(1000);

  // Type "hello" with human-like delays
  typeHumanHello();

  Serial.println("\nSequence done.");
}

void loop() {
  static String buf;
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (buf.length()) {
        String cmd = buf;
        buf = "";
        cmd.trim();
        cmd.toUpperCase();
        if (cmd == "GO") {
          runSequence();
        } else {
          Serial.print("Unknown cmd: ");
          Serial.println(cmd);
        }
      }
    } else {
      buf += c;
      if (buf.length() > 128) buf = "";
    }
  }
  delay(5);
}
