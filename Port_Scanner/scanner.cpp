// scanner cpp file for port scanner cybersecurity tool


#include <iostream>
#include "scanner.h"
#include <winsock.h>
#include <thread>
#include <charconv>
#include <string_view>
#include <WS2tcpip.h>

using namespace std;


// function to scan a single port on a target IP address or hostname

bool scan_port(const string& target, int port) // this takes a target IP address as a string and port num as integer to return true if port is open and false if not
{
	if (port < 1 || port > 65535)
	{
		return false;
	}

	// set up socket address structure
	sockaddr_in server;  // structure holding info about the server address to connect to
	server.sin_family = AF_INET; // this specifies the adderss family as IPv4
	server.sin_port = htons(port); // this converts port number to a network byte order using htons function
	
	
	if (inet_pton(AF_INET, target.c_str(), &server.sin_addr) != 1) // this reads IPv4 address from string through target.c_str() and writes binary address to server.sin_addr giving function  
	{															// a pointer to field it writes to. return 1 evaluates success in parsing address
		return false;
	}

	const SOCKET sock = socket(AF_INET, SOCK_STREAM, 0); // this asks windows to create an IPv4 TCP stream socket. 0 enables winsock choice of default protocol. 
	if (sock == INVALID_SOCKET) // invalid socket means the socket creation failed 
	{
		return false;
	}


	bool isOpen = false;
	// attempts a connection to target host and port
	if (connect(sock, (struct sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) // cast passes IPv4 structure through address pointer type connect() requires. sizeof(server)tells how many bytes the structure occupies
	{																			// 
		isOpen = false;
	}
	else
	{
		isOpen = true;
	}

		closesocket(sock); // releases the socket after either conenction outcome and returns true if port is open, false if not
		return isOpen;
	
}

// ---How this relates to c#---

// new TcpClient() would be the equivalent of socket(AF_INET, SOCK_STREAM, 0) in C++
// client.Connect(host, port) would be the equivalent of connect(sock, (struct sockaddr*)&server, sizeof(server)) in C++
// using var disposes of the TcpClient object, which is equivalent to closesocket(sock) in C++
// client.GetStream() gives you a NetworkStream to read and write bytes after connecting using read() and write() methods, 
				// which is equivalent to using send() and recv() functions in C++ after a successful connect() call
// TcpClient.Connect() can throw a SocketException, whereas Winsock connect() returns SOCKET_ERROR on failure, which you can check with WSAGetLastError()

