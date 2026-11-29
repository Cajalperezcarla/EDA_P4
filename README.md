# Práctica 4 - Programación de TAD genérico arborescente en C++ (Curso 2026/27)
## Descripción 

Implementación en C++ de una colección genérica de ítems temáticos fechados (`coleccionITF`) en memoria dinámica utilizando un **Árbol Binario de Búsqueda (ABB)** ordenado por el identificador del ítem. 

La práctica integra también el TAD no genérico `Anuncio`, el TAD `Fecha`, la pila genérica en memoria dinámica `Pila` (para el recorrido del iterador) y el programa principal `practica4.cpp`, encargado de gestionar automáticamente una colección de anuncios leyendo instrucciones desde `entrada.txt` y escribiendo la traza de resultados en `salida.txt`. 

## Objetivos 
- Implementar el TAD genérico `coleccionITF` mediante un **Árbol Binario de Búsqueda (ABB)** en memoria dinámica. 
- Mantener la especificación de los TAD `Anuncio` y `coleccionITF` de la Práctica 3.
- Implementar el iterador de la colección para recorrer los ítems en **orden lexicográfico ascendente** por identificador (**in-orden**), apoyándose en una pila dinámica. 
- Respetar los recorridos exigidos en operaciones concretas: 
    - `delTema`: recorrido en **pre-orden**. 
    - `obsoletos`: recorrido en **post-orden**. 
- Procesar órdenes desde un fichero de texto (`entrada.txt`) y generar el fichero de resultados (`salida.txt`) respetando estrictamente los formatos especificados. 

## Funcionalidades 
El programa permite procesar las siguientes instrucciones: 
- `A`: Añadir un nuevo anuncio (sin duplicados). 
- `C`: Modificar/actualizar los datos de un anuncio existente. 
- `O`: Obtener y mostrar la información completa de un anuncio por identificador. 
- `E` / `EC`: Comprobar la existencia de un anuncio por identificador o de anuncios por categoría. 
- `B` / `BC`: Eliminar un anuncio concreto o todos los anuncios de una categoría. 
- `P`: Purgar los anuncios con fecha de publicación estrictamente anterior a una fecha dada. 
- `LO` / `LC`: Listar identificadores de anuncios obsoletos (post-orden) o de una categoría (pre-orden). 
- `LT`: Listar todos los anuncios almacenados ordenados lexicográficamente por identificador (iterador in-orden). 

## Estructura del proyecto 
.

├── anuncio.cpp 

├── anuncio.hpp 

├── coleccionITF.hpp 

├── fecha.cpp 

├── fecha.hpp 

├── piladinamica.hpp 

├── practica4.cpp 

├── entrada.txt 

├── salida.txt 

└── README.md 
## Compilación 
Compilar en `lab000.unizar.es` (o entorno Linux compatible) con soporte para C++11: ```bash 
g++ -std=c++11 *.cpp -o practica4