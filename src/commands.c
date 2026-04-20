#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/errno.h>
#include <unistd.h>
#include <wordexp.h>
#include <sys/wait.h>
#include <dirent.h>

#include "utils.h"

void run_cd(wordexp_t *p, Session *session, CommandResult *result) {
  if (chdir(p->we_wordv[1]) == 0) {

    char cwd[1024];

    if(getcwd(cwd, 1024) != NULL) {
      char *tmp = realloc(session->cwd, strlen(cwd) + 1);

      if (!tmp) {
        snprintf(result->message, sizeof(result->message), "mem allocation failed");
        return;
      }

      session->cwd = tmp;
      strcpy(session->cwd, cwd);
    }
  }
  else {
    size_t msg_size = strlen(p->we_wordv[1]) + 32;
    char *tmp = realloc(result->message, msg_size);
    if (!tmp) {
        snprintf(result->message, sizeof(result->message), "mem allocation failed");
        return;
      }
    result->message = tmp;
    snprintf(result->message, msg_size, "cd: %s: No such file or directory", p->we_wordv[1]);
    return;
  };
};

char *run_pwd(Session *session) {
  char *cwd_copy = malloc(strlen(session->cwd));
  strcpy(cwd_copy, session->cwd);
  return cwd_copy;
}

char *run_echo(wordexp_t *p) {
  char echo[1024] = "";
  int count = 1;

  while(p->we_wordv[count] != NULL) {
    strcat(echo, p->we_wordv[count]);
    strcat(echo, " ");
    count++;
  }

  char *result = malloc(strlen(echo) + 1);
  strcpy(result, echo);

  return result;
}

char *run_type(wordexp_t *p) {
  char *command = p->we_wordv[1];

  if (!command) {
    char *message = strdup("type: missing operand");
    return message;
  }

  if (strcmp(command, "exit") == 0 || 
      strcmp(command, "echo") == 0 || 
      strcmp(command, "type") == 0 ||
      strcmp(command, "pwd") == 0) {

    char *message = malloc(strlen(command) + 25);
    sprintf(message, "%s is a shell builtin", command);

    return message;
  } 

  char path_buff[1024] = "";

  if (check_path(command, path_buff) == 0) {

    char *message = malloc(strlen(command) + strlen(path_buff) + 8); 
    sprintf(message, "%s is %s", command, path_buff);

    return message;
  } else {

    char *message = malloc(strlen(command) + 15);
    sprintf(message, "%s not found", command);

    return message;
  }
}
