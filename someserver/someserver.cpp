
#include <iostream>
#include <ws2tcpip.h>

#pragma comment (lib, "ws2_32.lib")
using namespace std;

void main()
{
	// init winsock
	WSADATA wsdata;
	WORD ver = MAKEWORD(2,2);

	int wsOK = WSAStartup(ver, &wsdata);
	
	if (wsOK != 0) {
		cerr << "cant init winscok, quitting" << endl;
		return;
	}

	//create a socket --> A number/handle but in windows it has a type which is socket
	SOCKET listening = socket(AF_INET, SOCK_STREAM, 0);
	if (listening == INVALID_SOCKET) 
	{
		cerr << "cant create a socket, quitting" << endl;
		return;
	}

	//bind the socket to an ip address and a port
	sockaddr_in hint;
	hint.sin_family = AF_INET;
	hint.sin_port = htons(54000);
	hint.sin_addr.S_un.S_addr = INADDR_ANY;//could also use inet_pton ...
	
	bind(listening, (sockaddr*)&hint, sizeof(hint));

	//tell a winsock the socket is for listening 
	listen(listening, SOMAXCONN);

	//wait for connection
	sockaddr_in client;
	int clientSize = sizeof(client);

	SOCKET clientSocket = accept(listening, (sockaddr*)&client, &clientSize);
	
	char host[NI_MAXHOST]; // client remote name
	char service[NI_MAXHOST]; // service (i.e port) the client is connect on

	ZeroMemory(host, NI_MAXHOST); //same as memset(host,0, NI_MAXHOST);
	ZeroMemory(service, NI_MAXSERV);

	if (getnameinfo((sockaddr*)&client,sizeof(client), host, NI_MAXHOST , service, NI_MAXSERV, 0 ) == 0)
	{
		cout << "host connected on port " << service << endl;

	}
	else 
	{
		inet_ntop(AF_INET, &client.sin_addr, host, NI_MAXHOST);
		cout << host << " connected on port: " << ntohs(client.sin_port) << endl;
	}
	// close listening socket 
	closesocket(listening);

	//while loop accept and echo message back to client
	char buf[4096];

	while (true) 
	{
		ZeroMemory(buf, 4096);
		// wait for client to send data
		int bytesRecieved = recv(clientSocket, buf, 4096, 0);
		if (bytesRecieved == SOCKET_ERROR) 
		{
			cout << "ERROR in recv() . quitting" << endl;
			break;
		}
		if (bytesRecieved == 0) 
		{
			cout << "client disconnected" << endl;
			break;
		}
		//echo message back to client
		send(clientSocket, buf, bytesRecieved + 1, 0);
	}
	
	
	
	//close the socket
	closesocket(clientSocket);
	
	//cleanUp winsock  
	WSACleanup();
}


