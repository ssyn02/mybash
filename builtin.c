#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "builtin.h"

bool builtin_is_internal(scommand cmd) {
    assert(cmd != NULL);

    char *cmd_name = scommand_front(cmd);
    return  ((strcmp(cmd_name, "cd") == 0) || 
            (strcmp(cmd_name, "help") == 0) ||
            (strcmp(cmd_name, "exit") == 0));
}

bool builtin_alone(pipeline p) {
    assert(p != NULL);

    return (pipeline_length(p) == 1) && 
           builtin_is_internal(pipeline_front(p));
}

void builtin_run(scommand cmd) {
    char *command_name = scommand_front(cmd);
    if (!strcmp(command_name, "help")) printf("MY-SHELL Version 1.0.0-release (x86_64-pc-linux-2025)\necho Gerbaudo Nicolás '&' Ontivero Nahuel Mauricio '&' Vides Alejo Miguel\n    Los comandos internos son:\n        cd: Intercambia el directorio de trabajo de la shell.\n        help: Imprime este mismo mensaje!\n        exit: Sale de la shell.\n");
    else if (!strcmp(command_name, "exit")) exit(EXIT_SUCCESS);
}