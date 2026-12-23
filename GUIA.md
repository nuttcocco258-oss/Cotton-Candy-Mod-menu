# Guía de Cotton Candy

## 1. Compilar
1. Entra en github.com y crea un repositorio nuevo (o usa el que ya tienes).
2. Sube **todo** el contenido de esta carpeta, incluida `.github`. Si ya tenías el repositorio, reemplaza `extra/cottoncandy.json` y `extra/cc_doodle.hpp`.
3. Abre la pestaña **Actions** y espera a que termine "Compilar Cotton Candy".
4. Descarga el archivo **Cotton Candy** y descomprímelo.

## 2. Instalar
1. Necesitas Geometry Dash 2.2091 con Geode.
2. Desactiva otros menús de mods para que no choquen.
3. Copia el `.geode` a `geode/mods` y abre el juego.

## 3. Usar el menú
- En PC se abre y cierra con **TAB**. En Android, con el botón flotante del menú.
- Cada ventana es una categoría y su título es morado.
- Toca un módulo para activarlo: la casilla se rellena de rosa y se dibuja una palomita.
- Al pasar el ratón por un módulo, aparece un contorno rosa.
- La flechita de la derecha, cuando la hay, abre sus opciones.

- En PC, con el menú abierto, hay un cursor dibujado y animado.

## 4. Noclip
Está en la ventana **Player**. En sus opciones:

| Opción | Qué hace | Valor inicial |
|---|---|---|
| Tint | Pinta la pantalla cuando habrías muerto | Encendido |
| Color | Color del tinte | Rosa |
| Opacity | Fuerza del tinte | 35 |
| Time | Segundos que tarda en apagarse | 0.35 |
| Ver hitbox al morir | Muestra 0,5 s las hitboxes cercanas: peligros en rojo, bloques en azul, orbes y portales en amarillo, tu icono en verde | Encendido |

Si ya usabas la versión anterior, tus valores guardados se respetan.

## 5. Cambiar colores
Edita `extra/cottoncandy.json` y vuelve a compilar. Los colores son `RRGGBBAA`.

| Clave | Qué pinta | Actual |
|---|---|---|
| titleBackgroundColor | Fondo de los títulos | 6A3DB5FF (morado) |
| titleForegroundColor | Letras de los títulos | FFFFFFFF (blanco) |
| backgroundColor | Fondo de las ventanas | FBF5FFFF |
| foregroundColor | Texto de los módulos | 5E3F8CFF |

Los colores de la casilla y del marco están al principio de `extra/cc_doodle.hpp`.

Si el menú no cambia de color, puede que se haya guardado el tema anterior: vuelve a elegir **Cotton Candy** en los ajustes de tema.

## 6. Problemas
- **X roja en Actions:** abre el paso que falló y copia el error completo.
- **"el código base cambió y no encontré esto":** el proyecto original se actualizó y hay que ajustar `apply.py`.
- **El juego se cierra:** quita el `.geode` de `geode/mods` y revisa que no haya otro menú activo.

## Créditos
Cotton Candy modifica [Eclipse Menu](https://eclipse.menu), bajo Eclipse Public License 2.0. Si compartes el `.geode`, conserva el crédito, la licencia y comparte los cambios.
