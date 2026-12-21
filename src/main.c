#include "main.h"
#include "tcp.h"

int main()
{
	tcp_server server = {0};
	server_status_e status = bind_tcp_port(&server, 6969);
	if (status != SERVER_OK) {
		perror("Server initialization failed");
		exit(EXIT_FAILURE);
	}

	int client_fd = accept_client(server.socket_fd);
	if (client_fd == -1) {
		perror("Failed to accept client connection");
		close(server.socket_fd);
		exit(EXIT_FAILURE);
	}

	debug_log("Client connected");

	close(client_fd);
	close(server.socket_fd);
	return 0;
}

void debug_log(char *output)
{
	printf("%s\n", output);
}