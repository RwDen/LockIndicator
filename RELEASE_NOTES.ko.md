# Lock Indicator v1.2.2

**[English](RELEASE_NOTES.md) | 한국어**

Lock Indicator는 Windows 10/11 x64용 Caps Lock / Num Lock / Scroll Lock 상태 알림 유틸리티입니다.

- Self-contained 단일 EXE에 압축을 적용해 약 **111 MiB에서 49.4 MiB로**, 약 **55.5%** 줄였습니다.
- 기존 기능과 UI는 그대로 유지합니다: 테마 4종, 키별 표시 선택, 짧은 ON/OFF Soft Chime, Windows 자동 시작, 단일 인스턴스 보호.
- .NET을 별도로 설치할 필요가 없습니다.
- 공개 소스 패키지에는 MIT License, 직접 제작한 에셋의 출처 기록, 제3자 라이선스 고지를 포함합니다.

## 다운로드

- `LockIndicator-v1.2.2-win-x64.zip`: 바로 실행할 수 있는 Windows x64 배포본과 재배포용 라이선스 고지.
- `LockIndicator-v1.2.2-source.zip`: 빌드 가능한 공개 소스 패키지.
- `SHA256SUMS.txt`: 두 ZIP과 EXE의 SHA-256 체크섬.

ZIP을 풀고 `LockIndicator.exe`를 실행하세요.

업데이트하기 전에 현재 실행 중인 앱을 트레이 메뉴의 **Exit**로 종료하세요. 기존 설정은 그대로 유지됩니다.

배포본을 다른 곳에 재배포할 때는 `LICENSE`, `THIRD-PARTY-NOTICES.md`, `licenses` 폴더를 함께 보존해 주세요. 저장소의 MIT License는 포함된 제3자 런타임 구성요소를 재라이선스하지 않습니다.

## 검증 범위

v1.2.2는 **현재 사양 기준 70개 회귀 확인을 통과**했으며, 최종 압축 EXE도 실제 앱으로 실행해 확인했습니다.

짧은 상주 리소스 점검에서는 명확한 누수 징후가 관찰되지 않았습니다. 실제 혼합 DPI 전환, 새로운 Windows 로그인 세션에서의 자동 시작, 주관적인 청음 검증과 관련된 한계는 `docs/VALIDATION.md`에 기록했습니다.
