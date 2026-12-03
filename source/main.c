#include "utils/init.h"
#include "utils/glutil.h"
#include "candy/driver.h"

#include <psp2/kernel/threadmgr.h>

#include <falso_jni/FalsoJNI.h>
#include <so_util/so_util.h>

#ifndef NDK_PORT
#include "reimpl/controls.h"
#endif

int _newlib_heap_size_user = 256 * 1024 * 1024;

#ifdef USE_SCELIBC_IO
int sceLibcHeapSize = 4 * 1024 * 1024;
#endif

so_module so_mod;

/* Keycodes Android de los botones usados por el combo de orientación. */
#define ANDROID_ACTION_DOWN 0
#define ANDROID_ACTION_UP   1
#define ANDROID_ACTION_MOVE 2

#define KC_L1     102
#define KC_R1     103
#define KC_START  108

static int held_l1, held_r1, held_start;
static int combo_latched;

int main() {
    soloader_init_all();
    gl_init();

    if (candy_init(&so_mod, DATA_PATH, DATA_PATH "saves/") < 0) {
        /* TODO: mostrar error con utils/dialog.h */
        sceKernelExitDeleteThread(0);
    }

    while (1) {
#ifndef NDK_PORT
        controls_poll();
#endif
        candy_frame();
        gl_swap();
    }

    candy_shutdown();
    sceKernelExitDeleteThread(0);
}

#ifndef NDK_PORT
void controls_handler_key(int32_t keycode, ControlsAction action) {
    int down = (action == CONTROLS_ACTION_DOWN);

    switch (keycode) {
        case KC_L1:    held_l1 = down;    break;
        case KC_R1:    held_r1 = down;    break;
        case KC_START: held_start = down; break;
        default: break;
    }

    /* Combo L1+R1+START: se activa una vez por pulsación, no en cada frame. */
    if (held_l1 && held_r1 && held_start) {
        if (!combo_latched) {
            combo_latched = 1;
            candy_set_portrait(!candy_is_portrait());
        }
    } else {
        combo_latched = 0;
    }

    candy_key(keycode, (int32_t)action);
}

void controls_handler_touch(int32_t id, float x, float y, ControlsAction action) {
    /* ControlsAction: UP=0, DOWN=1, MOVE=2 -> códigos Android que espera el nativo. */
    int32_t a;
    switch (action) {
        case CONTROLS_ACTION_DOWN: a = ANDROID_ACTION_DOWN; break;
        case CONTROLS_ACTION_UP:   a = ANDROID_ACTION_UP;   break;
        default:                   a = ANDROID_ACTION_MOVE; break;
    }
    /* TODO vertical: transformar x,y al espacio del juego (544x960). */
    candy_touch(id, a, (int32_t)x, (int32_t)y);
}

void controls_handler_analog(ControlsStickId which, float x, float y, ControlsAction action) {
    (void)which; (void)x; (void)y; (void)action;
}
#endif
