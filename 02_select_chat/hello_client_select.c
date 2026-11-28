#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <fcntl.h>

void error_handling(char *message);

int main(int argc, char *argv[])
{
	int sock;
	struct sockaddr_in serv_addr;
	char message[80];
	int str_len;
	fd_set reads, temps;
	struct timeval timeout;
	int result;

	if (argc != 3)
	{
		printf("Usage : %s <IP> <port>\n", argv[0]);
		exit(1);
	}

	sock = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (sock < 0)
		error_handling("socket() error");

	memset(&serv_addr, 0, sizeof(serv_addr));
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_addr.s_addr = inet_addr(argv[1]); // 127.0.0.1
	serv_addr.sin_port = htons(atoi(argv[2]));

	if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
		error_handling("connect() error!");

	FD_ZERO(&reads);
	FD_SET(fileno(stdin), &reads);
	FD_SET(sock, &reads);

	do
	{
		temps = reads;
		timeout.tv_sec = 10;
		timeout.tv_usec = 0;
		result = select(sock + 1, &temps, 0, 0, &timeout);
		if (result < 0)
		{
			puts("select() error!");
			break;
		}
		else if (result == 0)
			puts("Time-out!");
		else
		{
			if (FD_ISSET(fileno(stdin), &temps))
			{
				fgets(message, sizeof(message), stdin);
				message[strlen(message) - 1] = '\0'; //'\n' 제거
				if (!strcmp(message, "quit"))		 //"quit" 종료
					break;
				str_len = write(sock, message, strlen(message));
			}
			if (FD_ISSET(sock, &temps))
			{
				str_len = read(sock, message, sizeof(message) - 1);
				if (str_len == 0) // 상대방 소켓 종료
					break;

				else if (str_len < 0)
					error_handling("read() error!");
				else
					message[str_len] = '\0';

				printf("Message from server: %s(%d)\n", message, str_len);
			}
		}
	} while (1);

	close(sock);
	return 0;
}

void error_handling(char *message)
{
	fputs(message, stderr);
	fputc('\n', stderr);
	exit(1);
}
