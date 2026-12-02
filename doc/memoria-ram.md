# Memoria RAM en MB o GB

El launcher permite elegir cuánta memoria RAM usa el juego y mostrarla en MB o en GB.

## Dónde se ajusta

- **Ajustes → Java**: grupo "Memoria RAM" (uso mínimo y máximo).
- **Ajustes de una instancia que no es de FDZ → Java**: lo mismo, con la casilla para sobrescribir la memoria.
- **Asistente del primer inicio**: grupo "Memoria RAM".
- **Modpack de FDZ → menú "Memoria RAM…"**: ventana "Memoria RAM de <nombre>" con el máximo, entre el mínimo del pack y la RAM del PC.

PermGen (solo Java 7 o anterior) se queda en MiB y sin selector.

## Selector de unidad

Cada campo de memoria tiene a su lado un combo "MB" / "GB" (por defecto GB). Por ejemplo, se puede escribir `6` con "GB" en vez de `6144` con "MB".

- En GB se admiten hasta 2 decimales (paso de 0,5 GB). La conversión es `MB = redondeo(GB * 1024)`.
- En Ajustes → Java y en el asistente, cambiar la unidad del mínimo cambia también la del máximo, y al revés.
- Cambiar de unidad nunca modifica el valor guardado: solo cambia al editar el número.

## Qué se guarda

El valor se guarda siempre en MB en `MinMemAlloc` y `MaxMemAlloc`, así que las configuraciones existentes no cambian. La unidad elegida no se recuerda: es solo de presentación.

## Código

- Widget: `launcher/fdz/ui/FdzMemoryInput.h` (misma API que `QSpinBox`, valor siempre en MB).
- Test: `tests/FdzMemoryInput_test.cpp`.
- Traducción de "Memoria RAM" para los textos de Prism: `launcher/fdz/translations/fdz_es.ts`.
