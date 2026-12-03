#include <falso_jni/FalsoJNI.h>
#include <falso_jni/FalsoJNI_Impl.h>
#include <falso_jni/FalsoJNI_Logger.h>

// Implementada en lib/falso_jni/FalsoJNI.c; no está expuesta en los headers.
jstring NewStringUTF(JNIEnv* env, const char* bytes);

/*
 * JNI Methods
*/

// Directorio de datos del juego en la Vita (el mismo que usa config.txt).
#define CANDY_DATA_DIR "ux0:/data/candycrush"

// Objeto de marcador para com.king.core.FileSystem: el juego solo necesita
// un objeto no nulo; sus métodos no tienen estado que mantener aquí.
static char candy_filesystem_obj[1];

// Context.getHomeDirectory() / getCacheDirectory(): devuelven una ruta válida.
// Antes no estaban implementados, GetMethodID devolvía NULL y el juego usaba
// ese puntero nulo, lo que provocaba el crash al arrancar.
static jobject jni_getHomeDirectory(jmethodID id, va_list args) {
    return (jobject)NewStringUTF(NULL, CANDY_DATA_DIR);
}

static jobject jni_getCacheDirectory(jmethodID id, va_list args) {
    return (jobject)NewStringUTF(NULL, CANDY_DATA_DIR);
}

// com.king.core.FileSystem(Context): constructor, devuelve el marcador no nulo.
static jobject jni_newFileSystem(jmethodID id, va_list args) {
    return (jobject)candy_filesystem_obj;
}

// Device.getDeviceId(Context): identificador fijo, la Vita no expone IMEI.
static jobject jni_getDeviceId(jmethodID id, va_list args) {
    return (jobject)NewStringUTF(NULL, "0000000000000000");
}

// Context.getPackageVersionName(): versión de la app (APP_INFO del core dump).
static jobject jni_getPackageVersionName(jmethodID id, va_list args) {
    return (jobject)NewStringUTF(NULL, "01.00");
}

// Métodos void: no tienen valor de retorno y su efecto no se necesita en la Vita.
static void jni_voidNoop(jmethodID id, va_list args) {
}

NameToMethodID nameToMethodId[] = {
    { 200, "getHomeDirectory",              METHOD_TYPE_OBJECT },
    { 201, "getCacheDirectory",             METHOD_TYPE_OBJECT },
    { 202, "com/king/core/FileSystem/<init>", METHOD_TYPE_OBJECT },
    { 203, "getDeviceId",                   METHOD_TYPE_OBJECT },
    { 204, "getPackageVersionName",         METHOD_TYPE_OBJECT },
    { 205, "enable",                        METHOD_TYPE_VOID },
    { 206, "setupPlatform",                 METHOD_TYPE_VOID },
    { 207, "setAllowedOrientations",        METHOD_TYPE_VOID },
};

MethodsBoolean methodsBoolean[] = {};
MethodsByte methodsByte[] = {};
MethodsChar methodsChar[] = {};
MethodsDouble methodsDouble[] = {};
MethodsFloat methodsFloat[] = {};
MethodsInt methodsInt[] = {};
MethodsLong methodsLong[] = {};
MethodsObject methodsObject[] = {
    { 200, jni_getHomeDirectory },
    { 201, jni_getCacheDirectory },
    { 202, jni_newFileSystem },
    { 203, jni_getDeviceId },
    { 204, jni_getPackageVersionName },
};
MethodsShort methodsShort[] = {};
MethodsVoid methodsVoid[] = {
    { 205, jni_voidNoop },
    { 206, jni_voidNoop },
    { 207, jni_voidNoop },
};

/*
 * JNI Fields
*/

// System-wide constant that applications sometimes request
// https://developer.android.com/reference/android/content/Context.html#WINDOW_SERVICE
char WINDOW_SERVICE[] = "window";

// System-wide constant that's often used to determine Android version
// https://developer.android.com/reference/android/os/Build.VERSION.html#SDK_INT
// Possible values: https://developer.android.com/reference/android/os/Build.VERSION_CODES
const int SDK_INT = 19; // Android 4.4 / KitKat

NameToFieldID nameToFieldId[] = {
		{ 0, "WINDOW_SERVICE", FIELD_TYPE_OBJECT }, 
		{ 1, "SDK_INT", FIELD_TYPE_INT },
};

FieldsBoolean fieldsBoolean[] = {};
FieldsByte fieldsByte[] = {};
FieldsChar fieldsChar[] = {};
FieldsDouble fieldsDouble[] = {};
FieldsFloat fieldsFloat[] = {};
FieldsInt fieldsInt[] = {
		{ 1, SDK_INT },
};
FieldsObject fieldsObject[] = {
		{ 0, WINDOW_SERVICE },
};
FieldsLong fieldsLong[] = {};
FieldsShort fieldsShort[] = {};

__FALSOJNI_IMPL_CONTAINER_SIZES
