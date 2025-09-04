#include <assert.h>
#include <glib.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "command.h"
#include "execute.h"

void execute_pipeline(pipeline apipe){
    assert(apipe!=NULL);

    scommand primer_scommand = pipeline_front(apipe);
    
    unsigned int length = pipeline_length(apipe);
    if(length == 0) printf("Execute recibió un pipeline vacío\n");
    else if(length == 1){
        if(!strcmp(scommand_front(primer_scommand), "cd")) printf("Se encaraga BUILTIN de CD\n");
        else if(!strcmp(scommand_front(primer_scommand), "help")) printf("Se encaraga BUILTIN de HELP\n");
        else if(!strcmp(scommand_front(primer_scommand), "exit")) printf("Se encaraga BUILTIN de EXIT\n");
    }
    
    printf("PEPE\n");
    return;
}