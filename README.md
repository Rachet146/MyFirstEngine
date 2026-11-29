# Engine

Un mini framework 2D en C++20 sobre SDL3, pensado para hacer juegos arcade sin pelearse con librerías, ventanas ni el bucle de juego. Tú escribes escenas y reglas. el framework se encarga de lo complicado.

## Requisitos

- **CMake** 3.21 o superior
- **Un compilador C++20**: Visual Studio 2022 (Windows), GCC 11+ o Clang 14+
- **Git** (CMake lo usa para descargar SDL la primera vez)
- **Conexión a internet** en la primera compilación (tarda unos minutos)

## Compilar

```
git clone https://github.com/TU_USUARIO/mini_engine.git
cd mini_engine
cmake -B build
cmake --build build --config Release
```

Los ejecutables quedan en `build/examples/Release/` (Visual Studio) o `build/examples/` (Makefiles/Ninja). Ejecútalos desde esa carpeta o con doble clic: la carpeta `assets/` se copia sola junto al `.exe`.

Si la descarga de SDL falla, comprueba tu conexión y que Git está instalado, y borra la carpeta `build/` antes de reintentar.

## Cómo funciona

Un juego se compone de **escenas** (título, partida, game over...). Cada escena es una clase con tres ideas:

- **Constructor**: se ejecuta una vez al entrar en la escena. Aquí montas textos, formas y valores iniciales.
- **`Update(input, dt)`**: se ejecuta cada frame. Aquí va la lógica. `dt` son los segundos desde el frame anterior: multiplica siempre las velocidades por `dt` para que el juego vaya igual en cualquier ordenador.
- **`Draw()`**: dibuja. Si usas `Label`, `Rectangle`..., la escena los dibuja sola y no hace falta escribirlo.

Para cambiar de escena: `ChangeTo<OtraEscena>();`. Para cerrar el juego: `Quit();`.

## Clases

| Clase | Para qué sirve |
|---|---|
| `Game` | Ventana, bucle principal, fuente y escenas. Lo creas en `main` |
| `GameScene` | Clase base de tus escenas, con `ChangeTo`, `Quit` |
| `SceneManager` | Decide qué escena está activa |
| `Window` | Ventana y renderer de SDL |
| `Timer` | Calcula `dt` y limita los FPS |
| `Input` | Teclado y ratón: `IsDown`, `WasPressed`, `WasReleased` |
| `Vector2` | Posiciones y velocidades (`x`, `y`) con operadores |
| `Label` | Texto en pantalla |
| `Rectangle` | Rectángulo, relleno o solo contorno |
| `Line` | Línea entre dos puntos |
| `Triangle` | Triángulo, relleno o solo contorno |
| `Collision` | Colisiones rectángulo/círculo/punto y empuje fuera |

## Ejemplos

En `examples/` hay juegos de menos a más complejos. Léelos en orden:

1. `01_hello`: un texto en pantalla
2. `02_move_box`: input y movimiento con `dt`
3. `03_scenes`: título y partida con cambio de escena
4. `04_pong`: un juego completo
5. `05_Asteroids`: El juego de asteroids completo (hecho con IA)

## Crear tu propio juego

1. Copia la carpeta `games/template_game` y renómbrala (por ejemplo `mi_juego`).
2. Añade una línea en `games/CMakeLists.txt`: `add_game(mi_juego mi_juego/main.cpp)`
3. Vuelve a ejecutar `cmake -B build` y compila.

## Consejos y errores típicos

- **No encuentra la fuente**: ejecuta el programa desde la carpeta donde está el `.exe`, o comprueba que existe `assets/fonts/`.
- **El juego va rápido o lento según el PC**: te falta multiplicar por `dt`.
- **Un archivo `.cpp` nuevo del framework no se compila**: vuelve a ejecutar `cmake -B build`.

## Otros detalles

- **Uso modular**: no hace falta usar todo `Engine.h`. Puedes incluir solo los
  headers que necesites (`Window.h`, `Timer.h`, `Input.h`, `Rectangle.h`...) y
  escribir tu propio bucle sin escenas ni `Game`. Y puedes añadir tus propios módulos
  a `include/engine` y `src`
- **Orden de creación**: crea siempre `Window` antes que los objetos que dibujan
  (`Label`, `Rectangle`...), para que se destruyan antes que ella.
- **Fuentes (sin `Game`)**: `Label` recibe la fuente ya cargada. Ábrela tú con
  `TTF_OpenFont` y ciérrala con `TTF_CloseFont` al final de `main`, mientras
  `Window` siga viva.

## Licencias
- [SDL3](https://libsdl.org) y SDL_ttf: licencia zlib.
- Fuente Open Sans: SIL Open Font License (ver `assets/fonts/LICENSE-font.txt`).
