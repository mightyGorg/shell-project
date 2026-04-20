#ifndef COMMANDS_H
#define COMMANDS_H

#include <wordexp.h>
#include "utils.h"

char *run_echo(wordexp_t *p); 
char *run_type(wordexp_t *p);
char *run_pwd(Session *session);
char *run_cd(wordexp_t *p, Session *session, CommandResult *result);

#endif // !COMMANDS_H
