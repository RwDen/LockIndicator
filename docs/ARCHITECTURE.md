# Architecture — 1.2.2

KeyboardLockMonitor → NotificationManager → OsdForm (NativeWindow) → CardRenderer

- KeyboardLockMonitor: WH_KEYBOARD_LL에서 잠금 키 Down/Up만 감지. 메시지 루프로 돌아온 뒤 toggle bit를 읽고 직전 값과 비교한다. 일반 문자는 저장하지 않는다. 10ms WinForms 타이머는 검사할 잠금 키가 있을 때만 작동한다.
- NotificationManager: 활성 키 목록을 전달한다. 실제 키 전환과 테마 미리보기를 구분하며 미리보기에는 상태를 강제로 덮어쓰지 않는다. SoftChimePlayer가 EXE에 내장된 승인 WAV를 비동기로 재생한다. 기본 경고음 대체와 소리 중첩은 하지 않는다.
- OsdForm: 이름은 원본과 호환되게 유지했지만 Form을 상속하지 않는다. PerMonitorV2 NativeWindow를 만들고 UpdateLayeredWindow로 픽셀 알파 그림자와 페이드를 합성한다. ShowWindow(SW_SHOWNOACTIVATE), SetWindowPos(SWP_NOACTIVATE), transparent/noactivate/toolwindow/layered/topmost 스타일을 사용한다.
- 배치: foreground HWND의 모니터를 선택하고, 자신의 HWND를 해당 모니터로 옮겨 DPI를 조회한다. 작업영역 기준 우하단의 보이는 카드 여백은 24 DIP이다. 입력마다 한 창만 갱신한다.
- CardRenderer: 선택한 키 개수에 따라 282/197/148 DIP 카드 폭을 사용하고 타일을 중앙 정렬한다. 테마 미리보기의 footer는 테마명, 키 전환 footer는 키 이름과 ON/OFF이다. 모두 OFF이면 렌더러를 호출하지 않는다.
- TrayManager: NotifyIcon과 ContextMenuStrip. 네 테마, 표시시간, 키별 활성, Soft Chime, 자동 시작 및 종료를 제공한다. Test Notification과 더블클릭 테스트 동작은 없다.
- SettingsManager: LocalAppData JSON, 기본값 복구, 임시 파일 후 overwrite move.
- StartupManager: 현재 사용자 Run 레지스트리에 따옴표로 감싼 실행 파일 경로를 등록한다.
- Program: 세션 내 단일 인스턴스 mutex. .NET 10 WinForms 메시지 루프. 정상 시작 때 OSD는 숨긴 상태다.

Windows API 참고:
- https://learn.microsoft.com/en-us/windows/win32/winmsg/window-features
- https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getdpiforwindow
- https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-updatelayeredwindow

