# Candy Crush Saga – PS Vita port 

Port of Candy Crush (1.31.0 ARMv7 2014)
to the PS Vita via a `.so` loader (so_util + FalsoJNI + vitaGL). The `.so` binary and the game data are **not**
included in this repository.

## What do you need

- Your own legal copy of Candy Crush v1.31.0
- A PS Vita with Homwbrew (taiHEN, VitaShell) and with `kubridge.skprx` installed.
  
## The game files

An .apk file is basically a .zip so you can extract it and view its contents:

1. Extract the apk and copy `lib/armeabi-v7a/libcandycrushsaga.so` and copy it to any folder you have (for now)
2. Do the same with the `assets/` folder of the APK.
3. Copy them to the PS Vita via usb or ftp to `ux0:data/candycrush/` 

## Building

```sh
git clone https://github.com/salchipotato78-hue/Candy-Crush-Vita.git
cd candy-crush-vita
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Controls

-Drag the screen to move the candies and navigate through the menus.

-Pres **select** to switch between horizontal and vertical view.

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

## Credits

- Loader: solobop / soloader-boilerplate and so_util, by Volodymyr Atamanenko, based on the work of TheFloW.
- FalsoJNI y vitaGL, of Rinnegatamante and collaborators.
- Candy Crush Saga © King. This project is not affiliated with King.

## License

See `LICENSE` for details.
