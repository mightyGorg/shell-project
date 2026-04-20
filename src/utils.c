#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <wordexp.h>
#include <sys/wait.h>

#include "commands.h"
#include "utils.h"


void print_result(CommandResult result) {
  if (result.message != NULL) {
    printf("%s\n", result.message);
    free(result.message);
  }
}

char *get_line() {
  char *line =  NULL;
  size_t buff = 0;

  size_t bytes = getline(&line, &buff, stdin);

  line[bytes - 1] = '\0';

  return line;
}

int get_exit_code(wordexp_t *p) {
  char *arg = p->we_wordv[1];
  int exit_code;

  if (arg == NULL || (*arg - '0') > 1 || (*arg -'0') < 0) return -1;
  else if (*arg - '0' == 1) return 1;
  else return 0;
}

CommandResult check_command(wordexp_t *p, Session *session) {
  CommandResult result = {.exit_code = -1, .message = NULL};
  char *command = p->we_wordv[0];

  if (strcmp(command, "exit") == 0) {
    result.exit_code = 0;
    return result;
  }  

  if (strcmp(command, "echo") == 0) {
    result.message = run_echo(p);
    return result;
  }

  if (strcmp(command, "type") == 0) {
    result.message = run_type(p);
    return result;
  }

  if (strcmp(command, "pwd") == 0) {
    result.message = run_pwd(session);
    return result;
  }

  if (strcmp(command, "cd") == 0) {
    run_cd(p, session, &result);
    return result;
  }

  char file_path[1024] = "";
  int found = check_path(command, file_path);

  if (found == 0) {
    int status;
    pid_t pid = fork();
    if (pid == 0) {
      execv(file_path, p->we_wordv);
    }
    waitpid(pid, &status, 0);
    return result;
  }

  if (result.exit_code == -1) {
    char *not_found = malloc(strlen(command) + 20);
    sprintf(not_found, "%s: command not found", command);
    result.message = not_found;
  }
  return result;
}

int check_path(char *command, char *buffer) {
  char *path_copy = strdup(PATH); 
  char *dir = strtok(path_copy, PATH_LIST_SEPARATOR);
  int res = 1;

  while(dir != NULL) {
    res = open_and_check(dir, command);
    if (res == 0) {
      get_full_path(dir, command, buffer); 
      free(path_copy);
      return res;
    };

    dir = strtok(NULL, PATH_LIST_SEPARATOR);
  }
  free(path_copy);
  return res;
}

int open_and_check(char *path, char *command) {
  struct dirent *entry;
  DIR *dir = opendir(path);

  if (dir == NULL) {
    return 1;
  }

  while((entry = readdir(dir)) != NULL) {
    if (strcmp(entry->d_name, command) == 0) {

      char full_path[1024];
      get_full_path(path, command, full_path);
      
      if (is_accessible(full_path) == 1) continue;
      return 0;
    }
  }

  closedir(dir);
  return 1;
}

void get_full_path(char *path, char *command, char *buffer) {
  sprintf(buffer, "%s/%s", path, command);
}

int is_accessible(char *path) {
  if (access(path, X_OK) == 0) {
    return 0;
  } else {
    return 1;
  }
}
