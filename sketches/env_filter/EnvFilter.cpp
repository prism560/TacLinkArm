#include "EnvFilter.h"

EnvFilter::EnvFilter(int n) : _idx(0), _sum(0), _out(0) {
  if (n < 1) n = 1;              // 범위 밖이면 잘라 맞춤
  if (n > MAX_N) n = MAX_N;      // 40 → 25 (배열 밖에 쓰지 않게)
  _n = n;
  for (int i = 0; i < MAX_N; i++) _buf[i] = 0;
}

float EnvFilter::update(int raw) {
  _sum -= _buf[_idx];            // 가장 오래된 값 빼고
  _buf[_idx] = raw;              // 새 값 넣고
  _sum += raw;
  _idx = (_idx + 1) % _n;        // N 대신 _n: 창 크기가 객체마다 다름
  _out = (float)_sum / _n;       // 옛 코드와 같이 항상 ÷N
  return _out;
}

float EnvFilter::get() const { return _out; }
int EnvFilter::size() const { return _n; }