#include "MovingAvg.h"

int MovingAvg::s_count = 0;   // static 변수는 .cpp에서 한 번만 정의

MovingAvg::MovingAvg(int pin) : _pin(pin), _idx(0), _sum(0), _filled(0) {
  for (int i = 0; i < N; i++) _buf[i] = 0;
  s_count++;
}

float MovingAvg::update() {
  int x = analogRead(_pin);
  _sum -= _buf[_idx];         // 가장 오래된 값 빼고
  _buf[_idx] = x;             // 새 값 넣고
  _sum += x;
  _idx = (_idx + 1) % N;      // 링버퍼 한 칸 전진
  if (_filled < N) _filled++;
  return (float)_sum / _filled;
}

int MovingAvg::count() { return s_count; }