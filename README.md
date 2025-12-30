# Monitor de Consumo Energético ⚡ (C++ Edition)

Aplicación de escritorio nativa desarrollada en **C++ (WinAPI)** para la gestión y análisis de consumo energético en tiempo real. Este proyecto se distingue por su máximo rendimiento y eficiencia algorítmica, implementando estructuras **Heap (STL)** y arquitectura **Dual Heap** para análisis estadístico instantáneo.

![Dashboard Preview](https://via.placeholder.com/800x400?text=WinAPI+Interface+Preview)

## 🚀 Características Principales

### 🧠 Core Algorítmico (High Performance)
*   **MaxHeap y MinHeap (STL):** Uso de `std::push_heap` y `std::pop_heap` para acceso $O(1)$ a extremos.
*   **Dual Heap (Mediana en $O(1)$):** Estrategia avanzada para cálculo de mediana en tiempo real sin reordenar, permitiendo alertas dinámicas.
*   **Heapsort:** Implementación de `std::sort_heap` para generar rankings de consumo ($O(n \log n)$).
*   **Gestión de Memoria RAII:** Uso de `std::vector` y destructores automáticos para cero fugas de memoria.

### 💻 Funcionalidades Desktop
*   **Interfaz Nativa (WinAPI):** Ventana ligera sin dependencias de frameworks web o .NET.
*   **Gráficos GDI:** Visualización de tendencias dibujada píxel a píxel con GDI (Graphics Device Interface), incluyendo ejes etiquetados.
*   **Alertas Dinámicas:** El sistema aprende del historial (Mediana) y alerta si el consumo duplica lo habitual.
*   **Persistencia Binaria/Texto:** Almacenamiento local optimizado en `data.txt`.
*   **Costo Automático:** Estimación monetaria inmediata al ingresar datos.

## 🛠️ Tecnologías

*   **Lenguaje:** C++17 Standard.
*   **GUI:** Windows API (Win32/User32/GDI32).
*   **Estd. de Datos:** STL Vector, Heap Algorithms.
*   **IDE Recomendado:** Code::Blocks / Visual Studio Code.
*   **Compilador:** GCC (MinGW).

## ⚙️ Instalación y Compilación

1.  **Clonar el repositorio:**
    ```bash
    git clone https://github.com/bxd-Musician/Heapsort.git
    cd Heapsort
    ```

2.  **Compilación Manual (g++):**
    Asegúrese de tener MinGW instalado.
    ```bash
    cd src
    g++ main.cpp EnergyManager.cpp -o energia.exe -lgdi32 -luser32 -lcomctl32 -static-libgcc -static-libstdc++
    ```

3.  **Compilación con Code::Blocks:**
    *   Abra `src/EnergiaMonitor.cbp`.
    *   Presione `F9` (Build & Run).

4.  **Ejecutar:**
    ```bash
    ./energia.exe
    ```

## 📄 Informe Técnico
El proyecto incluye un informe académico detallado en formato LaTeX sobre la implementación de los algoritmos Heap en C++:
`src/reporte_final.tex`

## 📧 Contacto / Autor
Repositorio oficial: [bxd-Musician/Heapsort](https://github.com/bxd-Musician/Heapsort)
