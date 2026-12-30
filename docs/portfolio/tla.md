# TacLinkArm V1

> 작성 중인 페이지입니다. S1(2026-09 ~ 12) 기준이며, 폐루프는 아직 완성 전입니다.

## 1. 한 줄 요약

근육 신호(sEMG)로 로봇 그리퍼를 움직이고, 그리퍼가 느낀 압력을 진동으로 사용자에게 돌려주는 원격조작 로봇팔입니다.

(영상: 폐루프 동작 후 추가)

## 2. 문제와 이유

로봇은 아직 인간처럼 잘 만지고 손가락 끝을 느끼고 세밀한 움직임을 구사하지 못합니다. 로봇도 인간 이상의 능력으로 "보고 듣는" 것을 넘어서 "만지고 느끼는" 것이 가능해야 합니다. 이 프로젝트는 로봇의 촉각의 입력과 피드백을 구축해서 효과를 실험을 통해 확인해보려고 합니다.

**연구 질문:** 힘·촉각 정보를 더하면, 사람이 조작하든 로봇이 배우든 파지가 얼마나 좋아지는가?

**V1의 성공 기준:** "근육 신호 → 그리퍼 → 압력 → 진동"이 처음부터 끝까지 끊김 없이 동작하는 것.

## 3. 내 역할

전자전기공학부 학부생의 단독 홈랩 프로젝트입니다.

| 가져다 쓴 것 | 직접 한 것 |
|---|---|
| MyoWare 2.0, INA219, DRV2605L 모듈 | 부품 선정, 헤더 납땜과 재작업, 배선 |
| SG90 평행 그리퍼 모델(Printables 1871958, CC BY 4.0) | 모델 선정, 부품 분할과 출력 설정 |
| Arduino 기본 라이브러리 | 이동평균 필터 클래스(EnvFilter), 센서 읽기·매핑 스케치 |
| | 예측 후 실측, 결과 기록 |

코드 리뷰, 디버깅, 문서 정리에는 AI를 보조 도구로 썼습니다.

## 4. 시스템 구성도

```
[입력]                  [처리]                   [출력]

전완 근육 2채널
MyoWare 2.0 x2  ---->  Arduino Nano  ---------->  SG90 서보 그리퍼
                       평활, 임계값·비례 제어            |
                            ^                          | 물체를 쥠
                            |                          v
                            +----------------  FSR 402 (압력)
                            |                  INA219 (모터 전류)
                            v
                       DRV2605L  ------------->  LRA 진동 -> 사용자
```

| 구간 | 상태 (2026-12) |
|---|---|
| 근육 신호 읽기(2채널) | 동작 확인 |
| 압력 → 서보 각도 | 동작 확인 |
| INA219·DRV2605L 통신 | I2C 주소 0x40·0x5A 확인 |
| 그리퍼 | 출력 준비 완료, 출력 전 |
| 근육 신호 → 그리퍼, 압력 → 진동 | 예정 |

## 5. 설계 결정 3개

(작성 예정)

## 6. 제작

**부품:** 모듈은 모두 기성품입니다(MyoWare 2.0 ×2, INA219, DRV2605L, FSR 402, SG90 ×2, LRA, Arduino Nano). 구매 목록과 가격은 [BoM](https://github.com/prism560/TacLinkArm/blob/main/BoM.md)에 있습니다.

**납땜:** 모듈 4개에 핀 헤더를 직접 납땜했고, 3개는 한 번 다시 했습니다(8칸). 기록: [notes/soldering.md](https://github.com/prism560/TacLinkArm/blob/main/notes/soldering.md)

**스케치:** 기능 하나에 폴더 하나씩 만들고, 폴더마다 README(배선·동작·결과)를 두었습니다.

| 스케치 | 하는 일 | 결과 |
|---|---|---|
| [fsr_led_map](https://github.com/prism560/TacLinkArm/tree/main/sketches/fsr_led_map) | FSR 압력 → LED 밝기 | 실측 범위 0~988 |
| [fsr_servo](https://github.com/prism560/TacLinkArm/tree/main/sketches/fsr_servo) | FSR 압력 → 서보 각도 | 0→180° 연속 이동 |
| [myoware_2ch](https://github.com/prism560/TacLinkArm/tree/main/sketches/myoware_2ch) | 근육 신호 2채널 동시 읽기 | 굽힘은 A0, 젖힘은 A1만 오름 |
| [myoware_ma](https://github.com/prism560/TacLinkArm/tree/main/sketches/myoware_ma) | 근육 신호 이동평균(N=10) | 지연 40·90ms |
| [i2c_scanner](https://github.com/prism560/TacLinkArm/tree/main/sketches/i2c_scanner) | I2C 장치 주소 찾기 | 0x40·0x5A |
| [cpp_basics2](https://github.com/prism560/TacLinkArm/tree/main/sketches/cpp_basics2) | 이동평균을 C++ 클래스로 | 객체 생성 시점 확인 |
| [env_filter](https://github.com/prism560/TacLinkArm/tree/main/sketches/env_filter) | 재사용용 필터 클래스 | 옛 코드와 출력 차이 0 |

**그리퍼:** Printables 1871958 SG90 평행 그리퍼(CC BY 4.0)를 골랐습니다. 형상은 고치지 않았고, STEP 파일에서 출력할 부품 6개만 남겨 슬라이스했습니다(벽 3, 채움 30%, 트리 서포트, 라프트 3층 → 2시간 7분, 57g). 출력은 2027-01-06입니다.
- 선정 이유·출력 설정: [notes/gripper_stl.md](https://github.com/prism560/TacLinkArm/blob/main/notes/gripper_stl.md)
- 슬라이스 화면: ![슬라이스 2h7m](../img/2026-12-15/gripper_slice_2h7m.png)

**사진:** [2채널 측정 화면](../img/2026-11-04/%EC%8A%A4%ED%81%AC%EB%A6%B0%EC%83%B7%202026-11-04%20233204.png) · [재납땜 후 배선](../img/2026-12-14/KakaoTalk_20261215_000243632.jpg)

## 7. 측정 결과

측정 전에 숫자를 먼저 예측하고, 실측과 비교했습니다. 100Hz는 10ms마다 한 번 읽는다는 뜻입니다.

| 항목 | 예측 | 실측 | 증거 |
|---|---|---|---|
| FSR 압력 범위 | 최대 466 (시뮬레이션) | 0~988 → `map()` 범위를 실측값으로 정함 | [fsr_led.md](https://github.com/prism560/TacLinkArm/blob/main/notes/fsr_led.md) |
| 근육 신호 1채널 (ENV) | — (첫 측정, 기준선) | 쉼 22\~25, 최대 60\~450, 포화 없음 | [캡처](../img/2026-11-02/%EC%8A%A4%ED%81%AC%EB%A6%B0%EC%83%B7%202026-11-02%20222234.png) |
| 근육 신호 2채널 분리 | — (첫 측정) | 굽힘은 A0, 젖힘은 A1만 크게 오름(반대 채널은 +10~30) | [myoware_2ch.md](https://github.com/prism560/TacLinkArm/blob/main/notes/myoware_2ch.md) |
| 이동평균 N=10 지연 | 절반 45ms, 최고점 90ms | 절반 약 40ms, 최고점 90ms | [캡처](../img/2026-12-07/myoware_ma_n10_1.png) · [dsp_sampling.md 8절](https://github.com/prism560/TacLinkArm/blob/main/notes/dsp_sampling.md) |
| 이동평균 N=10 쉼 떨림 | 1/√10 ≈ 0.32배 | 0.6~0.7배 (이웃 값끼리 비슷해서 덜 줄어듦) | 같은 노트 8절 |
| I2C 주소 | INA219 0x40, DRV2605L 0x5A | 0x5A는 바로, 0x40은 재납땜 후 → 각각 0x40·0x5A | [2개 동시](../img/2026-12-14/%EC%B5%9C%EC%A2%85%202%EA%B0%9C%20%EB%8F%99%EC%8B%9C%20%EC%A3%BC%EC%86%8C%20%EC%B6%94%EC%B6%9C.png) |
| INA219 재납땜 후 저항 | VCC–SDA ≈ 10kΩ, SCL–SDA ≈ 20kΩ | 예측과 일치, VCC–GND O.L(단락 없음) | [i2c.md 5절](https://github.com/prism560/TacLinkArm/blob/main/notes/i2c.md) |
| C++ 객체 수 | `objects: 0` | `objects: 2` (전역 객체는 setup() 전에 생성) | [cpp_basics2 README](https://github.com/prism560/TacLinkArm/tree/main/sketches/cpp_basics2) |
| EnvFilter vs 옛 코드 | 차이 0 | diff 항상 0.00 | [올라갈 때](../img/2026-12-22/env_filter_rise.png) · [내려올 때](../img/2026-12-22/env_filter_fall.png) |
| EnvFilter 창 크기 40 요청 | size 40 | size 25 (사전 지정 최대 25로 잘라 배열 밖 쓰기 방지) | [env_filter README](https://github.com/prism560/TacLinkArm/tree/main/sketches/env_filter) |

**정리:** 지연은 예측대로 나왔고(100ms 안쪽이라 그리퍼 제어에 쓸 수 있음), 노이즈 감소는 MyoWare ENV는 보드 안 아날로그 회로(증폭 → 정류 → 저역통과)를 거친 신호라 100Hz로 읽은 이웃 값끼리 이미 비슷해서 이론보다 작았습니다. 예측이 틀린 곳(FSR 범위, 객체 수, 창 크기)에서 코드나 설정을 바꾸고 몰랐던 점 또는 부족한 점을 채웠습니다.

## 8. 실패와 수정

**1. 핀 헤더를 거꾸로 납땜 (10-21 → 10-29·11-03)**
- 증상: 점퍼가 끝까지 안 들어감. 체결 MyoWare 0/3·1/3, INA219 2/6
- 원인: 헤더의 긴 쪽을 구멍에 넣고 납땜함. MyoWare(1)은 1차 재작업에서 헤더가 전극 면(피부 쪽)으로 나옴
- 수정: 헤더를 잘라 핀을 하나씩 뽑고, 부품을 어떻게 쓸지 보고 면을 정해 다시 납땜(MyoWare는 스냅 반대면, INA219는 아랫면) → 3/3, 3/3, 6/6 통전
- 배운 점: '짧은 쪽을 구멍에'만으로는 부족하다. 부품이 나중에 어디에 닿고 어디에 꽂히는지부터 정하고 납땜해야 한다.
- 증거: [notes/soldering.md 재작업 기록](https://github.com/prism560/TacLinkArm/blob/main/notes/soldering.md)

**2. INA219 SDA 냉납땜 (12-10 → 12-14)**
- 증상: 같은 배선에서 DRV2605L은 0x5A가 나오는데 INA219만 응답 없음
- 원인: 전원을 끄고 저항을 재니 VCC–SCL 9.99kΩ인데 VCC–SDA는 O.L → SDA 핀 납땜이 끊김(11-03 통전 확인 뒤 생김)
- 수정: SDA·GND를 칩 면에서 다시 납땜 → VCC–SDA ≈ 10kΩ → 0x40
- 배운 점: 납땜 후에 확인을 통전으로 끝내지 않고 풀업 저항값까지 재면, 전원 없이 I2C 납땜 불량을 찾을 수 있다.
- 증거: [수정 후 0x40](../img/2026-12-14/I2C%20Scanner%20%EB%82%A9%EB%95%9C%20%EC%98%A4%EB%A5%98%20%EC%88%98%EC%A0%95%20%ED%9B%84%20%EC%84%B1%EA%B3%B5.png) · [재납땜 사진](../img/2026-12-14/KakaoTalk_20261215_000243632_01.jpg) · [i2c.md 5절](https://github.com/prism560/TacLinkArm/blob/main/notes/i2c.md)

**3. 브레드보드 전원 레일 분리 (12-14)**
- 증상: 보드 하나씩은 응답하는데 둘을 같이 꽂으면 Total 0
- 원인: 830핀 브레드보드의 +/− 레일이 가운데에서 끊겨 있어, 보드 하나에 전원이 안 들어감
- 수정: 두 보드를 Nano 전원이 들어오는 같은 레일 구간에 꽂음 → 0x40·0x5A, Total 2
- 배운 점: 830핀 브레드보드의 +/− 레일이 가운데에서 끊겨 있는 줄 몰랐다. 새 브레드보드는 레일 양 끝을 먼저 멀티미터로 확인한다. '각각은 되는데 같이 하면 안 됨'이면 전원과 브레드보드를 의심한다.
- 증거: [2개 동시 0x40·0x5A](../img/2026-12-14/%EC%B5%9C%EC%A2%85%202%EA%B0%9C%20%EB%8F%99%EC%8B%9C%20%EC%A3%BC%EC%86%8C%20%EC%B6%94%EC%B6%9C.png) · [i2c.md 6절](https://github.com/prism560/TacLinkArm/blob/main/notes/i2c.md)

## 9. 한계와 다음 단계

(작성 예정)

## 10. 원본 파일 링크

- [GitHub 저장소](https://github.com/prism560/TacLinkArm)
