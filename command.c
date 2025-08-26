#include <stdlib.h>
#include <stdbool.h>
#include <glib.h>
#include <assert.h>
#include "command.h"

struct scommand_s {
      GQueue * command_args;
      char * redir_out;
      char * redir_in;
} scomm;

scommand scommand_new(void) {
    scommand command = malloc(sizeof(scomm));
    assert(command!=NULL);
    command->command_args = g_queue_new();
    command->redir_in = NULL;
    command->redir_out = NULL;
    return command;
}

scommand scommand_destroy(scommand self) {
    assert(self!=NULL);
    g_queue_free(self->command_args);
    free(self->redir_in);
    free(self->redir_out);
    free(self);
    return self = NULL;
}

void scommand_push_back(scommand self, char * argument) {
    assert(self!=NULL && argument!=NULL);
    g_queue_push_head(self->command_args, argument);
}

void scommand_pop_front(scommand self) {
    assert(self!=NULL);
    g_queue_pop_tail(self->command_args);
}

void scommand_set_redir_in(scommand self, char * filename) {
    assert(self!=NULL);
    free(self->redir_in);
    self->redir_in = strdup(filename);
}

void scommand_set_redir_out(scommand self, char * filename) {
    assert(self!=NULL);
    free(self->redir_out);
    self->redir_out = strdup(filename);
}

bool scommand_is_empty(const scommand self) {
    assert(self!=NULL);
    return g_queue_is_empty(self->command_args);
}

unsigned int scommand_length(const scommand self) {
    assert(self!=NULL);
    return g_queue_get_length(self->command_args);
}

char * scommand_front(const scommand self) {
    assert(self!=NULL);
    return g_queue_peek_tail(self->command_args);
}

char * scommand_get_redir_in(const scommand self) {
    assert(self!=NULL);
    return self->redir_in;
}

char * scommand_get_redir_out(const scommand self) {
    assert(self!=NULL);
    return self->redir_out;
}

char * scommand_to_string(const scommand self);


struct pipeline_s {
    GQueue * commands;
    bool await;
} pipel;

pipeline pipeline_new(void) {
    pipeline pipe = malloc(sizeof(pipel));
    assert(pipe!=NULL);
    pipe->commands = g_queue_new();
    pipe->await = true;
    return pipe;
}

pipeline pipeline_destroy(pipeline self) {
    assert(self!=NULL);
    g_queue_free(self->commands);
    free(self);
    return self = NULL;
}

void pipeline_push_back(pipeline self, scommand sc) {
    assert(self!=NULL && sc!=NULL);
    g_queue_push_head(self->commands, sc);
}

void pipeline_pop_front(pipeline self) {
    assert(self!=NULL);
    g_queue_pop_tail(self->commands);
}

void pipeline_set_wait(pipeline self, const bool w) {
    assert(self!=NULL);
    self->await = w;
}

bool pipeline_is_empty(const pipeline self) {
    assert(self!=NULL);
    return g_queue_is_empty(self->commands);
}

unsigned int pipeline_length(const pipeline self) {
    assert(self!=NULL);
    return g_queue_get_length(self->commands);
}

scommand pipeline_front(const pipeline self) {
    assert(self!=NULL);
    return g_queue_peek_tail(self->commands);
}

bool pipeline_get_wait(const pipeline self) {
    assert(self!=NULL);
    return self->await;
}

char * pipeline_to_string(const pipeline self);