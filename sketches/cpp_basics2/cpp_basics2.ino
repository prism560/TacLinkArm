#include "MovingAvg.h"

MovingAvg ch0(A0);   // 전역 객체 → setup()보다 먼저 생성자 실행
MovingAvg ch1(A1);

void setup() {
  Serial.begin(115200);
  Serial.print("objects: ");
  Serial.println(MovingAvg::count());
}

void loop() {
  Serial.print(ch0.update());
  Serial.print(",");
  Serial.println(ch1.update());
  delay(10);
}
