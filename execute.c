#include <assert.h>
#include <glib.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "command.h"
#include "execute.h"
#include "builtin.h"

void execute_pipeline(pipeline apipe) {
    if(apipe == NULL) return;

    if (builtin_alone(apipe)) {
        builtin_run(pipeline_front(apipe));
        pipeline_pop_front(apipe);
    }
    scommand command;
    while (!pipeline_is_empty(apipe)){
        command = pipeline_front(apipe);
        unsigned int length = scommand_length(command);
        char **command_array = malloc(((length+1) * sizeof(char*)));
        for (unsigned int i=0; i < length; i++){
            command_array[i] = strdup(scommand_front(command));
            scommand_pop_front(command);
        }
        command_array[length] = NULL;
        int fork_result = fork();
        if (fork_result < 0){
            printf("Fork failed\n");
            return;
        } else if (fork_result == 0) {
            execvp(command_array[0], command_array);
            printf("Error\n");
        } else wait(NULL);
        pipeline_pop_front(apipe);
    }

    return;
}