/*
 * crashlog.h
 *
 * Log en disco (DATA_PATH "crash.log") con las líneas de log del port y
 * manejadores de señales fatales. Sirve para saber en qué punto murió el juego.
 */

#ifndef CANDY_CRASHLOG_H
#define CANDY_CRASHLOG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Vacía crash.log, escribe la cabecera e instala los manejadores de señales. */
void crashlog_begin(void);

/* Añade una línea (sin códigos de color) al log. Abre y cierra el archivo en
 * cada llamada para que el contenido llegue al almacenamiento aunque el proceso
 * muera justo después. */
void crashlog_append(const char *text);

#ifdef __cplusplus
}
#endif

#endif /* CANDY_CRASHLOG_H */
