/*
 * Copyright (C) 2023 Volodymyr Atamanenko
 *
 * This software may be modified and distributed under the terms
 * of the MIT license. See the LICENSE file for details.
 */

/**
 * @file  patch.c
 * @brief Patching some of the .so internal functions or bridging them to native
 *        for better compatibility.
 */

#include <kubridge.h>
#include <so_util/so_util.h>
#include <stdio.h>
#include <string.h>
#include <vitasdk.h>

#ifdef __cplusplus
extern "C"
{
#endif
	extern so_module so_mod;
#ifdef __cplusplus
};
#endif

#define SCE_KERNEL_MEMBLOCK_TYPE_USER_RX (0x0C20D050)

#include "utils/logger.h"
#include "utils/dialog.h"
#include "reimpl/sys.h"
#include <stdbool.h>

void __kuser_memory_barrier(void) {
	__sync_synchronize();
}

void kuser_patch(void) {
	SceKernelAllocMemBlockKernelOpt opt;
	memset(&opt, 0, sizeof(SceKernelAllocMemBlockKernelOpt));
	opt.size = sizeof(SceKernelAllocMemBlockKernelOpt);
	opt.attr = 0x1;
	opt.field_C = (SceUInt32)0x9A000000;
	if (kuKernelAllocMemBlock("atomic", SCE_KERNEL_MEMBLOCK_TYPE_USER_RX, 0x1000, &opt) < 0)
		fatal_error("Error could not allocate atomic block.");
	kuKernelMemProtect((void *)0x9A000000, (SceSize)0x1000, KU_KERNEL_PROT_EXEC | KU_KERNEL_PROT_READ | KU_KERNEL_PROT_WRITE);

	hook_addr(0x9A000FA0, (uintptr_t)__kuser_memory_barrier);
	hook_addr(0x9A000FC0, (uintptr_t)__atomic_cmpxchg);

	uint32_t patched_addr;
	for (uint32_t addr = so_mod.text_base; addr < so_mod.text_base + so_mod.text_size; addr += 4) {
		uint32_t *a = (uint32_t *)addr;
		if (*a == 0xFFFF0FC0) {
			l_debug("Patching 0x%x -> __kuser_cmpxchg", a);
			patched_addr = 0x9A000FC0;
			kuKernelCpuUnrestrictedMemcpy((void *)(addr), &patched_addr, sizeof(uint32_t));
		}
		else if (*a == 0xFFFF0FA0) {
			l_debug("Patching 0x%x -> __kuser_memory_barrier", a);
			patched_addr = 0x9A000FA0;
			kuKernelCpuUnrestrictedMemcpy((void *)(addr), &patched_addr, sizeof(uint32_t));
		}
	}
}

/* ---- Probe de diagnóstico ----
 * Función del .so en offset 0x1b1a8 (dirección 0x9830b1a8 con base 0x98000000):
 * rellena un arreglo de 44 bytes y luego llama a través de la GOT de
 * pthread_cond_signal (entrada en offset 0x630158). El crash ocurre justo ahí
 * (blx r12 en 0x9830b248). El probe registra cada entrada y el estado de la GOT,
 * y después ejecuta la función original sin cambiar su comportamiento. */
#define PROBE_FUNC_OFF   0x1b1a8u
#define PROBE_GOT_OFF    0x630158u
#define PROBE_FIRST_WORD 0xe92d4070u   /* push {r4, r5, r6, lr} */

static so_hook probe_hook;

static uintptr_t probed_setup(uintptr_t r0, uintptr_t r1, uintptr_t r2, uintptr_t r3) {
	uintptr_t lr = (uintptr_t)__builtin_return_address(0);
	uintptr_t slot = so_mod.load_addr + PROBE_GOT_OFF;
	uint32_t got_val = *(volatile uint32_t *)slot;
	uint32_t got_deref = 0;
	if (got_val & ~1u)
		got_deref = *(volatile uint32_t *)(uintptr_t)(got_val & ~1u);
	l_debug("[PROBE] setup(r0=0x%x) lr=0x%x base=0x%x GOT[0x%x]=0x%x [GOT]=0x%x",
	        (unsigned)r0, (unsigned)lr, (unsigned)so_mod.load_addr,
	        (unsigned)slot, (unsigned)got_val, (unsigned)got_deref);
	uintptr_t ret = SO_CONTINUE(uintptr_t, probe_hook, r0, r1, r2, r3);
	return ret;
}

static void probe_install(void) {
	uintptr_t target = so_mod.load_addr + PROBE_FUNC_OFF;
	uint32_t first = *(volatile uint32_t *)target;
	if (first != PROBE_FIRST_WORD) {
		l_debug("[PROBE] no instalado: 0x%x contiene 0x%x (esperado 0x%x)",
		        (unsigned)target, (unsigned)first, (unsigned)PROBE_FIRST_WORD);
		return;
	}
	probe_hook = hook_addr(target, (uintptr_t)probed_setup);
	l_debug("[PROBE] instalado en 0x%x", (unsigned)target);
}

void so_patch(void) {
	kuser_patch();
	probe_install();
	// Sample hook with symbol name
	// hook_addr((uintptr_t)so_symbol(&so_mod, "_ZN6glitch2os7Printer5printEPKcz"), (uintptr_t)&hookedFunction);
	// Or with offset
	// hook_addr((uintptr_t)so_mod.text_base + 0xdeadbabe, (uintptr_t)&hookedFunction);
	// If you use SO_CONTINUE, define a so_hook before the function and assign to it
	// function_hook = hook_addr(...);
}