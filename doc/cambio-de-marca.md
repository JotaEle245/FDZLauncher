# Cambio de marca: FDZ Launcher pasa a Epoch Launcher

Primera entrega: la marca visible, el empaquetado y la migración de datos. El renombrado de los identificadores `Fdz*` del código va en la entrega 2.

## Qué cambió

| Antes | Ahora |
|---|---|
| FDZ Launcher | Epoch Launcher |
| `fdzlauncher.exe` | `epochlauncher.exe` |
| `FDZLauncher` (nombre común, carpeta de datos, carpeta de instalación) | `EpochLauncher` |
| `cl.fdzuniga.FDZLauncher` (AppID) | `cl.fdzuniga.EpochLauncher` |
| `FDZLAUNCHER` (variables de entorno) | `EPOCHLAUNCHER` |
| `fdzlauncher.cfg`, `fdzlauncher_update.cfg/.log` | `epochlauncher.cfg`, `epochlauncher_update.cfg/.log` |
| `/FDZUPDATE` (instalador) | `/EPOCHUPDATE` |
| Cuenta FDZ, tema "FDZ (morado y negro)" | Cuenta Epoch, tema "Epoch (morado y negro)" |
| Repo `frankodiazDev/FDZLauncher` | `frankodiazDev/EpochLauncher` |
| `FDZLauncher-Windows-MSVC-...` (Release) | `EpochLauncher-Windows-MSVC-...` |

El dominio (`fdzuniga.cl`) no cambia.

## Qué se mantiene y por qué

Son identificadores del contrato remoto o datos que ya están en el disco de los jugadores; cambiarlos rompería packs e instancias existentes.

- Repo de packs `fdz-modpacks`, archivo `fdz.json`, tipo de pack gestionado `"fdz"`, prefijo remoto `fdz:`.
- `fdz-estado.json`, `.fdz-staging`, `.fdz-*.tmp` y `.fdz-*.old`, caché `cache/fdz/`.
- Ajustes `FdzRamElegida` y `FdzUnlockedPacks`.
- Id interno del tema (`"fdz"`): solo cambian su nombre y descripción visibles.
- `Launcher_FDZ_PACKS_URL` y `Launcher_FDZ_DRASL_URL` (se renombran en la entrega 2).
- La rama git `fdz`.
- Los nombres de la firma de Azure en CI (recursos externos).

## Logo e iconos

![Logo de Epoch Launcher](../program_info/logo/epoch-logo-512.png)

La imagen fuente está en `program_info/logo/epoch-logo-source.png`. Los iconos solo llevan el emblema [/E] sobre el octógono oscuro, porque el texto "EPOCH LAUNCHER" no se lee a menos de 64 px. El logo completo con texto se usa solo en la documentación.

| Archivo | Dónde se usa |
| --- | --- |
| `program_info/epochlauncher.ico` | Ejecutable, ventanas y barra de tareas en Windows, instalador y desinstalador |
| `program_info/logo/epoch-icon-*.png` | Iconos de Qt mediante `Application::logo()` (ventanas, "Acerca de", asistente, accesos directos) |
| `program_info/cl.fdzuniga.EpochLauncher_256.png` y `.svg` | Instalación en Linux |
| `launcher/resources/*/scalable/launcher.svg` | Icono de tema `launcher` (SVG envoltorio con el PNG de 512 px) |
| `program_info/epochlauncher.icns` | macOS |

Para regenerarlos hay que ejecutar, desde la raíz del repositorio:

```
powershell.exe -NoProfile -ExecutionPolicy Bypass -File program_info/genicons.epoch.ps1
```

El logo es propio de Epoch Launcher y no está bajo la licencia CC BY-SA de `program_info/LICENSE`, que cubre los logos de Prism.

## Transición de una instalación existente

- **Instalador:** el Setup de Epoch quita el FDZ Launcher anterior (cierra `fdzlauncher.exe`, ejecuta su desinstalador y borra el manejador de URL viejo). Si no puede desinstalarlo, lo anota y sigue. Acepta `/EPOCHUPDATE` y también `/FDZUPDATE`, que es lo que pasa el actualizador de las versiones 0.9.x y 1.0.x. Conserva el acceso directo del escritorio y la asociación de archivos si existían.
- **Carpeta de instalación:** si no hay instalación previa de Epoch en el registro, el instalador hereda la carpeta del FDZ Launcher anterior (clave `InstallLocation` de su desinstalador) si existe; si no, usa la carpeta por defecto. Primero se ejecuta el desinstalador viejo (solo borra sus propios archivos) y después se copian los de Epoch, así que la carpeta no se pierde. Un `/D=` en la línea de comandos tiene prioridad.
- **Variable de entorno:** `EPOCHLAUNCHER_DATA_DIR` define la carpeta de datos; si no existe, se acepta `FDZLAUNCHER_DATA_DIR` por compatibilidad.
- **Datos:** en el primer arranque, si existe `%APPDATA%\FDZLauncher` y `%APPDATA%\EpochLauncher` no existe o está vacía, se renombra la carpeta entera (cuentas, instancias, ajustes) sin preguntar. `fdzlauncher.cfg` pasa a `epochlauncher.cfg`, `fdzlauncher_update.cfg` a `epochlauncher_update.cfg`, y las rutas absolutas dentro de la carpeta migrada se corrigen en `epochlauncher.cfg` y en `instances/*/instance.cfg`. Las instancias guardadas fuera de la carpeta de datos no se recorren.
- **Carpeta en uso:** si FDZ Launcher o Minecraft siguen abiertos y la carpeta no se puede mover, sale el mensaje "No se pudieron mover los datos de FDZ Launcher". Se cierran y se vuelve a abrir Epoch Launcher.
- Si `%APPDATA%\EpochLauncher` ya tiene datos, no se mezcla nada.

## Portable

La carpeta no se migra (los datos ya están junto al ejecutable) y el ajuste se recoge desde `fdzlauncher.cfg`. La actualización automática de FDZ portable a Epoch no está soportada: hay que bajar el zip nuevo a mano.

## Pasos manuales

1. Renombrar el repo en GitHub (Settings, Repository name, `EpochLauncher`) **antes** de publicar la primera Release de Epoch. Los 0.9.x consultan `frankodiazDev/FDZLauncher` y dependen de la redirección de GitHub. No crear después otro repo llamado `FDZLauncher`.
2. Después: `git remote set-url origin https://github.com/frankodiazDev/EpochLauncher.git`.
3. Actualizar `CLAUDE.md` (ruta `install/epochlauncher.exe`).
4. En carpetas de build ya configuradas, borrar del `CMakeCache.txt` las entradas `Launcher_APP_BINARY_NAME`, `Launcher_UPDATER_GITHUB_REPO` y `Launcher_BUG_TRACKER_URL` (junto con su línea de comentario), o se sigue generando `fdzlauncher.exe`.
5. Opcional: renombrar la carpeta local `D:\Proyectos\FDZLauncher`.
6. Publicar primero una pre-release (`X.Y.Z-beta.1`) y probar la actualización con una instalación de FDZ de prueba.

## Pendiente: entrega 2

Renombrar el prefijo `Fdz` del código: `launcher/fdz/` a `launcher/epoch/`, clases, namespace, tests, `fdz_translations`, variables `Launcher_FDZ_*`, variable NSIS `FdzUpdate`, comentarios `FDZ Launcher:` y la regla de prefijo de `CLAUDE.md`. Sin tocar lo listado en "Qué se mantiene".
