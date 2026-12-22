// env_filter: 옛 링버퍼 코드(old)와 EnvFilter 클래스(new)를 같은 raw로 비교
// 배선: 5V → FSR → A0 → 10kΩ → GND (같은 레일 구간)
#include "EnvFilter.h"

const int N = 10;
const unsigned long T_MS = 10;   // 100Hz

// --- 옛 코드 (12-07 myoware_ma 그대로) ---
int buf[N];
int idx = 0;
long sum = 0;

// --- 새 클래스 ---
EnvFilter f(N);

unsigned long last = 0;

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < N; i++) buf[i] = 0;
}

void loop() {
  if (millis() - last < T_MS) return;
  last += T_MS;

  int raw = analogRead(A0);      // 한 번만 읽어서 둘 다에 넣음

  sum -= buf[idx];               // old
  buf[idx] = raw;
  sum += raw;
  idx = (idx + 1) % N;
  float oldAvg = (float)sum / N;

  float newAvg = f.update(raw);  // new

  Serial.print("raw:");   Serial.print(raw);
  Serial.print(",old:");  Serial.print(oldAvg);
  Serial.print(",new:");  Serial.print(newAvg);
  Serial.print(",diff:"); Serial.println(newAvg - oldAvg);
}