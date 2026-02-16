# TallerColor1 – Procesamiento de Color con OpenCV

Este proyecto corresponde a un taller práctico de procesamiento digital de imágenes utilizando **C++** y **OpenCV**.
Incluye múltiples ejercicios enfocados en manipulación de color, corrección cromática y efectos visuales.

## Objetivo
Explorar técnicas de procesamiento de color y mejorar la comprensión de:

- Espacios de color (RGB, HSV)
- Saturación y ajuste cromático
- Segmentación con K-means
- Balance de blancos (Gray World)
- Corrección gamma
- Efectos visuales (viñeteado)

## Ejercicios implementados

### 1️ Conversión RGB → HSV
Convierte la imagen del espacio RGB a HSV para analizar tono, saturación y valor.

### 2️ Ajuste de Saturación
Incrementa o reduce la saturación para modificar la intensidad del color.

### 3️ Segmentación con K-Means
Agrupa los colores dominantes de la imagen mediante clustering.

### 4️ Balance de Blancos (Gray World)
Corrige dominantes de color suponiendo que el promedio global debe ser gris neutro.

### 6️ Corrección Gamma
Ajusta brillo y contraste mediante transformación gamma.

### 7️ Efecto Viñeta
Oscurece los bordes para centrar la atención en el sujeto.

Los resultados procesados se guardan en:

results/

## Requisitos

- C++17 o superior
- OpenCV 4.x
- CMake ≥ 3.10

## Compilación

mkdir build
cd build
cmake ..
cmake --build . --config Release

## Ejecución

.\build-vcpkg\src\Debug\taller.exe

El programa procesará la imagen imagen.jpg y guardará los resultados en la carpeta results/.

## Tecnologías utilizadas

- C++
- OpenCV
- CMake

## Autores

Jonathan Florez, Johan Cely, Harold Burbano
