#include <errno.h>
#include <stddef.h>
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

  size_t length = strlen(buffer);
  buffer[length - 2] = '\0';
  char ss_command[40] = "ss -lptn | grep ";

  strcat(ss_command, buffer);

  FILE *ss = popen(ss_command, "r");

  if (ss == NULL) {
    errorhandler(-errno);
    goto freememory3;
  }

  fread(buffer, sizeof(char), 200, ss);

  pclose(ss);
  free(buffer);
  return EXIT_SUCCESS;

freememory1:
  pclose(pgrep);
  return EXIT_FAILURE;

freememory2:

  pclose(pgrep);
  free(buffer);

  return EXIT_FAILURE;

freememory3:

  pclose(ss);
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