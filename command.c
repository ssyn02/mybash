#include <stdlib.h>
#include <stdbool.h>
#include <glib.h>
#include <assert.h>
#include "command.h"

struct scommand_s {
      GQueue * command_args;
      char * redir_out;
      char * redir_in;
};

struct pipeline_s {
    GQueue * commands;
    bool await;
};

scommand scommand_new(void){
    scommand command = malloc(sizeof(struct scommand_s));
    assert(command!=NULL);
    command->command_args = g_queue_new();
    command->redir_in = NULL;
    command->redir_out = NULL;
    return command;
}

scommand scommand_destroy(scommand self){
    assert(self!=NULL);
    g_queue_free(self->command_args);
    free(self->redir_in);
    free(self->redir_out);
    free(self);
    return self = NULL;
}

pipeline pipeline_new(void){
    pipeline pipe = malloc(sizeof(struct pipeline_s));
    assert(pipe!=NULL);
    pipe->commands = g_queue_new();
    pipe->await = true;
    return pipe;
}

pipeline pipeline_destroy(pipeline self){
    assert(self!=NULL);
    g_queue_free(self->commands);
    free(self);
    return self = NULL;
}