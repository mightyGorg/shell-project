#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <unistd.h>
#include <wordexp.h>
#include <sys/wait.h>

#include "utils.h"

char *PATH = NULL;

int main(int argc, char *argv[]) {
  Session session;
  CommandResult result;
  wordexp_t p;

  PATH = getenv("PATH");

  session.cwd = malloc(1024 * sizeof(char));
  getcwd(session.cwd, 1024);

  while(1) {
    setbuf(stdout, NULL);
    printf("$ ");

    char *line = get_line();
    wordexp(line, &p, 0);

    result = check_command(&p, &session);

    wordfree(&p);

    if (result.exit_code == 1 || result.exit_code == 0) {
      free(line);
      free(session.cwd);
      return result.exit_code; 
    }

    print_result(result);
    free(line);
  }
}


