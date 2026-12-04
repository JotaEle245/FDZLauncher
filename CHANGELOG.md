# Changelog

Todos los cambios notables de este proyecto se documentan en este archivo.

El formato se basa en [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/).

## [Sin publicar]

### Cambiado

- Se elimina el asistente del primer inicio: el launcher arranca directo a la ventana principal. La descarga y el cambio automático de Java pasan a estar activados por defecto, también para quien actualiza y nunca guardó esas opciones (los valores ya guardados se respetan), el servicio de pegado antiguo pasa al nuevo sin preguntar y la cuenta se añade desde la ventana principal.
- FDZ Launcher pasa a llamarse Epoch Launcher: título, instalador, accesos directos, "Aplicaciones instaladas", tema "Epoch (morado y negro)", botón "Cuenta Epoch" y textos del actualizador.
- El ejecutable pasa a ser `epochlauncher.exe` y la carpeta de datos `%APPDATA%\EpochLauncher`.
- El instalador y el actualizador usan `/EPOCHUPDATE`. Sigue aceptando `/FDZUPDATE` para las versiones anteriores.
- Nuevo logo de Epoch Launcher en el ejecutable, las ventanas, "Acerca de", el instalador y el desinstalador.

### Añadido

- Actualización de FDZ Launcher a Epoch Launcher sin perder la instalación: el instalador quita la versión anterior y, al primer arranque, la carpeta `%APPDATA%\FDZLauncher` (cuentas, instancias y ajustes) pasa a `%APPDATA%\EpochLauncher` con sus rutas corregidas.
- Documentación del cambio de marca en `doc/cambio-de-marca.md`.
