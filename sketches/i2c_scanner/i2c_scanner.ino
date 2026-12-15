#include <Wire.h>                 // I2C 라이브러리

void setup() {
  Serial.begin(9600);
  Wire.begin();                   // Nano가 주소를 부르는 쪽(컨트롤러)이 됨
  Wire.setWireTimeout(3000, true); // 배선이 잘못돼도 멈추지 않게
}

void loop() {
  int found = 0;
  Serial.println("Scanning...");

  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);       // 이 주소를 부름
    if (Wire.endTransmission() == 0) {  // 0 = 대답(ACK)이 옴
      Serial.print("Found: 0x");
      if (addr < 16) Serial.print("0");
      Serial.println(addr, HEX);
      found++;
    }
  }
  Serial.print("Total: ");
  Serial.println(found);
  Serial.println();
  delay(3000);                          // 3초마다 반복
}