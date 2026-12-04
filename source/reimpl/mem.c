/*
 * Copyright (C) 2021      Andy Nguyen
 * Copyright (C) 2022      Rinnegatamante
 * Copyright (C) 2022-2023 Volodymyr Atamanenko
 *
 * This software may be modified and distributed under the terms
 * of the MIT license. See the LICENSE file for details.
 */

#include "reimpl/mem.h"
#include "utils/logger.h"

#include <string.h>
#include <malloc.h>
#include <stdio.h>
#include <unistd.h>
#include <psp2/kernel/clib.h>

void *sceClibMemclr(void *dst, size_t len) {
    return sceClibMemset(dst, 0, len);
}

/* Valores de Bionic (el juego los pasa tal cual a mmap). */
#define BIONIC_MAP_ANONYMOUS 0x20

void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offs) {
    (void)addr;
    (void)prot;

    l_warn("mmap(%p, %i, %i, %i, %i, %li)", addr, length, prot, flags, fd, offs);

    if (length == 0) {
        return MAP_FAILED;
    }

    void *ret = malloc(length);
    if (!ret) {
        /* Antes se hacía memset sobre NULL aquí: crash silencioso. */
        l_error("mmap: sin memoria para %u bytes", (unsigned)length);
        return MAP_FAILED;
    }
    memset(ret, 0, length);

    /* Mapeo de fichero: el emulador antes devolvía ceros en vez del contenido. */
    if (fd >= 0 && !(flags & BIONIC_MAP_ANONYMOUS)) {
        off_t saved = lseek(fd, 0, SEEK_CUR);
        if (lseek(fd, offs, SEEK_SET) < 0) {
            free(ret);
            return MAP_FAILED;
        }

        size_t done = 0;
        while (done < length) {
            ssize_t n = read(fd, (char *)ret + done, length - done);
            if (n <= 0)
                break;
            done += (size_t)n;
        }

        if (saved >= 0)
            lseek(fd, saved, SEEK_SET);
    }

    return ret;
}

int munmap(void *addr, size_t length) {
    if (addr) free(addr);
    return 0;
}
