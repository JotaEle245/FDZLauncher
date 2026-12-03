# Changelog

Todos los cambios notables de este proyecto se documentan en este archivo.

El formato se basa en [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/).

## [Sin publicar]

### Cambiado

- FDZ Launcher pasa a llamarse Epoch Launcher: título, instalador, accesos directos, "Aplicaciones instaladas", tema "Epoch (morado y negro)", botón "Cuenta Epoch" y textos del actualizador.
- El ejecutable pasa a ser `epochlauncher.exe` y la carpeta de datos `%APPDATA%\EpochLauncher`.
- El instalador y el actualizador usan `/EPOCHUPDATE`. Sigue aceptando `/FDZUPDATE` para las versiones anteriores.
- Nuevo logo de Epoch Launcher en el ejecutable, las ventanas, "Acerca de", el asistente inicial, el instalador y el desinstalador.

### Añadido

- Actualización de FDZ Launcher a Epoch Launcher sin perder la instalación: el instalador quita la versión anterior y, al primer arranque, la carpeta `%APPDATA%\FDZLauncher` (cuentas, instancias y ajustes) pasa a `%APPDATA%\EpochLauncher` con sus rutas corregidas.
- Documentación del cambio de marca en `doc/cambio-de-marca.md`.
