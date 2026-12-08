#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int errorhandler(int error_code);

int main() {

  FILE *pgrep = popen("pgrep -f ./server", "r");

  if (pgrep == NULL) {
    errorhandler(-errno);
    goto freememory1;
  }

  char *buffer = calloc(200, sizeof(char));

  if (buffer == NULL) {
    errorhandler(-errno);
    goto freememory2;
  }

  fread(buffer, sizeof(char), 200, pgrep);

  pclose(pgrep);
  free(buffer);
  return EXIT_SUCCESS;

freememory1:
  pclose(pgrep);
  return EXIT_FAILURE;

freememory2:

  pclose(pgrep);
  free(buffer);

  return EXIT_FAILURE;
}

int errorhandler(int error_code) {
  char *error_string;

  switch (error_code) {

  default:
    error_string = strerror(-error_code);
  }

  write(2, error_string, strlen(error_string));

  return EXIT_FAILURE;
}