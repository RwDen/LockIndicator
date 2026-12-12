# Windows x64 릴리즈 빌드

검증 환경은 Windows 11 26H2 x64, Visual Studio 2022 Community, MSVC 19.44.35229 (도구 14.44.35207), Windows SDK 10.0.26100.0입니다. Visual Studio 또는 Build Tools에서 C++ 데스크톱 개발과 해당 Windows SDK를 선택합니다. 앱용 패키지 다운로드, 에셋 재생성, .NET SDK는 필요 없습니다.

소스를 풀고 저장소 루트의 PowerShell에서 실행합니다.

```powershell
./build.ps1
./build.ps1 -Test
./publish.ps1 -UseBuiltExe
```

1. build.cmd가 vswhere로 설치 경로를 찾고 VsDevCmd로 x64 환경을 준비합니다. rc가 ICO, 두 WAV와 버전을 묶습니다. cl과 link가 artifacts/LockIndicator.exe를 만들고 dumpbin이 의존성을 출력합니다.
2. -Test는 별도의 regression.exe에서 JSON 승계·실패, 매핑 전이, PCM 및 렌더러와 메뉴를 검사합니다. 루트에서 실행해야 합니다. 전역 훅 설치, 키 주입, 시작 등록, 실제 음향 재생은 하지 않습니다. PNG 결과는 artifacts 아래에 저장됩니다.
3. publish.ps1은 기본적으로 다시 빌드합니다. -UseBuiltExe는 같은 소스에서 시험한 바이너리를 그대로 패키징할 때만 지정하세요. EXE와 고지, 안내를 dist/LockIndicator-v1.3.0-win-x64와 동명의 ZIP에 담습니다. 파일 해시는 링크 및 ZIP 생성 시각에 따라 달라질 수 있습니다.

메뉴 체크 상태와 색상 원만 검사하려면 `./build.cmd test`가 성공한 뒤 `./artifacts/regression.exe --menu-only`를 실행합니다. 이 검사는 실제 트레이 클릭 시험과 별개입니다.

컴파일 옵션은 C++17, /utf-8 /W4 /EHsc /MT /O1 /GL /Gy /Gw /guard:cf입니다. 링크에는 /LTCG /OPT:REF /OPT:ICF /INCREMENTAL:NO /DYNAMICBASE /HIGHENTROPYVA /NXCOMPAT /guard:cf /CETCOMPAT, asInvoker와 PerMonitorV2 매니페스트를 씁니다. Release 빌드에 디버그 심볼과 별도 런타임 파일을 넣지 않습니다.

정식 빌드는 일반 사용자 설정과 자동 실행 항목을 사용합니다. 패키징 후 검증할 때는 실행 시 자동 시작 경로가 갱신될 수 있으므로 기존 등록값을 확인하세요. 소스 ZIP은 릴리즈 커밋에서 `git archive --format=zip --prefix=LockIndicator/ -o dist/LockIndicator-v1.3.0-source.zip HEAD`로 만듭니다.
