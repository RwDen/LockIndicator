# Lock Indicator v1.3.0

[English](README.md) · 한국어

Windows 10/11 x64에서 Caps Lock, Num Lock, Scroll Lock이 바뀌면 활성 창이 있는 모니터 우하단에 상태가 잠깐 나타납니다. 입력 포커스를 유지하며 클릭은 아래 창으로 지나갑니다. 일반 문자 입력은 기록하지 않습니다.

![동일한 상태로 렌더링한 8종 테마](docs/themes-v1.3.png)

**[Windows x64 다운로드](https://github.com/RwDen/LockIndicator/releases/download/v1.3.0/LockIndicator-v1.3.0-win-x64.zip)** · [릴리즈 노트](RELEASE_NOTES.ko.md) · [공식 웹페이지](https://rw-den.vercel.app/#project)

C++와 Win32로 구현한 단일 EXE는 286 KiB로 v1.2.2보다 99.43% 작습니다. 배포 ZIP은 183,948바이트로 99.60% 줄었습니다. [메모리와 실행 응답 비교](docs/VALIDATION.md)

## 실행과 업데이트

Windows ZIP을 새 폴더에 풀고 기존 버전을 트레이의 Exit로 종료한 뒤 LockIndicator.exe를 실행하세요. .NET이나 VC++ 재배포 패키지를 별도로 설치할 필요가 없습니다. 세션당 하나만 실행되며 시작할 때는 알림이나 소리가 없습니다. 메뉴에서 여러 설정을 클릭하거나 Enter로 연속 선택할 수 있습니다. Esc는 한 단계씩 닫고 바깥을 클릭하면 메뉴가 모두 닫힙니다. 종료하려면 트레이 아이콘을 오른쪽 클릭해 Exit를 누르세요.

기존 `%LOCALAPPDATA%\LockIndicator\settings.json`의 v1.2.2 설정을 그대로 사용합니다. 차임 켜짐은 Low, 꺼짐은 Off로 이어집니다. 자동 시작을 켜 두었다면 현재 실행한 EXE의 경로가 등록됩니다. 계속 사용할 폴더에 압축을 풀어 주세요. [빠른 안내](docs/README.txt)

## 트레이 메뉴

![실제 Windows 팝업을 별도로 캡처해 배열한 메뉴](docs/tray-v1.3.png)

- Theme에서 테마를 선택하면 현재 키 상태와 테마명이 표시됩니다. 채운 타일은 ON, 옅은 타일은 OFF입니다. 변경 시 하단 문구와 점이 해당 키를 가리킵니다.
- Display Time에서 1.0, 1.5(기본), 2.0초 중 선택합니다. Keys에서 끈 항목은 카드에서 빠지며 모두 끄면 상태 알림과 차임이 멈춥니다.
- Key Mapping에서 오른쪽 Alt를 한/영으로, 오른쪽 Ctrl을 한자로 각각 바꿀 수 있습니다. 기본은 둘 다 꺼져 있습니다. 켠 키의 원래 조합키 기능은 대체됩니다. 이미 한/영·한자로 들어오는 키는 그대로 통과합니다. 한국어 IME와 키보드 배열, 프로그램 권한에 따라 동작이 다를 수 있습니다.
- Soft Chime은 Off, Low(기존), Normal, High 순입니다. 음량을 클릭할 때마다 ON 음을 한 번 들려줍니다. Off는 즉시 재생을 멈춥니다. 전체 시스템 음량은 바뀌지 않습니다.
- Start with Windows는 현재 사용자 로그인 시 자동 실행을 설정합니다. 작업 표시줄 배율을 바꾼 뒤 트레이 아이콘 크기 갱신이 필요하면 앱을 다시 시작하세요.

## 빌드

Windows, Visual Studio 2022의 C++ 데스크톱 개발 도구, x64 MSVC, Windows SDK와 PowerShell이 필요합니다. [빌드와 시험 방법](docs/BUILD.md)을 참조하세요.

```powershell
./build.ps1
./build.ps1 -Test
./publish.ps1 -UseBuiltExe
```

결과는 `dist/LockIndicator-v1.3.0-win-x64`와 옆의 ZIP입니다. 이 스크립트는 로컬 파일만 만듭니다.

[변경 이력](CHANGELOG.md) · [구조](docs/ARCHITECTURE.md) · [에셋 출처](docs/ASSETS.md) · [검증](docs/VALIDATION.md)

직접 작성한 코드와 아이콘, 차임은 [MIT](LICENSE)입니다. 재배포할 때 [타사 고지](THIRD-PARTY-NOTICES.md)도 함께 보존해 주세요.
