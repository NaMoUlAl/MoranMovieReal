# MoranMovie — Windows x64

MoranMovie es un reproductor de video en formato **VST3** y como aplicación independiente para Windows 11 x64. El proyecto usa JUCE 8 y el backend multimedia nativo de Windows.

## Funciones de esta versión
- Abrir archivos de video desde el plugin o la aplicación independiente.
- Reproducir, pausar/reanudar, detener, silenciar y buscar en la línea de tiempo.
- Contador de tiempo transcurrido y duración en `HH:MM:SS`.
- Menú de escala: 50%, 75%, 100%, 125%, 150%, 200% y ajustar a ventana.
- Ventana redimensionable.
- Plugin VST3 con audio transparente (no procesa ni altera el audio del DAW).

## Compatibilidad de video
La reproducción depende de los decodificadores y componentes multimedia disponibles en Windows. MP4/H.264 es el primer formato recomendado para probar. No se garantiza que todos los archivos MKV, MOV, AVI, HEVC, ProRes o WebM funcionen en todos los equipos. Esta compilación no incluye FFmpeg.

## Obtener los instalables desde GitHub Actions
El repositorio incluye `.github/workflows/build-windows.yml`. Para generar los binarios reales hace falta ejecutar el flujo en un runner Windows de GitHub Actions. Al subir el contenido de esta carpeta a la raíz de un repositorio GitHub:
1. Abrí la pestaña **Actions**.
2. Elegí **Build MoranMovie for Windows x64**.
3. Pulsá **Run workflow** y esperá a que termine en verde.
4. Descargá el artefacto **MoranMovie-Windows-x64** de esa ejecución.

El artefacto incluye `MoranMovie_Setup.exe`, `MoranMovie.vst3` y `MoranMovie.exe`. El instalador coloca el VST3 en la carpeta común de plugins de Windows y la aplicación independiente en Archivos de programa.

También se ejecuta automáticamente al publicar un tag que empiece con `v`.

## Compilación local
Requisitos: Visual Studio 2022 con la carga de trabajo **Desarrollo para el escritorio con C++**, CMake 3.22+ y Git. Ejecutar `COMPILAR_EN_WINDOWS.bat` para compilar los targets del proyecto.

## Estado y limitaciones
Este paquete contiene el código fuente y el proceso automatizado de compilación; todavía no contiene un binario Windows compilado ni probado. El flujo de GitHub Actions debe terminar correctamente antes de instalarlo. La reproducción utiliza el backend multimedia nativo de Windows: MP4/H.264 es el primer formato recomendado y la compatibilidad de otros códecs depende del sistema. La pantalla completa independiente y la sincronización con el transporte del DAW todavía no están implementadas. El menú de escala solicita cambiar el tamaño del editor; el DAW puede limitar ese cambio.
