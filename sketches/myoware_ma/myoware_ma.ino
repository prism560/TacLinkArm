// MyoWare ENV 이동평균: A0 = MyoWare(2), 원신호(raw)와 이동평균(avg)을 Serial Plotter에 같이 출력
// 배선: VIN -> 5V, GND -> GND, ENV -> A0 / 측정 중 노트북은 배터리 모드

const int N = 10;              // 이동평균 창 크기(샘플 수) — 바꿔 가며 비교
const unsigned long T_MS = 10; // 샘플 간격 10ms = 100Hz

int buf[N];                    // 최근 N개 값(링버퍼)
int idx = 0;                   // 다음에 덮어쓸 위치
long sum = 0;                  // buf 안 값의 합
unsigned long last = 0;

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < N; i++) buf[i] = 0;
}

void loop() {
  if (millis() - last < T_MS) return;  // 일정한 간격으로만 샘플링
  last += T_MS;

  int raw = analogRead(A0);

  sum -= buf[idx];             // 가장 오래된 값을 빼고
  buf[idx] = raw;              // 새 값으로 바꾼 뒤
  sum += raw;                  // 합에 더함
  idx = (idx + 1) % N;

  float avg = (float)sum / N;

  Serial.print("raw:"); Serial.print(raw);
  Serial.print(",avg:"); Serial.println(avg);
}
