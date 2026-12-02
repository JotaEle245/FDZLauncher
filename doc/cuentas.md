# FDZ Launcher: tipos de cuenta y `launcher.json`

## Tipos de cuenta

| Botón | Qué es | Cuándo se puede usar |
|---|---|---|
| **Cuenta Microsoft** | La cuenta oficial de Minecraft. | Siempre. |
| **Cuenta FDZ** | Cuenta del servidor Drasl de FDZ (authlib-injector). Solo pide usuario y contraseña; la dirección sale de `launcher.json`. | Cuando `launcher.json` trae `drasl`. Sin `drasl` dice "Próximamente". |
| **Sin conexión** | Nombre de jugador sin servidor. | Cuando `sin-conexion` es `true`. Juega normal (no en modo Demo). |

En modo administrador (Ctrl+Shift+A) aparece además el botón genérico de authlib-injector de Fjord, que pide la dirección del servidor.

En el asistente del primer inicio salen los mismos tres botones.

A diferencia de Fjord, ninguno exige antes una cuenta Microsoft con Minecraft: se puede jugar solo con una Cuenta FDZ o solo con una cuenta sin conexión.

## `launcher.json`

Va en la raíz del sitio de modpacks (`https://frankodiazdev.github.io/fdz-modpacks/launcher.json`) y se edita a mano:

```json
{ "formato": 1,
  "cuentas": {
    "drasl": "https://drasl.ejemplo.com/",
    "drasl-anteriores": [],
    "sin-conexion": true } }
```

El launcher lo lee al iniciar, en segundo plano, y guarda una copia para funcionar sin internet. Los cambios llegan a cada jugador la próxima vez que abre el launcher con conexión. Si no existe el archivo ni la copia, `drasl` queda vacío y `sin-conexion` en `true`.

### Activar la Cuenta FDZ

Pon la dirección del servidor Drasl en `drasl`. Con `""`, el botón dice "Próximamente".

### Cambiar la dirección de Drasl

Pon la nueva en `drasl` y agrega la vieja a `drasl-anteriores`. Las cuentas que usen la vieja se pasan solas a la nueva y queda registrado en el log. Deja la vieja en la lista un tiempo, hasta que todos hayan abierto el launcher.

### Desactivar las cuentas sin conexión

Pon `"sin-conexion": false`. Desaparece el botón para crearlas. Las cuentas sin conexión que ya existen siguen en la lista, pero al pulsar Jugar con una de ellas aparece "Las cuentas sin conexión están desactivadas. Usa una cuenta Microsoft o una Cuenta FDZ." y el juego no arranca. El asistente del primer inicio no las vuelve a pedir: solo aparece si no hay ninguna cuenta.
