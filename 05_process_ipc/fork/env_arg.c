#include <stdio.h>

// envp는 환경 변수 문자열 배열을 가리킵니다.
int main(int argc, char *argv[], char *envp[]) {
    printf("--- 프로그램 실행 인자 (Arguments) ---\n");
    for (int i = 0; i < argc; i++) {
        printf("argv[%d]: %s\n", i, argv[i]);
    }

    printf("\n--- 환경 변수 (Environment Variables) ---\n");
    
    // envp 배열은 마지막에 NULL 포인터를 가리키므로 이를 통해 끝을 알 수 있습니다.
    for (int i = 0; envp[i] != NULL; i++) {
        printf("%s\n", envp[i]);
    }

    return 0;
}
