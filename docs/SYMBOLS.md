# Símbolos de libcandycrushsaga.so

Obtenidos con `readelf --dyn-syms` sobre `lib/armeabi-v7a/libcandycrushsaga.so` del APK.

## Exportados (JNI, llamados desde source/candy/driver.c)

Firmas verificadas por desensamblado (capstone) de cada función y de sus llamadas internas:

| Función | Argumentos | Estado |
|---|---|---|
| `create(env, obj, a, b, c)` | 3 enteros | tipo verificado, significado no |
| `init(env, obj, w, h, c)` | 3 enteros; forma una config {w, h, c, fps=30, flags} | tipo verificado, `c` no |
| `updateScreenSize(env, obj, w, h)` | 2 enteros | verificado |
| `updateOrientation(env, obj, o)` | 1 entero | verificado; valores no |
| `step(env, obj, dt)` | 1 float (dt) | verificado |
| `onKeyDown` / `onKeyUp(env, obj, keycode)` | 1 entero (keycode Android) | verificado |
| `onTouchEvent(env, obj, id, action, x, y)` | 4 enteros | verificado; action usa códigos Android 0/1/2/3 (el switch nativo los traduce a 0/3/1/4) |

Notas:
- `create` y `init` no fueron verificados en semántica; el driver pasa 0 y 960x544.
- Las demás exportaciones (`destroy`, `onAccelerometer`, `onWebView*`, `onKeyboard*`,
  `onMenuKey*`, `onBackKey*`, `onSystemEvent`) no se usan todavía.

- `Java_com_king_core_NativeApplication_create` / `init` / `destroy` / `step`
- `Java_com_king_core_NativeApplication_updateScreenSize` / `updateOrientation`
- `Java_com_king_core_NativeApplication_onKeyDown` / `onKeyUp`
- `Java_com_king_core_NativeApplication_onTouchEvent` (pendiente: recibe MotionEvent)

Las firmas de todas estas funciones están sin verificar. Desensamblar antes de
confiar en los argumentos.

## Importados que el loader no resolvía (añadidos a dynlib.c como stubs)

Stubs no-op (`ret0`): `alarm`, `dup2`, `execl`, `getegid`, `geteuid`, `getgid`,
`getpwuid`, `getuid`, `gettid`, `kill`, `sigaltstack`, `socketpair`.

Stubs no-op de OpenGL ES (revisar: si el juego depende de su valor, romperá):
`glGetAttachedShaders`, `glGetFramebufferAttachmentParameteriv`,
`glGetRenderbufferParameteriv`, `glGetShaderPrecisionFormat`, `glGetUniformfv`,
`glGetUniformiv`, `glGetVertexAttribPointerv`, `glGetVertexAttribfv`,
`glGetVertexAttribiv`, `glIsFramebuffer`, `glIsProgram`, `glIsShader`,
`glReleaseShaderCompiler`, `glShaderBinary`, `glStencilMaskSeparate`,
`glVertexAttrib1f`, `glVertexAttrib1fv`, `glVertexAttrib2f`, `glVertexAttrib2fv`,
`glVertexAttrib3f`, `glVertexAttrib3fv`.

Reales: `sigsetjmp` -> `setjmp`, `siglongjmp` -> `longjmp`. Verificar que el
layout de `sigjmp_buf` en el loader coincida con `jmp_buf`.
