#ifndef MOVINGAVG_H
#define MOVINGAVG_H
#include <Arduino.h>

class MovingAvg {
public:
  MovingAvg(int pin);       // 생성자: 객체가 만들어질 때 딱 한 번 실행
  float update();           // 샘플 1개 읽고 평균 반환
  static int count();       // 지금까지 만든 객체 수 (객체 없이 호출 가능)
private:
  static const int N = 10;  // 모든 객체 공통 상수
  static int s_count;       // 모든 객체가 공유하는 변수 단 1개
  int _pin;
  int _buf[N];
  int _idx;
  long _sum;
  int _filled;
};
#endif