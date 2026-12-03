# Candy Crush Saga – PS Vita port (en desarrollo)

Port del APK de Candy Crush Saga (King, Android, binario nativo ARMv7 de 2014)
a PS Vita mediante un loader de `.so` (so_util + FalsoJNI + vitaGL), el mismo
patrón que el port de Sonic 1. El binario `.so` y los datos del juego **no** se
incluyen en este repositorio.

## Qué necesitas

- Tu propia copia legal del APK de Candy Crush Saga.
- Un PS Vita con homebrew (taiHEN, VitaShell) y `kubridge.skprx` instalado.
- Compilar con GitHub Actions (workflow `build.yml`) o VitaSDK-softfp en local.

## Archivos del juego (no se suben al repo)

1. Abre el APK con un explorador ZIP y extrae `lib/armeabi-v7a/libcandycrushsaga.so`.
2. Copia la carpeta `assets/` del APK tal cual.
3. En el Vita, colócalos en `ux0:data/candycrush/` (el `.so` como `libcandycrushsaga.so`).

## Compilar

```sh
git clone <url-de-este-repo>
cd candy-crush-vita
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Controles

- Táctil: arrastrar caramelos.
- Combo L1+R1+START: alterna horizontal y vertical (pendiente de verificar el escalado).

## Estado

- [x] Proyecto renombrado (título `CNDY00001`, VPK `candy_crush_vita`).
- [x] LiveArea con icon0, pic0, bg0 y startup en tamaños de Vita.
- [x] Driver para `NativeApplication` (create, init, step, destroy).
- [x] Stubs para los 36 símbolos que el `.so` importa y el loader no tenía.
- [x] Combo L1+R1+START que cambia el modo, con el aviso al juego.
- [x] Firmas de las funciones JNI verificadas por desensamblado (ver docs/SYMBOLS.md). Quedan sin verificar los significados de `create`/`init`.
- [x] Entrada táctil: `onTouchEvent(id, action, x, y)` con códigos Android; el handler de la base ya la conecta.
- [ ] Valores de `create`/`init`/`updateOrientation`, hoy 0 y 960x544.
- [ ] Escalado vertical con glViewport o blit de la FBO; hoy sólo se pide al juego el cambio de tamaño.
- [ ] Probar arranque, gráficos, audio y servidores de King en hardware (es build de 2014: puede no conectar).
- [x] Dependencias (FalsoJNI, so_util, vitaGL) incluidas directamente en `lib/`, sin submódulos.
- [ ] Compilar y validar el workflow en GitHub Actions (el primer intento falló por submódulos vacíos).

## Créditos

- Loader: solobop / soloader-boilerplate y so_util, de Volodymyr Atamanenko, basado en el trabajo de TheFloW.
- FalsoJNI y vitaGL, de Rinnegatamante y colaboradores.
- Candy Crush Saga © King. Este proyecto no está afiliado a King.

## Licencia

Ver `LICENSE` (heredada del template). El código de este port no incluye assets de King.
