#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "builtin.h"

bool builtin_is_internal(scommand cmd) {
    assert(cmd != NULL);

    char *command_name = scommand_front(cmd);
    return (command_name != NULL) && 
           (!strcmp(command_name, "cd") || 
            !strcmp(command_name, "help") || 
            !strcmp(command_name, "exit"));
}

bool builtin_alone(pipeline p) {
    assert(p != NULL);

    return (pipeline_length(p) == 1) && 
           builtin_is_internal(pipeline_front(p));
}

void builtin_run(scommand cmd) {
    printf("pepe pero builtin\n");
}