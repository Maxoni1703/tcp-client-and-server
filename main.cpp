#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdlib.h>
#include <stdio.h>


// Need to link with Ws2_32.lib, Mswsock.lib, and Advapi32.lib
#pragma comment (lib, "Ws2_32.lib")
#pragma comment (lib, "Mswsock.lib")
#pragma comment (lib, "AdvApi32.lib")


#define DEFAULT_BUFLEN 512
#define DEFAULT_PORT "27015"

int main(int argc,char **argv) {
	WSADATA wsaData;

	int iResult;

	//инициализируем winsock

	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);

	if (iResult != 0) {
		printf("WSAStartup failed %d\n", iResult);
		return 1;
	}

	struct addrinfo* result = NULL,
		* ptr = NULL,
		hints;

	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;

	// Разрешение адреса и порта сервера
	iResult = getaddrinfo(argv[1], DEFAULT_PORT, &hints, &result);
	if (iResult != 0) {
		printf("getaddrinfo failed: %d\n", iResult);
		WSACleanup();
		return 1;

	}

	SOCKET ConnectSocket = INVALID_SOCKET;
		// Попытка подключения к первому адресу, возвращенному вызовом функции getaddrinfo
		ptr = result;
	// Создание сокета для подключения к серверу
		ConnectSocket = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
		if (ConnectSocket == INVALID_SOCKET) {
			printf("error at socket(): %ld\n", WSAGetLastError());
			freeaddrinfo(result);
			WSACleanup();
			return 1;

		}


		// Connect to server.
		iResult = connect(ConnectSocket, ptr->ai_addr, (int)ptr->ai_addrlen);
		if (iResult == SOCKET_ERROR) {
			closesocket(ConnectSocket);
			ConnectSocket = INVALID_SOCKET;

		}

		freeaddrinfo(result);

		if (ConnectSocket == INVALID_SOCKET) {

			printf("Unable to connect to server!\n");
				WSACleanup();
				return 1;
		}




		

			int recvbuflen = DEFAULT_BUFLEN;

			const char* sendbuf = "this is a test";
			char recvbuf[DEFAULT_BUFLEN];


			// Отправить начальный буфер
			iResult = send(ConnectSocket, sendbuf, (int)strlen(sendbuf), 0);
			if (iResult == SOCKET_ERROR) {
				printf("end failed: %d\n", WSAGetLastError());
				closesocket(ConnectSocket);
				WSACleanup();
				return 1;

			}

			printf("Bytes Sent: %ld\n", iResult);
			// Завершаем соединение для отправки, так как данные больше отправляться не будут.
			// Клиент по-прежнему может использовать ConnectSocket для приема данных.

			iResult = shutdown(ConnectSocket, SD_SEND);

			if (iResult == SOCKET_ERROR) {
				printf("shutdown failed: %d\n", WSAGetLastError());
				closesocket(ConnectSocket);
				WSACleanup();
				return 1;

			}
			// Получайте данные до тех пор, пока сервер не закроет соединение.

			do {
				iResult = recv(ConnectSocket, recvbuf, recvbuflen, 0);
				if (iResult > 0)
					printf("Bytes received: %d\n", iResult);
				else if (iResult == 0)
					printf("Connection closed\n");
				else
					printf("recv failed: %d\n", WSAGetLastError());
			} while (iResult > 0);

			// Завершаем передачу данных в исходном канале, поскольку дальнейшая передача данных прекращается.
			iResult = shutdown(ConnectSocket, SD_SEND);
			if (iResult == SOCKET_ERROR) {
				printf("shutdown failed: %d\n", WSAGetLastError());
				closesocket(ConnectSocket);
				WSACleanup();
				return 1;

			}
			//cleanup
			closesocket(ConnectSocket);
			WSACleanup();



	return 0;

}




