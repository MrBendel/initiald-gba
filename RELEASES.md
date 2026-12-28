# Initial D GBA Tour v0.8.1

[한국어 안내](#v081-한국어) · [Build guide](BUILDING.md) · [빌드 안내](BUILDING.ko.md) · [v0.8.0](#initial-d-gba-tour-v080)

## v0.8.1 English

### Music selection and battles

- Browse tracks with **L/R** without writing to Flash. **A** or **START** saves a changed selection once. **B** restores the saved track. Audio can still pause briefly during the actual save. [#4](https://github.com/bangooh/initiald-gba/issues/4)
- Fixed a black road and broken scanlines reproduced during a night race against Bunta on Usui. When a frame runs late, the game reuses the last complete road and lighting data. Chase-view battles spread distant scenery updates across frames. [#6](https://github.com/bangooh/initiald-gba/issues/6)
- Rivals in chase view follow sharp turns more smoothly. The camera now accounts for the side of the car visible during a pass and adjusts front and rear tire contact at close range. All 35 models use the shared 53-pose set. Mountain backgrounds and road surfaces have more texture variation.

### Upgrading from v0.8.0

This version includes the earlier VBA Next audio fix, night headlight changes and driver-name plates. Back up your in-game save, use **Flash 128 KiB** and boot the new build from power-on. Avoid loading emulator states made with an earlier ROM.

## v0.8.1 한국어

### 선곡과 대전

- **L/R**로 곡을 넘길 때는 저장하지 않습니다. 곡이 바뀐 상태에서 **A**나 **START**를 눌러 확정하면 한 번만 저장합니다. **B**를 누르면 이전 곡으로 돌아갑니다. 실제 저장 중에는 소리가 잠시 멈출 수 있습니다. [#4](https://github.com/bangooh/initiald-gba/issues/4)
- 우스이 야간 분타전에서 도로가 검게 변하고 가로줄이 생기던 현상을 수정했습니다. 새 화면 준비가 늦어지면 직전 프레임의 도로와 조명 정보를 다시 사용합니다. 리어뷰 대전에서는 원경 계산을 여러 프레임에 나눠 처리합니다. [#6](https://github.com/bangooh/initiald-gba/issues/6)
- 리어뷰에서 급회전할 때 상대차 방향이 더 부드럽게 바뀝니다. 추월할 때 보이는 차체 측면과 근거리 전후륜의 접지 위치도 조정했습니다. 35차종 모두 기존 53방향 원화를 사용합니다. 산악 배경과 노면의 반복 무늬도 다양하게 바꿨습니다.

### v0.8.0에서 업데이트할 때

이전 main에 반영된 VBA Next 오디오 수정, 야간 헤드라이트 보정과 드라이버 이름 번호판도 포함합니다. 게임 내 세이브를 백업하고 **Flash 128 KiB**로 설정한 뒤 전원을 켜서 시작하세요. 이전 ROM에서 만든 에뮬레이터 상태 저장은 불러오지 마세요.

## Verification / 검증

| Check / 항목 | Result / 결과 |
| --- | --- |
| mGBA 0.10.5 time trials / 타임어택 | 9 courses × 2 directions × 2 views · 439,036 frames · 0 drops · 0 repeated screens |
| Save and ghost loading / 기록·고스트 불러오기 | 144/144 cold boots across v0.8.1 and both earlier builds, in both directions |
| Usui night battle / 우스이 야간 대전 | 1,248 input variations · 67,392 frames · black-road cases 278 → 0 · repeated frames 546 → 176 |
| mGBA 0.10.5 and VBA Next 1.0.2 audio / 주행 오디오 | 36 × 600 ticks per core · 0 silent frames · 0 buffer underruns |

The remaining 176 repeated frames held the previous screen intact. The separate second-race loading glitch was not reproduced. The tests cover emulators only. [Audio on hardware](https://github.com/bangooh/initiald-gba/issues/2) and [Supercard SD](https://github.com/bangooh/initiald-gba/issues/3) remain open.

남은 화면 반복 176회는 직전 정상 화면과 픽셀이 모두 일치했습니다. 별도로 제보된 두 번째 레이스 로딩 오류는 재현되지 않았습니다. 위 수치는 에뮬레이터에서 측정했습니다. [실기 음향](https://github.com/bangooh/initiald-gba/issues/2)과 [Supercard SD](https://github.com/bangooh/initiald-gba/issues/3)는 아직 확인 중입니다.

### v0.8.1 build checksum / 빌드 검증값

`release/TR75RED6.gba` · 32 MiB · SHA-256

```text
fef06f412439f9209c2cd8f69350f7809ae462a73229b2850a837ff0ca2db9f3
```

---

# Initial D GBA Tour v0.8.0

[Build instructions / 빌드 안내](https://github.com/bangooh/initiald-gba/blob/7776b083b01032a64786aaf07581e01f1588559f/README.md) · [Reimagined source revision](https://github.com/distilledorion-sketch/Initial-D-Arcade-Stage-3-Reimagined/tree/3a5788319d0fbbef699b0913a80d0639711026fd)

## English

This first source release brings the R75 build to GitHub. It includes the GBA engine, local conversion tools, and verification tests. Build on Linux x86-64 using the pinned Reimagined checkout. No ROM or game data is included.

- Drive 9 courses in both directions with rear and bumper views.
- The lower-left title label reads `v 0.8.0` and stays visible while `PRESS START` blinks.
- The ROM differs from R75 only in the title label. Gameplay and the 128 KiB Flash save format are unchanged.
- Both views completed Akina downhill in mGBA 0.10.5. Save data and ghost playback length were verified after a cold boot. Hardware testing is pending.

## 한국어

R75를 기반으로 한 첫 소스 릴리즈입니다. GBA 엔진, 변환 도구와 검증 코드를 제공합니다. Linux x86-64에서 위에 연결된 PC판 커밋을 사용해 직접 빌드합니다. 원본 게임 데이터와 완성 ROM은 배포 파일에 포함하지 않습니다.

- 9개 코스에서 양방향 주행과 리어뷰·범퍼뷰를 지원합니다.
- 타이틀 왼쪽 아래에 `v 0.8.0`을 표시합니다. `PRESS START`가 깜빡일 때도 버전은 계속 보입니다.
- R75와 비교해 버전 표시만 바뀌었습니다. 주행 코드와 128 KiB 플래시 저장 형식은 같습니다.
- mGBA 0.10.5에서 두 시점 모두 아키나 내리막을 완주했습니다. 재부팅 후 저장 기록과 고스트 길이도 확인했습니다. 실기 검증은 아직 진행하지 않았습니다.

## Local build output

`release/TR75RED6.gba` · 32 MiB · SHA-256

```text
0f5c8361720db585f0be54a4560e4898ea46366759cabbe7e246937534138bf8
```
