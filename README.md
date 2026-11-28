# Practice-Linux

온디바이스AI SW개발 과정의 **리눅스 TCP/IP 소켓 프로그래밍 실습** 중, 수업 예제(hello server/client)를 바탕으로 직접 기능을 바꾸고 확장한 코드만 모았습니다. (2026.09)

- 환경: Linux, gcc, Make
- 핵심: TCP 소켓(`socket` → `bind` → `listen` → `accept` / `connect`), 저수준 파일 I/O, `select()` I/O 멀티플렉싱

| 폴더 | 내용 | 핵심 개념 |
|---|---|---|
| [01_file_transfer](01_file_transfer) | 클라이언트가 파일을 읽어 소켓으로 보내고, 서버가 받아서 파일로 저장 | `open`/`read`/`write`, 스트림 끝(EOF = `read()`가 0) 처리 |
| [02_select_chat](02_select_chat) | 서버와 클라이언트가 키보드 입력과 소켓 수신을 **동시에** 기다리는 1:1 채팅. 클라이언트가 나가도 서버는 다음 접속을 받음 | `select()`, `fd_set`, 타임아웃, `quit` 종료 |

## 빌드와 실행

```bash
# 01. 파일 전송
cd 01_file_transfer && make
./file_server 9000 received.txt          # 터미널 1
./file_client 127.0.0.1 9000 send.txt    # 터미널 2

# 02. select 채팅
cd 02_select_chat && make
./hello_server_select 9000               # 터미널 1
./hello_client_select 127.0.0.1 9000     # 터미널 2, quit 입력 시 종료
```

## 배운 점

- TCP는 메시지 경계가 없는 **바이트 스트림**이라, 파일을 몇 번에 나눠 받든 `read()`가 0을 돌려줄 때까지 반복해서 받아야 한다는 것을 파일 전송으로 확인했습니다.
- `fgets()`로 입력을 기다리는 동안에는 상대 메시지를 받을 수 없던 문제를 `select()`로 표준 입력과 소켓을 함께 감시해 해결했습니다. 이 구조는 이후 [Project-Mugunghwa](https://github.com/rapagoo/Project-Mugunghwa)에서 Raspberry Pi 경기 제어기가 여러 장치 메시지를 기다리는 구조로 이어졌습니다.

> 교재 예제 원본과 강사 배포 코드는 포함하지 않았습니다.
