# BandoneonVST

Un plugin VST3 que emula el **bandoneón**, instrumento icónico del tango argentino. Desarrollado con JUCE y FluidSynth, permite ejecutar y visualizar el teclado del bandoneón en tiempo real dentro de cualquier DAW compatible con VST3.

![Keyboard preview](Resources/teclados_recortado_balanceado.png)

---

## Características

- **Teclado visual interactivo**: 38 botones de mano derecha + 33 botones de mano izquierda con feedback visual en tiempo real.
- **Doble sistema de notas (fuelle)**: Cada botón produce una nota distinta según la dirección del fuelle (abriendo / cerrando), fiel al comportamiento del instrumento real.
- **Filtro por fuelle**: Visualizá solo las notas que suenan al abrir, al cerrar, o todas juntas.
- **Soporte de SoundFonts (SF2)**: Cargá cualquier archivo `.sf2` para usar tus propias muestras de bandoneón u otros instrumentos.
- **Síntesis por FluidSynth**: Motor de síntesis de alta calidad con soporte para frecuencias de muestreo variables.
- **Diseño thread-safe**: Procesamiento de audio y UI completamente separados mediante secciones críticas.

---

## Requisitos

### Para compilar

| Dependencia | Versión mínima |
|-------------|----------------|
| CMake       | 3.22           |
| C++         | C++17          |
| JUCE        | 7.x (submodule)|
| FluidSynth  | 2.x            |
| Freetype    | 2.x            |

### Para usar

- DAW compatible con **VST3** (Reaper, Cubase, Bitwig, LMMS, etc.)
- Archivo **SoundFont (.sf2)** con muestras de bandoneón (no incluido)

---

## Compilación

```bash
# Clonar el repositorio con sus submodules
git clone --recurse-submodules https://github.com/tu-usuario/BandoneonVST.git
cd BandoneonVST

# Instalar dependencias del sistema (Ubuntu/Debian)
sudo apt install libfluidsynth-dev libfreetype-dev

# Configurar y compilar
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

El plugin compilado (`BandoneonVST.vst3`) aparecerá dentro de la carpeta `build/`.

---

## Uso

1. Copiar `BandoneonVST.vst3` al directorio de plugins VST3 de tu sistema:
   - **Linux**: `~/.vst3/`
   - **Windows**: `C:\Program Files\Common Files\VST3\`
   - **macOS**: `~/Library/Audio/Plug-Ins/VST3/`

2. Abrir tu DAW y escanear plugins.

3. En la interfaz del plugin:
   - Presioná **Cargar SF2...** para elegir tu archivo de muestras.
   - Usá los botones **Abriendo** / **Cerrando** para filtrar las notas según la dirección del fuelle.
   - Tocá notas MIDI desde tu teclado o secuenciador y observá el teclado visual iluminarse.

---

## Colores en el teclado visual

| Color   | Significado                              |
|---------|------------------------------------------|
| Amarillo | La nota suena al **abrir** el fuelle    |
| Rojo    | La nota suena al **cerrar** el fuelle    |
| Cian    | La nota suena en **ambas** direcciones   |

---

## Estructura del proyecto

```
BandoneonVST/
├── CMakeLists.txt
├── Source/
│   ├── PluginProcessor.h / .cpp   # Motor de audio y síntesis MIDI
│   ├── PluginEditor.h / .cpp      # Interfaz gráfica
│   └── BandoneonData.h            # Mapa de botones y notas del teclado
├── Resources/
│   └── teclados_recortado_balanceado.png
└── JUCE/                          # Submodule del framework JUCE
```

---

## Tecnologías utilizadas

- [JUCE](https://juce.com/) — Framework de audio multiplataforma
- [FluidSynth](https://www.fluidsynth.org/) — Motor de síntesis SoundFont
- [CMake](https://cmake.org/) — Sistema de build

---

## Licencia

Este proyecto se distribuye bajo la licencia **MIT**. Ver [LICENSE](LICENSE) para más detalles.

---

## Autor

Desarrollado por **Nacho** — inspirado en el sonido del tango rioplatense.
