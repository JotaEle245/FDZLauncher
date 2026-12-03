# Epoch Launcher: tipos de cuenta

## Tipos de cuenta

| Botón | Qué es | Cuándo se puede usar |
|---|---|---|
| **Cuenta Microsoft** | La cuenta oficial de Minecraft. | Siempre. |
| **Cuenta Epoch** | Cuenta del servidor Drasl de FDZ (authlib-injector). Solo pide usuario y contraseña; la dirección viene en la compilación. | Cuando la compilación trae la dirección de Drasl. Sin ella dice "Próximamente". |
| **Sin conexión** | Nombre de jugador sin servidor. | Siempre. Juega normal (no en modo Demo). |

A diferencia de Fjord, ninguna exige antes una cuenta Microsoft con Minecraft: se puede jugar solo con una Cuenta Epoch o solo con una cuenta sin conexión.

En modo administrador (Ctrl+Shift+A) aparece además el botón genérico de authlib-injector de Fjord, que pide la dirección del servidor.

No hay asistente del primer inicio: quien no tiene cuenta llega a la ventana principal y la añade desde el menú de cuentas (Administrar cuentas) o, al lanzar una instancia, el launcher ofrece abrir el gestor de cuentas.

## Activar la Cuenta Epoch

La dirección del servidor Drasl es una opción de CMake, `Launcher_FDZ_DRASL_URL`, en el `CMakeLists.txt` de la raíz. Vacía, que es como está ahora, el botón dice "Próximamente".

Cuando el servidor esté listo, pon su dirección y publica una versión nueva:

```cmake
set(Launcher_FDZ_DRASL_URL "https://drasl.ejemplo.com/" CACHE STRING "...")
```

Como es una variable de caché, en una carpeta `build/` ya configurada hay que reconfigurar (o pasar `-DLauncher_FDZ_DRASL_URL=...`) para que tome el valor nuevo.

Si algún día el servidor cambia de dirección, las Cuentas Epoch ya creadas siguen guardando la vieja: habrá que volver a agregarlas o añadir una migración.
