#ifndef ENVFILTER_H
#define ENVFILTER_H
#include <Arduino.h>

class EnvFilter {
public:
  EnvFilter(int n);          // 창 크기 n (1~MAX_N, 벗어나면 잘라 맞춤)
  float update(int raw);     // 샘플 1개 넣고 이동평균 반환
  float get() const;         // 마지막 평균만 읽기 (계산 안 함)
  int size() const;          // 실제로 쓰는 창 크기
private:
  static const int MAX_N = 25;  // 내일 RMS 측정의 최대 N
  int _n;
  int _buf[MAX_N];              // 링버퍼 (정적 배열)
  int _idx;
  long _sum;
  float _out;
};
#endif