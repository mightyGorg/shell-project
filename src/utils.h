#ifndef UTILS_H
#define UTILS_H

#include <wordexp.h>

#define PATH_LIST_SEPARATOR ":"

extern char *PATH;

typedef struct {
  char *cwd;
} Session;

typedef struct {
  int exit_code;
  char* message;
} CommandResult;

char *get_line();

int get_exit_code(wordexp_t *p);
int check_path(char *command, char *buffer);
int open_and_check(char *path, char *command);
int is_accessible(char *path);

void print_result(CommandResult result);
void get_full_path(char *path, char *command, char *buffer);

CommandResult check_command(wordexp_t *p, Session *session);


#endif // !UTILS_H
