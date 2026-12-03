/*
 * Driver JNI para libcandycrushsaga.so (King, Candy Crush Saga, ARMv7, 2014).
 *
 * Firmas verificadas desensamblando las exportaciones Java_com_king_core_NativeApplication_*
 * (capstone sobre el .so del APK; ver docs/SYMBOLS.md):
 *   create(env, obj, int a, int b, int c)           a/b/c: significado sin verificar
 *   init(env, obj, int w, int h, int c)             w/h: resolución; c: sin verificar
 *   updateScreenSize(env, obj, int w, int h)        verificado
 *   updateOrientation(env, obj, int orientation)    verificado (int)
 *   step(env, obj, float dt)                        verificado (float -> s11, acumula en double)
 *   onKeyDown / onKeyUp(env, obj, int keycode)      verificado
 *   onTouchEvent(env, obj, int id, int action, int x, int y)
 *       action usa códigos Android: 0 DOWN, 1 UP, 2 MOVE, 3 CANCEL (el switch del
 *       nativo los traduce a sus códigos internos 0,3,1,4). x,y son int.
 *
 * Pendiente: semántica de create/init, y valores de orientation.
 */
#include "driver.h"

#include <stdio.h>
#include <falso_jni/FalsoJNI.h>
#include "utils/logger.h"

typedef JNIEnv *JNIEnvPtr;
typedef void   *JObj;

typedef void (*fn_create)(JNIEnvPtr, JObj, int32_t, int32_t, int32_t);
typedef void (*fn_init)(JNIEnvPtr, JObj, int32_t, int32_t, int32_t);
typedef void (*fn_void)(JNIEnvPtr, JObj);
typedef void (*fn_int1)(JNIEnvPtr, JObj, int32_t);
typedef void (*fn_int2)(JNIEnvPtr, JObj, int32_t, int32_t);
typedef void (*fn_step)(JNIEnvPtr, JObj, float);
typedef int32_t (*fn_onload)(JavaVM *, void *);
typedef void (*fn_touch)(JNIEnvPtr, JObj, int32_t, int32_t, int32_t, int32_t);

#define ANDROID_ACTION_DOWN 0
#define ANDROID_ACTION_UP   1
#define ANDROID_ACTION_MOVE 2

static so_module *g_mod;
static JNIEnvPtr  g_env;
static char       fake_app_obj[64];
static JObj       g_app = fake_app_obj;
static int        g_portrait;

#define SYM(fn) ((void *)so_symbol(g_mod, "Java_com_king_core_NativeApplication_" fn))

static fn_create p_create;
static fn_init   p_init;
static fn_void   p_destroy;
static fn_step   p_step;
static fn_int2   p_size;
static fn_int1   p_orient, p_key_down, p_key_up;
static fn_touch  p_touch;

static int resolve_all(void) {
    p_create   = SYM("create");
    p_init     = SYM("init");
    p_step     = SYM("step");
    p_destroy  = SYM("destroy");
    p_size     = SYM("updateScreenSize");
    p_orient   = SYM("updateOrientation");
    p_key_down = SYM("onKeyDown");
    p_key_up   = SYM("onKeyUp");
    p_touch    = SYM("onTouchEvent");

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

    /* JNI_OnLoad guarda el JavaVM* en una global del .so (0x63ddf4). Sin esta
     * llamada, create() dereferencia NULL en 0x2f8170 (data abort). */
    fn_onload onload = (fn_onload)so_symbol(g_mod, "JNI_OnLoad");
    if (onload) {
        int32_t ver = onload(&jvm, NULL);
        l_debug("JNI_OnLoad devolvió 0x%x", ver);
    } else {
        l_fatal("Falta JNI_OnLoad en libcandycrushsaga.so.");
        return -1;
    }

    p_create(g_env, g_app, 0, 0, 0);          /* PENDIENTE: valores reales de a/b/c */
    if (p_size)  p_size(g_env, g_app, 960, 544);
    if (p_orient) p_orient(g_env, g_app, 0);  /* PENDIENTE: valor de horizontal */
    p_init(g_env, g_app, 960, 544, 0);        /* PENDIENTE: valor de c */

    l_success("Candy Crush Saga: motor inicializado.");
    return 0;
}

void candy_frame(void) {
    /* dt fijo a 60 Hz; el nativo lo acumula en un double. */
    p_step(g_env, g_app, 1.0f / 60.0f);
}

void candy_shutdown(void) {
    if (p_destroy)
        p_destroy(g_env, g_app);
}

/* Vertical: pide al juego la resolución 544x960 y su orientación.
 * El escalado del viewport en el Vita sigue pendiente (ver README). */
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

/* action: códigos Android (ANDROID_ACTION_*). id: puntero del MotionEvent. */
void candy_touch(int32_t id, int32_t action, int32_t x, int32_t y) {
    if (p_touch) p_touch(g_env, g_app, id, action, x, y);
}
