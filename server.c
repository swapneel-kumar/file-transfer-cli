#include <errno.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

size_t max_buffer_size = 4096;

int server_init(int no_of_connections);
int error_handler(int error_code);
int server_data_transfer(int socket, void *filebuffer);

int main(void) {

  int fd = server_init(10);

  if (fd < 0) {
    error_handler(fd);
    goto freememory1;
  }

  void *buffer = calloc(max_buffer_size, 1);

  if (buffer == NULL) {
    error_handler(-errno);
    goto freememory2;
  }

  int error_code = server_data_transfer(fd, buffer);

  if (error_code < 0) {
    error_handler(error_code);
    goto freememory2;
  }

  close(fd);
  free(buffer);
  return EXIT_SUCCESS;

freememory1:
  close(fd);
  return EXIT_FAILURE;

freememory2:
  close(fd);
  free(buffer);
  return EXIT_FAILURE;
}

int server_init(int no_of_connections) {

  int fd = socket(PF_INET6, SOCK_STREAM, 0);

  if (fd == -1) {
    return -errno;
  }

  struct sockaddr_in6 server_setup;

  memset(&server_setup, 0, sizeof(server_setup));

  server_setup.sin6_addr = in6addr_any;
  server_setup.sin6_port = 0;
  server_setupjgneolsanfclen v, dvx,
      fdnvb l3kermnflermvlemrp.sin6_family = AF_INET6;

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

int server_data_transfer(int socket, void *filebuffer) {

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