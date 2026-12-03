# Símbolos de libcandycrushsaga.so

Obtenidos con `readelf --dyn-syms` sobre `lib/armeabi-v7a/libcandycrushsaga.so` del APK.

## Exportados (JNI, llamados desde source/candy/driver.c)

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
