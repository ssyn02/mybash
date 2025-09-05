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

    printf("PEPE\n");
    return;
}