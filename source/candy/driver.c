/*
 * Driver JNI para libcandycrushsaga.so (King, Candy Crush Saga, ARMv7, 2014).
 *
 * Exportaciones confirmadas con readelf sobre el .so:
 *   Java_com_king_core_NativeApplication_{create,init,destroy,step,
 *       updateScreenSize,updateOrientation,onKeyDown,onKeyUp,onTouchEvent,
 *       onSystemEvent,onBackKeyDown,onBackKeyUp}
 *
 * PENDIENTE DE VERIFICAR (desensamblar cada función antes de confiar):
 *   - firmas exactas de create/init/updateScreenSize/updateOrientation
 *   - onTouchEvent recibe un objeto MotionEvent de Java; aquí queda como no-op
 *     hasta montar un objeto falso o sustituirlo por una ruta sin MotionEvent.
 */
#include "driver.h"

#include <stdio.h>
#include <falso_jni/FalsoJNI.h>
#include "utils/logger.h"

typedef JNIEnv *JNIEnvPtr;
typedef void   *JObj;
typedef void   *JStr;

typedef void (*fn_void)(JNIEnvPtr, JObj);
typedef void (*fn_int1)(JNIEnvPtr, JObj, int32_t);
typedef void (*fn_int2)(JNIEnvPtr, JObj, int32_t, int32_t);

static so_module *g_mod;
static JNIEnvPtr  g_env;
static char       fake_app_obj[64];
static JObj       g_app = fake_app_obj;
static int        g_portrait;

#define SYM(fn) ((void *)so_symbol(g_mod, "Java_com_king_core_NativeApplication_" fn))

static fn_void p_create, p_init, p_step, p_destroy;
static fn_int2 p_size;
static fn_int1 p_orient;
static fn_int1 p_key_down, p_key_up;

static int resolve_all(void) {
    p_create  = SYM("create");
    p_init    = SYM("init");
    p_step    = SYM("step");
    p_destroy = SYM("destroy");
    p_size    = SYM("updateScreenSize");
    p_orient  = SYM("updateOrientation");
    p_key_down = SYM("onKeyDown");
    p_key_up   = SYM("onKeyUp");

    if (!p_create || !p_init || !p_step) {
        l_fatal("Faltan exportaciones obligatorias de NativeApplication en libcandycrushsaga.so.");
        return -1;
    }
    return 0;
}

int candy_init(so_module *mod, const char *data_dir, const char *save_file) {
    (void)data_dir;
    (void)save_file;
    g_mod = mod;
    if (resolve_all() < 0)
        return -1;

    g_env = &jni; /* JNIEnv de FalsoJNI, inicializado en soloader_init_all() */

    p_create(g_env, g_app);
    /* Resolución real del Vita: 960x544 en horizontal. */
    if (p_size) p_size(g_env, g_app, 960, 544);
    if (p_orient) p_orient(g_env, g_app, 0); /* 0 = horizontal, pendiente de verificar */
    p_init(g_env, g_app);

    l_success("Candy Crush Saga: motor inicializado.");
    return 0;
}

void candy_frame(void) {
    if (p_step)
        p_step(g_env, g_app);
}

void candy_shutdown(void) {
    if (p_destroy)
        p_destroy(g_env, g_app);
}

/* Giro vertical/horizontal. El modo vertical se pide al juego con su propio
 * updateOrientation/updateScreenSize; el escalado del viewport queda pendiente
 * (ver README, sección Estado). */
void candy_set_portrait(int on) {
    g_portrait = on ? 1 : 0;
    if (p_orient) p_orient(g_env, g_app, g_portrait);
    if (p_size) {
        if (g_portrait) p_size(g_env, g_app, 544, 960);
        else            p_size(g_env, g_app, 960, 544);
    }
    l_debug("Candy: orientación %s", g_portrait ? "vertical" : "horizontal");
}

int candy_is_portrait(void) {
    return g_portrait;
}

/* keycode Android; action: 1 = pulsado, 0 = soltado. */
void candy_key(int32_t keycode, int32_t action) {
    if (action == 1 && p_key_down) p_key_down(g_env, g_app, keycode);
    else if (action == 0 && p_key_up) p_key_up(g_env, g_app, keycode);
}
