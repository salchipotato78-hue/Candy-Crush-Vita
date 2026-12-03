/*
 * crashlog.c
 *
 * Escribe crash.log en DATA_PATH. Cada línea se guarda en disco en el momento,
 * porque en la Vita un acceso inválido puede terminar el proceso sin pasar por
 * ningún manejador de usuario.
 */

#include "utils/crashlog.h"

#include <psp2/io/fcntl.h>

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CRASHLOG_PATH DATA_PATH "crash.log"

static void raw_write(const char *s, size_t n) {
    SceUID fd = sceIoOpen(CRASHLOG_PATH, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_APPEND, 0777);
    if (fd < 0)
        return;
    sceIoWrite(fd, s, (SceSize)n);
    sceIoClose(fd);
}

void crashlog_append(const char *text) {
    char out[2048];
    size_t j = 0;

    for (size_t i = 0; text[i] && j < sizeof(out) - 2; i++) {
        if (text[i] == '\x1B') {
            /* Saltar secuencias de color ESC [ ... letra */
            if (text[i + 1] == '[') {
                i += 2;
                while (text[i] && !((text[i] >= 'A' && text[i] <= 'Z') ||
                                    (text[i] >= 'a' && text[i] <= 'z')))
                    i++;
            }
            if (!text[i])
                break;
            continue;
        }
        if (text[i] == '\n' || text[i] == '\r')
            continue;
        out[j++] = text[i];
    }
    out[j++] = '\n';
    raw_write(out, j);
}

static void on_fatal_signal(int sig) {
    const char *name;
    char msg[96];
    int n;

    switch (sig) {
        case SIGSEGV: name = "SIGSEGV"; break;
        case SIGBUS:  name = "SIGBUS";  break;
        case SIGILL:  name = "SIGILL";  break;
        case SIGFPE:  name = "SIGFPE";  break;
        case SIGABRT: name = "SIGABRT"; break;
        default:      name = "desconocida"; break;
    }
    n = snprintf(msg, sizeof(msg), "CRASH: señal %d (%s) recibida, el proceso termina\n", sig, name);
    if (n > 0)
        raw_write(msg, (size_t)n);

    _Exit(128 + sig);
}

void crashlog_begin(void) {
    SceUID fd = sceIoOpen(CRASHLOG_PATH, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
    if (fd >= 0) {
        static const char header[] = "=== Inicio de Candy Crush (Vita) ===\n";
        sceIoWrite(fd, header, sizeof(header) - 1);
        sceIoClose(fd);
    }

    signal(SIGSEGV, on_fatal_signal);
    signal(SIGBUS,  on_fatal_signal);
    signal(SIGILL,  on_fatal_signal);
    signal(SIGFPE,  on_fatal_signal);
    signal(SIGABRT, on_fatal_signal);
}
