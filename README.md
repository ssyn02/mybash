# Lab 1: MYBASH Sistemas Operativos 2025 FaMAF
---
## Instrucciones de Compilación y Ejecución

* Clona el repositorio y accede al directorio raíz.
* Compilar el proyecto ejecutando:

   ```bash
   make
   ```

* Ejecutar el MYBASH con:

   ```bash
   ./mybash
   ```

---
## Descripción de Archivos Principales

- `mybash.c`: Programa principal, gestiona la lectura y realiza las llamadas a los módulos  de parseo y ejecución.

- `command.c & command.h`: Implementación de las estructuras y funciones para comandos simples y pipelines.

- `strextra.c & strextra.h`: Funciones auxiliares para manejo de cadenas.

- `parsing.c & parsing.h`: Funciones para el análisis sintáctico de la entrada del usuario.

- `builtin.c & builtin.h`: Implementación de comandos internos de MYBASH como cd help y exit.

- `execute.c & execute.h`: Lógica de ejecución de comandos y pipelines, incluyendo manejo de procesos.

- `tests/`: Carpeta con archivos de pruebas unitarias.

---
## Metodología de Trabajo en Equipo

- Integrantes:
	Gerbaudo Nicolás
	Ontivero Nahuel Mauricio
	Vides Alejo Miguel

Luego de hacer en equipo la primera parte del proyecto, en dónde definimos las estructuras, pudimos dividir el trabajo mediante Jira, en dónde asignamos subpartes de los modulos parsing, execute y builtin respectivamente.

Después de un commit inicial cotejamos en conjunto mediante pull requests hasta que todos los integrantes estuvieran conformes con el resultado para pushearlo a producción. También tuvimos reuniones semanales resolver dudas más complejas.

---
## Uso de Asistentes de IA

Fue tentadora la idea de usar asistentes para generar documentación, scripting para el video de presentación y comentarios al código pero no fue necesario.

Si fue útil en los casos de buscar documentación, o implementaciones específicas de las sys calls en el momento de trabajar en execute.c. Pero en múltiples casos fue más una molestia que una ayuda.

---
## Enlace al Video

[Video de entrega](google.com)