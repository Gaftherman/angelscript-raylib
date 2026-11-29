# AngelScript raylib

**[English](../README.md)** | **[Español](README.es.md)**

[raylib](https://github.com/raysan5/raylib) para AngelScript: abre una ventana, dibuja formas 2D y 3D y texto, y lee el teclado y el ratón desde un script que ejecuta [angelscript-cli](https://github.com/angelscript-tools/angelscript-cli). Es el primer addon del CLI y una plantilla para escribir los tuyos.

```sh
asc --addon raylib examples/charges.as
```

El ejemplo muestra un electrón que se mueve en el campo eléctrico de dos cargas que puedes arrastrar y en un campo magnético que cambias con las flechas: `F = q (E + v × B)`.

## Instalación

Instala [angelscript-cli](https://github.com/angelscript-tools/angelscript-cli/releases/latest) 1.4.0 o posterior y luego:

```sh
asc addon install Gaftherman/angelscript-raylib
asc addon show raylib
```

Eso descarga el release compilado para tu versión de AngelScript y tu sistema y lo instala en `~/.angelscript/addons/raylib/` (mira dónde con `asc addon show`). Si el release no tiene build para tu sistema, compílalo aquí con `asc addon install --build Gaftherman/angelscript-raylib` (hacen falta git, cmake y un compilador C++20). Usa `asc addon install Gaftherman/angelscript-raylib@v0.1.0` para una versión concreta.

Un script lo usa con `asc --addon raylib script.as`, o sin ninguna opción cuando un `as.json` junto al script lo lista:

```json
{ "addons": ["raylib"] }
```

El CLI rechaza un addon compilado para otra versión de AngelScript y lo dice; `asc --version` muestra la tuya.

## Uso

```angelscript
void main()
{
    InitWindow(800, 450, "Mi ventana");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawCircleV(GetMousePosition(), 40, RED);
        EndDrawing();
    }

    CloseWindow();
}
```

El script lleva el bucle, así que no hay callbacks. Los nombres y argumentos siguen a raylib; lo que cambia:

| Área | Incluido |
| --- | --- |
| Matemática | `Vector2` (`x`, `y`) con `+ - * /`, `-` unario, `+= -= *= /=`, `==`, y los métodos `length()`, `lengthSquared()`, `normalized()`, `dot(v)`, `cross(v)` (`x*v.y - y*v.x`), `perpendicular()` (`(-y, x)`), `distanceTo(v)`, `rotate(radianes)` (antihorario, como en un libro de matemáticas; el eje y de la pantalla apunta hacia abajo), `lerp(v, t)`. También `Clamp` y `Lerp` para floats |
| Matemática 3D | `Vector3()` y `Vector3(x, y, z)` con campos `float` `x`, `y` y `z`, los operadores `+ - * /` (multiplicación y división por escalares), `-` unario, `+= -= *= /=`, `==` y los métodos `length()`, `lengthSquared()`, `normalized()`, `dot(v)`, `cross(v)`, `distanceTo(v)`, `rotateY(radians)` (regla de la mano derecha) y `lerp(v, t)` |
| Constantes matemáticas | `PI`, `DEG2RAD` y `RAD2DEG` son valores `float` de solo lectura |
| Color | `Color(r, g, b, a = 255)` con `r g b a`, `Fade(color, alfa)` y `ColorAlpha` (alfa de 0 a 1), y los 26 colores de raylib (`RED`, `RAYWHITE`, …) |
| Ventana | `InitWindow`, `CloseWindow`, `WindowShouldClose`, `IsWindowReady`, `SetTargetFPS`, `GetFrameTime`, `GetTime`, `GetFPS`, `GetScreenWidth`, `GetScreenHeight`, `SetWindowTitle`, `TakeScreenshot`, `SetConfigFlags` con los valores `ConfigFlags` `FLAG_VSYNC_HINT`, `FLAG_MSAA_4X_HINT`, `FLAG_WINDOW_RESIZABLE`, y `GetRandomValue(min, max)`, `SetRandomSeed` |
| Dibujo | `BeginDrawing`, `EndDrawing` y `ClearBackground`. Pasa puntos `Vector2` a `DrawLineV`, `DrawLineEx`, `DrawCircleV`, `DrawCircleLinesV`, `DrawRectangleV`, `DrawTriangle` y `DrawTriangleLines` (los vértices del triángulo van en sentido antihorario en pantalla). `DrawCircle`, `DrawCircleLines`, `DrawLine`, `DrawRectangle` y `DrawRectangleLines` usan coordenadas enteras. Para el texto, usa `DrawText` (posición entera), `MeasureText` y `DrawFPS` |
| Rotación 2D | En `DrawRectanglePro(x, y, width, height, origin, rotationDegrees, color)`, las coordenadas `float` `x` e `y` sitúan el pivote y `origin` indica su desplazamiento `Vector2` desde la esquina superior izquierda del rectángulo. `DrawPoly(center, sides, radius, rotationDegrees, color)` y `DrawPolyLines` usan un centro `Vector2` |
| Cámara 3D | `Camera3D()` y `Camera3D(position, target, fovy)` parten de `up = Vector3(0, 1, 0)` y una proyección en perspectiva. Los campos editables son `position`, `target` y `up` (todos `Vector3`), `fovy` (`float`) y `projection` (`int`, 0 para perspectiva, 1 para ortográfica). En perspectiva, `fovy` es el campo de visión vertical en grados. En proyección ortográfica, es la altura de la vista. Usa `BeginMode3D(camera)` y `EndMode3D()` dentro del bucle de dibujo |
| Dibujo 3D | `DrawCube(position, width, height, length, color)` y `DrawCubeWires`, `DrawSphere(position, radius, color)`, `DrawSphereWires(position, radius, rings, slices, color)`, `DrawCylinder(position, radiusTop, radiusBottom, height, slices, color)` y `DrawCylinderWires`, `DrawLine3D(start, end, color)`, `DrawGrid(slices, spacing)`, `DrawTriangle3D(v1, v2, v3, color)` (orden antihorario), `DrawPlane(center, size, color)` (plano XZ con tamaño `Vector2`) |
| Transformaciones | `PushMatrix()` guarda la transformación actual. Aplica `Translate(x, y, z)`, `Rotate(degrees, x, y, z)` alrededor del eje `(x, y, z)` o `Scale(x, y, z)`, y luego restaura la transformación con `PopMatrix()` |
| Entrada | `IsKeyDown`, `IsKeyPressed`, `IsKeyReleased`, `IsMouseButtonDown`, `IsMouseButtonPressed`, `IsMouseButtonReleased`, `GetMousePosition`, `GetMouseWheelMove`, y los enums `Key` (letras, dígitos, `F1`–`F12`, flechas, `KEY_SPACE`, `KEY_ENTER`, `KEY_ESCAPE`, Shift izquierdo y derecho, control, alt y algunas más) y `MouseButton` |

Los vectores y colores que pasas van por referencia (`const Vector2 &in`), nunca por valor; los que devuelve una función (`GetMousePosition()`, `Fade`, `normalized()`) son valores. `raylib.as.predefined` lo describe todo, así que [AngelLSP](https://github.com/angelscript-tools/angelscript-lsp) completa y comprueba tus scripts. Contiene solo la API de raylib, así que guárdalo junto al `angelscript-cli.as.predefined` del CLI y pon `"angelscript.predefined.active": "all"` para que el servidor de lenguaje cargue ambos (el `.vscode/settings.json` del repositorio ya lo hace). Regéneralo con `asc --no-project --dump-predefined --only-addons --addon raylib > raylib.as.predefined`.

## Ejemplos

| Script | Muestra |
| --- | --- |
| [`hello.as`](../examples/hello.as) | Una ventana y un círculo que sigue al ratón |
| [`charges.as`](../examples/charges.as) | El campo de dos cargas, un electrón bajo `F = q (E + v × B)` y el arrastre con el ratón |
| [`rotate2d.as`](../examples/rotate2d.as) | Un cuadrado, un triángulo y un marcador circular que giran |
| [`rotate3d.as`](../examples/rotate3d.as) | Un cubo, una esfera con malla de alambre y un triángulo que giran sobre una cuadrícula |
| [`bench.as`](../examples/bench.as) | 2000 figuras animadas y una carga de cálculo en el script durante 600 fotogramas, con sus tiempos impresos |

### Capturas

Dos momentos de cada demo, con 35 fotogramas de diferencia (`TakeScreenshot` las guarda):

| 2D: cuadrado, triángulo, círculo | 3D: cubo, esfera, triángulo |
| --- | --- |
| ![rotate2d en el fotograma 100](images/rotate2d-a.png) | ![rotate3d en el fotograma 100](images/rotate3d-a.png) |
| ![rotate2d en el fotograma 135](images/rotate2d-b.png) | ![rotate3d en el fotograma 135](images/rotate3d-b.png) |

### JIT

`examples/bench.as` mide 14 400 interacciones de pares calculadas en el script por fotograma (120 x 120, trigonometría y división), aparte del dibujo. En Windows x64 con el build JIT del CLI (`angelsea`), promediado en 600 fotogramas sin límite: la parte del script baja de 1,12 ms a 0,21 ms (5,4x) y un fotograma completo, con las 2000 figuras, de 2,99 ms a 1,85 ms. El dibujo sigue en raylib, así que el JIT acelera tu código y no las llamadas de dibujo. Ejecútalo con `--no-jit` para comparar.

## Compilar desde el código

```sh
git clone --recurse-submodules https://github.com/Gaftherman/angelscript-raylib.git
cd angelscript-raylib
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DASC_CLI=/ruta/a/angelscript
cmake --build build
ctest --test-dir build
```

El resultado es `build/addon/raylib/`, la carpeta que recibe `asc --addon build/addon/raylib`. El `as.json` de la raíz del repositorio apunta a ella, así que `asc examples/charges.as` y F5 en VS Code ejecutan los ejemplos tras compilar; un proyecto que instaló el addon lista `"raylib"` en su lugar. Hace falta un compilador C++20 de la misma familia que el del CLI (MSVC en Windows). En Linux instala `libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev`.

Los submódulos son `external/raylib` y `external/angelscript-cli` (para `addon.h` y la cabecera de AngelScript). Cada submódulo queda fijado por su gitlink al commit de una etiqueta de versión estable, y su campo `tag =` en `.gitmodules` nombra esa etiqueta. `python scripts/check-submodule-pins.py` verifica que coincidan con la etiqueta estable remota (y `--report` lista versiones más nuevas); CI lo exige. Nunca ejecutes `git submodule update --remote`; para actualizar un submódulo, haz checkout de la nueva etiqueta estable dentro de él, actualiza `tag =` en `.gitmodules` y haz commit de ambos juntos. Añade al índice el submódulo movido y `.gitmodules` (`git add`) antes de ejecutar la comprobación: compara la etiqueta con el gitlink registrado y falla si la copia de trabajo es distinta.

## Documentación

- [Addons en angelscript-cli](https://github.com/angelscript-tools/angelscript-cli/blob/main/docs/ADDONS.es.md) — el contrato que implementa este addon.
- [CHANGELOG.md](../CHANGELOG.md) — historial de versiones.
- [CONTRIBUTING.es.md](CONTRIBUTING.es.md) — cómo ayudar y cómo enlazar más de raylib.

## Hoja de ruta

- Texturas, fuentes y sonido.
- `Rectangle`, `Camera2D` y ayudas de colisión.
- `asc addon install Gaftherman/angelscript-raylib` funciona hoy; el gestor de paquetes del CLI lo integrará en `install`, con los addons listados en `as.json`.

## Soporte

Abre un [issue](https://github.com/Gaftherman/angelscript-raylib/issues) con la salida de `asc --version`, tu sistema operativo y un script corto que reproduzca el problema. Los problemas con la carga de addons en general van a [angelscript-cli](https://github.com/angelscript-tools/angelscript-cli/issues).

## Relacionados

| Proyecto | Uso |
| --- | --- |
| [angelscript-cli](https://github.com/angelscript-tools/angelscript-cli) | Ejecuta los scripts y carga el addon |
| [angelscript-lsp](https://github.com/angelscript-tools/angelscript-lsp) | Soporte de editor para VS Code |
| [angelscript-jit](https://github.com/angelscript-tools/angelscript-jit) | Compilador JIT opcional del CLI |

## Créditos

| Proyecto | Licencia | Uso |
| --- | --- | --- |
| [raylib](https://github.com/raysan5/raylib) de Ramon Santamaria | zlib | La biblioteca gráfica |
| [AngelScript](https://github.com/anjo76/angelscript) de Andreas Jönsson | zlib | El lenguaje; solo se usa su cabecera |

Sus licencias están reproducidas en [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md) y acompañan a cada versión.

## Licencia

Este repositorio se publica bajo la [licencia MIT](../LICENSE).
