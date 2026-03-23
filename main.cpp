#include <algorithm>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>

std::vector<std::string> getLinesFromSocket(int socket_fd) {
  std::vector<std::string> lines{};
  char buffer[8]{};
  std::string line{};

  while (true) {
    ssize_t bytesRead = recv(socket_fd, buffer, sizeof(buffer), 0);

    if (bytesRead <= 0)
      break;

    char *begin{buffer};
    char *end{buffer + bytesRead};
    char *newLineIndex = std::find(begin, end, '\n');

    if (newLineIndex != end) {
      line.append(begin, newLineIndex);
      lines.push_back(line);
      line.assign(newLineIndex + 1, end);
    } else {
      line.append(begin, end);
    }
  }

  if (!line.empty()) {
    lines.push_back(line);
  }

  return lines;
}

int listenTcpConnection(int port) {
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);

  int opt = 1;
  setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(port);

  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("Bind failed");
    return -1;
  }

  listen(server_fd, 3);
  std::cout << "Listening on port " << port << "..." << std::endl;
  return server_fd;
}

int main() {
  int port = 42069;
  int server_fd = listenTcpConnection(port);

  while (true) {
    sockaddr_in address{};
    socklen_t addrlen = sizeof(address);
    int client_socket =
        accept(server_fd, (struct sockaddr *)&address, &addrlen);

    if (client_socket < 0) {
      std::cerr << "Failed to accept connection" << std::endl;
      return 1;
    }

    std::vector<std::string> lines = getLinesFromSocket(client_socket);

    for (const auto &line : lines) {
      std::cout << "read: " << line << std::endl;
    }
  }

  close(server_fd);
  std::cout << "--- Client Disconnected ---" << std::endl;
  return 0;
}
