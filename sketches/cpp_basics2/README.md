# cpp_basics2
- 배선: 없음(Nano USB만 연결, A0·A1 비워 둠 → 잡음 값으로 확인). 파일 3개 — `MovingAvg.h`(선언), `MovingAvg.cpp`(정의), `cpp_basics2.ino`(사용)
- 동작: 12-07 myoware_ma의 링버퍼 이동평균(N=10)을 `MovingAvg` 클래스로 옮김. 생성자에서 버퍼 초기화 + static 카운터 +1, 전역 객체 ch0(A0)·ch1(A1)을 10ms마다 읽어 `avg0,avg1` 출력, 115200 baud
- 결과(2026-12-17): 첫 줄 `objects: 2`(예측 0 → 전역 객체는 setup() 전에 생성). loop() 안에 지역 객체를 넣자 count가 3, 4, 5…로 매 바퀴 증가 → 값을 기억할 객체는 전역에 둔다 — [notes/cpp_basics.md](../../notes/cpp_basics.md) 'C++ 입문 2'