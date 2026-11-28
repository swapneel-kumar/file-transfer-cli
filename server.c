#include <asm-generic/errno.h>
#include <errno.h>
#include <error.h>
#include <netinet/in.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

in_port_t max_port_value = 65535;
in_port_t max_privelleged_port = 1023;

int server_init(in_port_t port, int no_of_connections);
int error_handler(int error_code);
in_port_t random_port_generator(void);
int server_data_transfer(int socket);

int main(int argc, char *argv[]) {

  char *filepath = argv[1];
  char *client_ip = argv[2];

  int fd = server_init(random_port_generator(), 10);

  if (fd < 0) {
    error_handler(fd);
    return EXIT_FAILURE;
  }

  int error_code = server_data_transfer(fd);

  if (error_code < 0) {
    error_handler(error_code);
    return EXIT_FAILURE;
  }

  close(fd);
  return EXIT_SUCCESS;
}

in_port_t random_port_generator(void) {

  srand((unsigned int)time(NULL));

  in_port_t port =
      (in_port_t)(rand() % (max_port_value - max_privelleged_port - 1) +
                  max_privelleged_port + 1);

  return port;
}

int server_init(in_port_t port, int no_of_connections) {

  int fd = socket(PF_INET6, SOCK_STREAM, 0);

  if (fd == -1) {
    return fd;
  }

  struct sockaddr_in6 server_setup;

  memset(&server_setup, 0, sizeof(server_setup));

  server_setup.sin6_addr = in6addr_any;
  server_setup.sin6_port = port;
  server_setup.sin6_family = AF_INET6;

  int exit_code =
      bind(fd, (struct sockaddr *)&server_setup, sizeof(server_setup));

  if (exit_code == -1) {

    return -errno;
  }
  exit_code = listen(fd, no_of_connections);

  if (exit_code == -1) {
    return -errno;
  }

  return fd;
}

int server_data_transfer(int socket) {

  struct sockaddr_in6 client;

  socklen_t client_size = sizeof(client_size);

  int fd = accept(socket, (struct sockaddr *)&client, &client_size);

  if (fd == -1) {
    return -errno;
  }

  return 0;
}

int error_handler(int error_code) {

  char *error_string;

  switch (error_code) {

  default:
    error_string = strerror(-error_code);
  }

  write(2, error_string, strlen(error_string));

  return EXIT_FAILURE;
}