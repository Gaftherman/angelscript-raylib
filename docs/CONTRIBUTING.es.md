# Contribuir a AngelScript raylib

**[English](../CONTRIBUTING.md)** | **[Español](CONTRIBUTING.es.md)**

Gracias por ayudar. Los informes de errores, las correcciones, los enlaces nuevos, la documentación y los ejemplos son bienvenidos.

## Informar de un problema

Abre un [issue](https://github.com/Gaftherman/angelscript-raylib/issues) con la salida de `asc --version`, tu sistema operativo, los pasos para reproducirlo y la salida que viste. Un script de pocas líneas que reproduzca el problema ayuda mucho.

## Proponer un cambio

1. Haz un fork del repositorio y crea una rama desde `main`.
2. Mantén cada cambio pequeño y enfocado, con pruebas cuando cambie el comportamiento.
3. Escribe los mensajes de commit como `type(scope): descripción corta en imperativo` sin punto final. Tipos: `feat`, `fix`, `test`, `perf`, `refactor`, `style`, `docs`, `chore`.
4. Abre un pull request que diga qué cambió y cómo lo comprobaste.

## Compilar y probar

Mira [Compilar desde el código](README.es.md#compilar-desde-el-código). `ctest` compila los cinco ejemplos con el addon y comprueba que `raylib.as.predefined` coincide con la API que imprime el CLI. Tras cambiar un enlace, regenera el stub:

~~~sh
asc --no-project --dump-predefined --only-addons --addon build/addon/raylib > raylib.as.predefined
~~~

Cada submódulo está fijado por su gitlink al commit de una etiqueta de versión estable, nunca a una rama de desarrollo, y `.gitmodules` lo registra con `tag =`. `python scripts/check-submodule-pins.py --report` comprueba que el gitlink, `tag` y la etiqueta remota coincidan (CI lo ejecuta) y lista las versiones más nuevas. Para actualizar uno, cambia a la nueva etiqueta estable dentro del submódulo, actualiza `tag =` en `.gitmodules` y haz commit de ambos juntos; nunca ejecutes `git submodule update --remote`. Añade al índice el submódulo movido y `.gitmodules` (`git add`) antes de ejecutar la comprobación: compara la etiqueta con el gitlink registrado y falla si la copia de trabajo es distinta.

## Enlazar más de raylib

- Añade la función al `src/bind_*.cpp` que corresponda como un envoltorio genérico (`void Nombre(asIScriptGeneric*)`) y regístrala en la función `Register…` de ese archivo. La convención genérica mantiene el addon independiente de la convención de llamada nativa de la plataforma.
- Recibe vectores y colores como `const Vector2 &in` y `const Color &in`; léelos con `GetArgObject`. Devuelve tipos valor con placement new sobre `GetAddressOfReturnLocation()`.
- Lee un argumento `string` como `const std::string*` desde `GetArgObject` y copia lo que conserves: el addon y el CLI tienen montones separados en Windows.
- Añade la función a la tabla de `README.md` y `docs/README.es.md`, y úsala en un ejemplo cuando ayude.
- Lee [docs/ADDONS.es.md del CLI](https://github.com/angelscript-tools/angelscript-cli/blob/main/docs/ADDONS.es.md) para las reglas del contrato.

## Estilo

C++20. Sigue `.editorconfig` (4 espacios, LF). Los avisos son errores (`/W4 /WX` en MSVC, `-Wall -Wextra -Wpedantic -Werror` en el resto).

## Licencia

Al contribuir aceptas que tu trabajo se publique bajo la [licencia MIT](../LICENSE).

## Proyectos relacionados

| Proyecto | Uso |
| --- | --- |
| [angelscript-cli](https://github.com/angelscript-tools/angelscript-cli) | Ejecuta los scripts y carga el addon |
| [angelscript-lsp](https://github.com/angelscript-tools/angelscript-lsp) | Soporte de editor para VS Code |
