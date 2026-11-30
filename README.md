# Practice-Linux

온디바이스AI SW개발 과정의 **리눅스 C 프로그래밍 실습 코드**입니다. (2026.09)

TCP 소켓 실습(01~02)은 수업 예제(hello server/client)를 바탕으로 직접 기능을 바꾸고 확장한 코드이고, 시스템 프로그래밍 기초(03~05)는 수업 실습 코드입니다.

- 환경: Linux (VirtualBox Ubuntu), gcc, Make, gdb
- 핵심: TCP 소켓(`socket` → `bind` → `listen` → `accept` / `connect`), 저수준 파일 I/O, `select()` I/O 멀티플렉싱, 빌드 과정과 라이브러리, 프로세스와 IPC

### TCP 소켓

| 폴더 | 내용 | 핵심 개념 |
|---|---|---|
| [01_file_transfer](01_file_transfer) | 클라이언트가 파일을 읽어 소켓으로 보내고, 서버가 받아서 파일로 저장 | `open`/`read`/`write`, 스트림 끝(EOF = `read()`가 0) 처리 |
| [02_select_chat](02_select_chat) | 서버와 클라이언트가 키보드 입력과 소켓 수신을 **동시에** 기다리는 1:1 채팅. 클라이언트가 나가도 서버는 다음 접속을 받음 | `select()`, `fd_set`, 타임아웃, `quit` 종료 |

### 시스템 프로그래밍 기초

| 폴더 | 내용 | 핵심 개념 |
|---|---|---|
| [03_build_tools](03_build_tools) | `gcc`: 전처리 → 컴파일(`hello.s`) → 링크 단계별 확인, 시스템 콜(`open`/`read`/`write`)과 표준 입출력(`fopen`)으로 파일 복사 비교. `make`: 패턴 규칙으로 분할 컴파일. `lib_static` / `lib_dynamic`: 같은 코드를 정적·공유 라이브러리로 묶기 | `-E`/`-S`/`-c`, `ar rcs`, `-fPIC -shared`, soname, `LD_LIBRARY_PATH` |
| [04_gdb](04_gdb) | 일부러 잘못 만든 프로그램을 breakpoint·변수 확인·코어 덤프로 디버깅 | `break`, `print`, `bt`, `ulimit -c` |
| [05_process_ipc](05_process_ipc) | `fork` + `exec` + `wait`, 실행 인자와 환경 변수. pipe, 메시지 큐, 공유 메모리로 프로세스 간 데이터 전달, 시그널 핸들러 | `fork()`, `execl()`, `pipe()`, `msgget`/`msgsnd`/`msgrcv`, `shmget`/`shmat`, `signal()` |

### reference: 강사 제공 코드

공부하면서 비교해 보려고 넣은 수업 배포 코드입니다. 작성자 표기는 원본 그대로 두었습니다.

| 폴더 | 내용 |
|---|---|
| [reference/prof_tcpip](reference/prof_tcpip) | 01~02의 출발점이 된 수업 예제 원본 (hello server/client, fgets 버전) |
| [reference/iot_socket](reference/iot_socket) | 수업 전체에서 쓴 IoT 메시지 서버와 클라이언트. `pthread`로 클라이언트마다 스레드를 두고, `idpasswd.txt`로 로그인한 장치끼리 `[받는ID]메시지`를 전달 |

`iot_socket`은 [Practice-IoT](https://github.com/rapagoo/Practice-IoT)의 Arduino·STM32와 [Practice-Qt](https://github.com/rapagoo/Practice-Qt) 클라이언트가 접속한 서버입니다.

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

# 03. 라이브러리
cd 03_build_tools/lib_dynamic && make
LD_LIBRARY_PATH=. ./hi

# reference. IoT 서버 (포트 5000, idpasswd.txt와 같은 폴더에서 실행)
cd reference/iot_socket && make
./iot_server 5000

# 04~05. 한 파일짜리 예제
gcc -g -o bugprg 04_gdb/bugprg.c && gdb ./bugprg
gcc -o pipe 05_process_ipc/ipc/pipe.c && ./pipe
```

## 배운 점

- TCP는 메시지 경계가 없는 **바이트 스트림**이라, 파일을 몇 번에 나눠 받든 `read()`가 0을 돌려줄 때까지 반복해서 받아야 한다는 것을 파일 전송으로 확인했습니다.
- `fgets()`로 입력을 기다리는 동안에는 상대 메시지를 받을 수 없던 문제를 `select()`로 표준 입력과 소켓을 함께 감시해 해결했습니다. 이 구조는 이후 [Project-Mugunghwa](https://github.com/rapagoo/Project-Mugunghwa)에서 Raspberry Pi 경기 제어기가 여러 장치 메시지를 기다리는 구조로 이어졌습니다.
- 정적 라이브러리는 실행 파일 안에 코드가 들어가 `.a`를 지워도 돌아가지만, 공유 라이브러리는 실행할 때 찾기 때문에 `LD_LIBRARY_PATH`나 soname 링크가 없으면 바로 실패한다는 것을 둘을 나란히 빌드해 보며 확인했습니다.
- 파이프·메시지 큐·공유 메모리를 같은 "부모가 자식에게 문자열 전달" 예제로 비교해 보니, 공유 메모리는 가장 빠르지만 `wait()` 같은 동기화를 직접 챙겨야 한다는 차이가 보였습니다.

> 교재(TCP/IP 소켓 프로그래밍) 예제 원본은 포함하지 않았습니다. 강사 배포 코드는 `reference/`에 따로 두었습니다.
