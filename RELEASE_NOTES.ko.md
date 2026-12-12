# Lock Indicator v1.3.0

[Windows 10/11 x64 다운로드](https://github.com/RwDen/LockIndicator/releases/download/v1.3.0/LockIndicator-v1.3.0-win-x64.zip) · [English](https://github.com/RwDen/LockIndicator/blob/v1.3.0/RELEASE_NOTES.md)

C++와 Win32로 다시 구현해 실행 파일이 **286 KiB**로 작아졌습니다. .NET이나 Visual C++ 런타임을 따로 설치할 필요가 없습니다.

| 파일 | v1.2.2 | v1.3.0 | 감소율 |
|---|---:|---:|---:|
| EXE | 51,797,752 B | 292,864 B | 99.43% |
| Windows ZIP | 46,183,923 B | 183,948 B | 99.60% |

- [같은 PC에서 비교](https://github.com/RwDen/LockIndicator/blob/v1.3.0/docs/VALIDATION.md)했을 때 유휴 메모리 사용량이 줄고 실행 응답이 빨라졌습니다.
- Lime Sorbet, Silver Mist, Olive Dusk, Glacier Night가 추가됐습니다. 대표색 원과 미리보기로 8종을 비교하세요.
- 오른쪽 Alt를 한/영 전환으로, 오른쪽 Ctrl을 한자 변환으로 각각 지정할 수 있습니다. 기본값은 꺼짐이며 켜면 원래 보조키 기능을 대체합니다.
- Soft Chime은 Off, Low, Normal, High 중에서 선택합니다. 같은 음량을 다시 클릭하면 한 번 더 들을 수 있습니다.
- 설정은 바로 적용되며 하위 메뉴가 열린 채로 유지됩니다. Esc로 한 단계씩 닫거나 바깥을 클릭하세요.

기존 앱을 Exit로 종료한 뒤 사용할 폴더에 Windows ZIP을 풀고 LockIndicator.exe를 실행하세요. v1.2.2 설정이 이어지며 기존 차임 켜짐은 Low가 됩니다. 자동 시작을 켜 두었다면 등록 경로도 새 EXE로 갱신됩니다.

소스 ZIP에는 빌드 방법이 포함됩니다. SHA256SUMS.txt로 ZIP 두 개와 압축을 푼 EXE를 확인할 수 있습니다.
