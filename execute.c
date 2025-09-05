#include <assert.h>
#include <glib.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "command.h"
#include "execute.h"
#include "builtin.h"

void execute_pipeline(pipeline apipe) {
    
    if (builtin_alone(apipe)) builtin_run(pipeline_front(apipe));
    scommand command;
    while (!pipeline_is_empty(apipe)){
        command = pipeline_front(apipe);
        pipeline_pop_front(apipe);
        unsigned int length = scommand_length(command);
        char *command_array[length+1];
        for (int i=0; i < length - 1; i++){
            command_array[i] = strdup(scommand_front(command));
            scommand_pop_front(command);
        }
        command_array[length] = NULL;
        // ls -l ej1.c > out < in
        fork();
        execvp(command_array[0], command_array);
        if (scommand_get_redir_in(command) != NULL){
            open(scommand_get_redir_in(command));
        }
        if (scommand_get_redir_out(command) != NULL){
            
        }
    }

    return;
}