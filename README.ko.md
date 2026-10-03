# Lock Indicator v1.2.2

**[English](README.md) | 한국어**

Lock Indicator는 **Caps Lock, Num Lock, Scroll Lock**의 잠금 상태가 바뀔 때 현재 상태를 화면에 잠깐 표시하는 Windows용 소형 데스크톱 유틸리티입니다.

![동작 미리보기](docs/behavior-preview.png)

## 실행

Windows 10/11 x64에서 Release의 `LockIndicator-v1.2.2-win-x64.zip`을 내려받아 압축을 푼 뒤 `LockIndicator.exe`를 실행하세요.

.NET을 별도로 설치할 필요는 없습니다. 종료하려면 트레이 메뉴에서 **Exit**를 선택하세요.

앱 자체는 EXE 하나만 있으면 실행됩니다. 다만 배포본을 다른 사람에게 재배포할 때는 함께 제공되는 `LICENSE`, `THIRD-PARTY-NOTICES.md`, `licenses` 폴더도 그대로 보존해 주세요. 프로젝트의 MIT License와 포함된 .NET 런타임 구성요소의 라이선스는 서로 구분됩니다.

업데이트할 때는 실행 중인 앱을 먼저 종료한 뒤 새 Release 파일로 교체하세요. 단일 인스턴스 보호 기능이 있으므로 두 번째로 실행한 인스턴스는 즉시 종료됩니다. 기존 설정은 유지됩니다. 자동 시작이 켜져 있으면 앱 실행 시 현재 EXE 경로를 기준으로 자동 시작 등록을 갱신합니다.

## 기능과 설정

- 실제 잠금 상태가 변경될 때만 알림을 표시합니다. 일반 문자 입력은 기록하지 않습니다.
- OSD는 포커스를 빼앗지 않으며, 마우스 클릭은 아래쪽 창으로 통과합니다.
- 활성 창이 있는 모니터의 작업 영역과 DPI를 기준으로 OSD를 배치합니다.
- ON은 채워진 타일, OFF는 옅은 타일로 표시합니다. 점과 하단 문구는 방금 상태가 바뀐 키를 나타냅니다.
- 테마 변경 미리보기에는 현재 키 상태와 선택한 테마명이 표시됩니다.
- 비활성화한 키는 카드 레이아웃에서도 빠집니다. 모든 키를 끄면 OSD와 소리 모두 표시하지 않습니다.

| 트레이 항목 | 설명 |
|---|---|
| Theme | Cloud Mint / Sunny Pudding / Cherry Cream / Midnight Berry |
| Display Time | 1.0 / 1.5 / 2.0초 |
| Keys | 표시할 잠금 키 선택 |
| Soft Chime | 약 0.32초의 높은 단음 ON / 낮은 단음 OFF, 기본값 OFF |
| Start with Windows | 현재 사용자 로그인 시 자동 실행 |
| Exit | Lock Indicator 종료 |

Soft Chime은 Windows의 기본 오디오 출력 장치로 재생합니다. 테마나 설정을 변경할 때는 소리가 나지 않으며, 빠르게 상태를 바꾸면 이전 소리를 중단하고 새 소리로 교체합니다. 별도의 Test Notification 메뉴는 없습니다.

설정은 `%LocalAppData%\LockIndicator\settings.json`에 저장합니다.

Windows 자동 시작은 `HKCU\Software\Microsoft\Windows\CurrentVersion\Run`의 `LockIndicator` 값으로 등록합니다.

앱을 직접 삭제하려면 먼저 **Start with Windows**를 끄고 실행 중인 앱을 종료하세요.

트레이 아이콘은 앱 시작 시 작업 표시줄 DPI에 맞는 아이콘 크기를 선택합니다. 작업 표시줄 DPI를 변경한 뒤에는 Lock Indicator를 다시 시작하세요.

## 소스 빌드

필수 환경: Windows, .NET 10 SDK, PowerShell. 검증에는 SDK 10.0.401을 사용했습니다.

```powershell
./build.ps1
./publish.ps1
```

게시 결과물은 `dist/win-x64/LockIndicator.exe`에 생성되며, 필요한 라이선스 파일도 같은 폴더에 복사됩니다.

v1.2.2 Release에는 다음 게시 옵션을 사용합니다.

```text
-c Release -r win-x64 --self-contained true
-p:PublishSingleFile=true
-p:EnableCompressionInSingleFile=true
-p:PublishReadyToRun=false
-p:IncludeNativeLibrariesForSelfExtract=true
-p:PublishTrimmed=false
-p:DebugType=None -p:DebugSymbols=false
-p:CopyOutputSymbolsToPublishDirectory=false
```

v1.2.2 배포용 EXE 크기는 약 **49.4 MiB**입니다.

실행 시 일부 네이티브 런타임 구성요소를 .NET 번들 캐시에 추출하므로, EXE 파일 크기와 실행 후 실제 디스크 사용량은 완전히 같지 않습니다.

## 저장소 구조

```text
src/LockIndicator/    앱 소스와 실행용 ICO/WAV 에셋
design/icon/          아이콘 SVG/PNG 원본과 재생성 도구
design/audio/         Soft Chime 합성 도구
docs/                 구조, 테마, 에셋 출처, 검증 기록
licenses/             포함 런타임의 라이선스와 제3자 고지
build.ps1             Release 빌드 스크립트
publish.ps1           자체 포함 단일 EXE 게시 스크립트
```

에셋 재생성 도구는 앱을 빌드하는 데 필요하지 않습니다.

자세한 내용은 [에셋 출처](docs/ASSETS.md)와 [검증 기록](docs/VALIDATION.md)을 참조하세요.

선택적으로 로컬 진단 로그를 만들 수 있습니다.

```powershell
./LockIndicator.exe --diagnostic-log ./events.jsonl
```

진단 로그에는 잠금 키 상태, 창 핸들, 모니터 배치 정보 등이 포함될 수 있습니다. 공개 이슈에 로그를 첨부하기 전에 내용을 확인하세요. 일반 실행에서는 진단 로그를 만들지 않습니다.

## 라이선스

프로젝트에서 직접 작성한 코드, 아이콘, 합성 차임은 [MIT License](LICENSE)로 제공합니다. 함께 포함되는 .NET 런타임 및 기타 제3자 구성요소에는 [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md)에 기록된 각각의 라이선스가 적용됩니다.

폰트 바이너리, 저작권이 있는 캐릭터 이미지, 포스터 이미지 및 참고·컨셉 이미지는 배포물에 포함하지 않습니다.
