#include <stdlib.h>
#include <stdbool.h>

#include "parsing.h"
#include "parser.h"
#include "command.h"

/*
 * Procesa un argumento normal de un comando simple.
 *   self: comando simple al cual agregar el argumento.
 *   arg: cadena con el argumento a agregar.
 *   parsing_active: puntero a booleano que indica si el parseo continúa.
 * Requires: self != NULL, parsing_active != NULL
 * Ensures: si arg != NULL, el argumento se agrega al comando simple
 *          si arg == NULL, *parsing_active == false
 */
static void handle_normal_arg(scommand *self,
                              char *arg,
                              bool *parsing_active) {
    if (arg == NULL) {
        *parsing_active = false;
    } else {
        scommand_push_back(*self, arg);
    }
}

/*
 * Procesa una redirección de entrada o salida de un comando simple,
 * o finaliza el parseo en caso de error de sintaxis.
 *   self: comando simple al cual agregar la redirección.
 *   arg: nombre del archivo para la redirección.
 *   parsing_active: puntero a booleano que indica si el parseo continúa.
 *   type: tipo de redirección (ARG_INPUT o ARG_OUTPUT).
 * Requires: self != NULL, parsing_active != NULL
 * Ensures: si arg != NULL, la redirección se establece en el comando simple
 *          si arg == NULL, se imprime error de sintaxis, se destruye el
 *          comando, y *parsing_active == false
 */
static void handle_redir_or_fail(scommand *self,
                                 char *arg,
                                 bool *parsing_active,
                                 arg_kind_t type) {
    if (arg == NULL) {
        fprintf(stderr, "mybash: syntax error\n");
        *self = scommand_destroy(*self);
        *parsing_active = false;
    } else if (type == ARG_OUTPUT) {
        scommand_set_redir_out(*self, arg);
    } else if (type == ARG_INPUT) {
        scommand_set_redir_in(*self, arg);
    }
}

/*
 * Parsea un comando simple desde el Parser `p`.
 *   p: parser que provee los argumentos y redirecciones.
 * Returns: comando simple resultante, con sus argumentos y redirecciones.
 *          Devuelve NULL si hubo error de sintaxis.
 * Requires: p != NULL
 * Ensures: si no hubo error, el comando simple contiene todos los argumentos
 *          y redirecciones leídos; si hubo error, res == NULL
 */
static scommand parse_scommand(Parser p) {
    scommand res = scommand_new();
    bool parsing_active = true;
    char *arg = NULL;
    arg_kind_t type = ARG_NORMAL;
    while (!parser_at_eof(p) && parsing_active) {
        parser_skip_blanks(p);
        arg = parser_next_argument(p, &type);
        if (type == ARG_NORMAL) {
            handle_normal_arg(&res, arg, &parsing_active);
        } else {
            handle_redir_or_fail(&res, arg, &parsing_active, type);
        }
    }
    if (scommand_is_empty(res)) res = scommand_destroy(res);
    return res;
}

pipeline parse_pipeline(Parser p) {
    pipeline result = pipeline_new();
    scommand cmd = NULL;
    bool error = false, another_pipe=true, op_background=false, garbage=false;

    cmd = parse_scommand(p);
    error = (cmd==NULL); /* Comando inválido al empezar */
    while (another_pipe && !error) {
        pipeline_push_back(result, cmd);
        parser_op_pipe(p, &another_pipe);
        if (another_pipe) cmd = parse_scommand(p);
        error = (cmd==NULL);
    }
    /* Opcionalmente un OP_BACKGROUND al final */
    parser_op_background(p, &op_background);
    if (op_background) pipeline_set_wait(result, false);
    parser_garbage(p, &garbage);
    if (error) result = pipeline_destroy(result);
    /* Tolerancia a espacios posteriores */
    /* Consumir todo lo que hay inclusive el \n */
    /* Si hubo error, hacemos cleanup */

    return result; // MODIFICAR
}

