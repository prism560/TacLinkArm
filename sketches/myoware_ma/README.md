# myoware_ma
- 배선: MyoWare(2) ENV → A0(전완 굴곡근), VIN → Nano 5V, GND 공통, REF는 보드 위 스냅(연장선 없음), 노트북 배터리 전원
- 동작: 10ms(100Hz)마다 A0을 읽어 링버퍼로 최근 N=10개 이동평균을 계산, `raw:<값>,avg:<값>` 출력, 115200 baud(Serial Plotter용)
- 결과(2026-12-07): 지연 절반 약 40ms·최고점 90ms(예측 45·90ms), 쉼 떨림은 0.6~0.7배로만 줄어듦 — [notes/dsp_sampling.md](../../notes/dsp_sampling.md) 8절
