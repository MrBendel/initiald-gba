# Initial D GBA Tour v0.8.1

[한국어](#v081-한국어) · [Build guide](BUILDING.md) · [빌드 안내](BUILDING.ko.md) · [Changes since v0.8.0](https://github.com/bangooh/initiald-gba/compare/v0.8.0...v0.8.1)

## v0.8.1 English

### Cars and camera

- **All 35 cars** keep their proportions in both camera views. Steering past a rival on a straight no longer makes the car lean with the camera.
- **Chase view** now tracks sharp turns in smaller steps across the existing 53 angles. During a pass, the renderer uses the rival’s heading and position to choose the visible side. Close-range placement takes both front and rear tire contact into account.
- **Driver plates** show the first three characters of your name on the rear of your car. The lettering moves with the suspension and stays together as the car turns.

### Scenery and night driving

- Mountain ridges mix different tree silhouettes and undergrowth. Staggered stone joints and shading break up repeating patterns on rocky slopes and distant retaining walls. The road surface has more varied grain across all nine courses, with the original markings and shoulders intact.
- Headlights now spread over **54°** in both views. Trees and roadside objects no longer cut holes in the lighting on the pavement.
- Fixed the black road and broken scanlines reproduced against Bunta at night on Usui. Late frames reuse completed road and lighting data. Distant scenery updates are spread across frames during chase-view battles. [#6](https://github.com/bangooh/initiald-gba/issues/6)

### Menus and audio

- **No more arcade selection countdowns.** Take your time choosing a car, transmission, tuning, driver name and game mode. Post-race choices also wait for input. The starting countdown, race clock and **L · TIME LIMIT** difficulty setting are unchanged.
- Browse music with **L/R**. **A** or **START** saves a changed selection once. **B** restores the previous track. A Flash write can still pause sound briefly. [#4](https://github.com/bangooh/initiald-gba/issues/4)
- Restored music, engine sounds and effects in VBA Next 1.0.2.

## v0.8.1 한국어

### 차량 그래픽과 카메라

- **35차종 모두** 리어뷰와 범퍼뷰에서 상대차의 가로·세로 비율이 유지됩니다. 직선에서 플레이어가 조향할 때 상대차까지 카메라를 따라 기울던 현상을 고쳤습니다.
- **리어뷰**에서 급회전할 때 기존 53방향 원화를 더 작은 각도 간격으로 전환합니다. 추월할 때는 상대차의 진행 방향과 위치에 맞춰 보이는 측면을 고르고, 근거리에서는 전후륜이 노면에 닿는 위치를 함께 고려합니다.
- **플레이어 차량의 뒤 번호판**에 드라이버 이름의 첫 세 글자가 표시됩니다. 차체가 회전하거나 서스펜션이 움직여도 글자가 갈라지지 않도록 조정했습니다.

### 산악 배경과 노면, 야간 조명

- 산 능선의 나무 모양과 수풀 배치를 다양하게 바꾸고, 암벽과 옹벽에 쓰이는 돌무늬의 줄눈과 명암을 조정했습니다. 9개 코스 모두 차선과 갓길은 유지하면서 노면의 반복 무늬를 줄였습니다.
- 두 시점 모두 헤드라이트가 **54도**로 넓게 퍼집니다. 나무와 도로변 물체가 노면에 비치는 빛을 끊던 현상도 고쳤습니다.
- 우스이 야간 분타전에서 도로가 검게 깨지고 가로줄이 생기던 문제를 수정했습니다. 화면 준비가 늦으면 직전 도로와 조명 정보를 다시 사용합니다. 리어뷰 대전에서는 원경 계산을 여러 프레임에 나눠 처리합니다. [#6](https://github.com/bangooh/initiald-gba/issues/6)

### 메뉴와 오디오

- **메뉴 선택 시간 제한을 없앴습니다.** 차량·변속기·튜닝·이름·모드를 고르거나 경기 후 재도전을 결정할 때 시간이 지나도 자동 선택되지 않습니다. 출발 카운트다운과 경기 시계, **L · TIME LIMIT** 난이도 설정은 유지합니다.
- **L/R**로 곡을 넘길 때는 저장하지 않습니다. **A**나 **START**로 변경한 곡을 확정할 때 한 번만 저장하며, **B**로 취소하면 이전 곡으로 돌아갑니다. 실제 저장 중에는 소리가 잠시 멈출 수 있습니다. [#4](https://github.com/bangooh/initiald-gba/issues/4)
- VBA Next 1.0.2에서 음악과 엔진음, 효과음이 들리지 않던 문제를 수정했습니다.

## Upgrading / 업데이트 방법

Back up your in-game save, set **Flash 128 KiB** and boot the new ROM from power-on. Avoid loading emulator states from an earlier build. This is a source release. No ROM, save files or game data are included.

게임 내 세이브를 백업하고 **Flash 128 KiB**로 설정한 뒤 전원을 켜서 시작하세요. 이전 버전의 에뮬레이터 상태 저장은 불러오지 마세요. 소스만 공개하며 ROM·세이브·게임 데이터는 포함하지 않습니다.

## Verification / 검증

| Test / 시험 | Result / 결과 |
| --- | --- |
| mGBA 0.10.5 time trials / 타임어택 | 9 courses × 2 directions × 2 views · 439,036 frames · 0 drops · 0 repeated screens |
| Save and ghost loading / 기록·고스트 불러오기 | 36/36 result cards matched v0.8.0 byte for byte and loaded after a cold boot |
| Transmission and mode menus / 변속기·모드 선택 | 7,200 idle frames per screen in each emulator · 0 automatic selections |
| Usui night battle / 우스이 야간 대전 | 1,248 input variations · 67,392 frames · 0 black-road cases · 174 repeated frames |
| mGBA and VBA Next audio / 주행 오디오 | 36 × 600 time-trial ticks and a separate 7,600-frame drive per core · 0 silent frames or buffer underruns |

All 174 repeated frames held the previous screen intact. Two separate battle stress inputs each triggered one internal audio underrun in mGBA without a silent output frame or missed callback. The second-race loading glitch was not reproduced. These checks cover emulators only.

남은 화면 반복 174회는 직전 정상 화면과 픽셀이 모두 같았습니다. 별도 대전 부하 시험 두 건에서는 mGBA 내부 오디오 버퍼 부족이 각 1회 기록됐지만 출력이 끊긴 프레임은 없었습니다. 두 번째 레이스 로딩 오류는 재현되지 않았습니다. 위 결과는 에뮬레이터에서 측정했습니다.

[Hardware audio / 실기 음향 #2](https://github.com/bangooh/initiald-gba/issues/2) · [Supercard SD #3](https://github.com/bangooh/initiald-gba/issues/3)

### v0.8.1 build checksum / 빌드 검증값

`release/TR75RED6.gba` · 32 MiB · SHA-256

```text
6c4ffff4389235f642503decfe071fe5282f52ab7cc302542652cbca62c8493f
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
