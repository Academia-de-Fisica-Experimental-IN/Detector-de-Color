# Clasificador de Colores Auditivo con Arduino

> Un dispositivo que identifica colores específicos mediante un sensor TCS3200 y anuncia el resultado en voz alta utilizando un reproductor de MP3 DFPlayer Mini.

Este proyecto fue diseñado para reconocer un conjunto predefinido de colores. Al acercar un objeto al sensor, el sistema compara sus valores RGB con los valores calibrados en el código. Si encuentra una coincidencia, muestra el nombre del color en una pantalla LCD y reproduce un archivo de audio correspondiente.

## ✨ Características Principales

*   **Detección de Colores Específicos**: Reconoce valores RGB calibrados para colores como rojo, azul, rosa, etc.
*   **Respuesta Auditiva**: Utiliza un módulo DFPlayer Mini para reproducir el nombre del color detectado a través de un altavoz.
*   **Visualización en LCD**: Muestra el color identificado o un mensaje de "Color no registrado".
*   **Control de Volumen Interactivo**: Permite ajustar el volumen del audio en tiempo real enviando un número (0-30) a través del Monitor Serie del IDE de Arduino.
*   **Plataforma Abierta**: Basado en Arduino, una plataforma fácil de usar y modificar.

-----

## 🛠️ Componentes Necesarios

| Componente | Cantidad | Descripción |
| :--- | :---: | :--- |
| Arduino Uno | 1 | Placa microcontroladora principal. |
| Sensor de Color TCS3200/TCS230 | 1 | Sensor para medir los componentes RGB. |
| Módulo Reproductor MP3 DFPlayer Mini | 1 | Para reproducir los archivos de audio. |
| Pantalla LCD I2C 16x2 | 1 | Muestra la información del color. |
| Tarjeta MicroSD | 1 | Para almacenar los archivos de audio. |
| Altavoz (Speaker) 8Ω | 1 | Para emitir el sonido. |
| Protoboard (Placa de Pruebas) | 1 | Para montar el circuito sin soldar. |
| Cables Jumper | Varios | Para realizar las conexiones. |

-----

## 🔌 Conexiones

### Conexión del Display LCD I2C

| Pin del LCD | Pin del Arduino Uno |
| :---: | :---: |
| GND | GND |
| VCC | 5V |
| SDA | A4 |
| SCL | A5 |

### Conexión del Módulo DFPlayer Mini

| Pin del DFPlayer | Pin del Arduino Uno |
| :---: | :---: |
| VCC | 5V |
| RX | **12** |
| TX | **9** |
| SPK_1 / SPK_2 | Altavoz |
| GND | GND |

### Conexión del Sensor de Color TCS3200

| Pin del Sensor | Pin del Arduino Uno |
| :---: | :---: |
| S0 | 4 |
| S1 | 5 |
| S2 | 6 |
| S3 | 7 |
| OUT | 8 |
| VCC | 5V |
| GND | GND |

-----

## 📚 Librerías Necesarias

Para que el código compile correctamente, necesitas instalar las siguientes librerías desde el Gestor de Librerías del IDE de Arduino:

1.  **LiquidCrystal I2C** (por Frank de Brabander)
2.  **DFRobotDFPlayerMini** (por DFRobot)

-----

## 🔊 Preparación del Módulo DFPlayer y la Tarjeta SD

El audio es una parte crucial de este proyecto. Sigue estos pasos:

1.  **Formatea la Tarjeta MicroSD**: Usa el formato **FAT16** o **FAT32**.
2.  **Crea una carpeta `mp3`**: Dentro de la tarjeta SD, crea una carpeta llamada `mp3`.
3.  **Nombra los archivos de audio**: Guarda tus archivos MP3 dentro de la carpeta `mp3` y nómbralos con un número de 4 dígitos al principio. El código está configurado para usar los siguientes archivos:
    *   `0004_rojo.mp3`
    *   `0005_rosa.mp3`
    *   `0006_azul.mp3`
    *   `0009_amarillo.mp3`
    *   `0010_naranjo.mp3`

-----

## 🎨 Uso y Calibración

**¡IMPORTANTE!** Los valores de color en el código son muy sensibles a la luz ambiental y a la distancia del objeto. Es muy probable que necesites recalibrarlos.

1.  **Abre el Monitor Serie**: Con el Arduino conectado, abre el Monitor Serie a **9600 baudios**.
2.  **Observa los valores**: El monitor te mostrará las lecturas `Int R`, `Int V` e `Int A` en tiempo real.
3.  **Toma nota**: Coloca cada uno de tus objetos de color frente al sensor y anota los rangos de valores que produce para R, V y A.
4.  **Modifica el código**: Ve a la función `detectarColor()` en el archivo `.ino` y actualiza los valores en las sentencias `if` con los que anotaste.
    ```cpp
    // Ejemplo de línea a modificar
    if ((R == 4 || R == 5) && (V == 12 || V == 13) && (A == 9 || A == 10)) {
      reproducirColor("ROJO", 4);
    }
    ```

## 👥 Autores y Agradecimientos

Este proyecto fue creado con fines educativos y de aprendizaje por:

*   [Benjamín Contreras Colloma]
*   [Pablo Cruzat Valenzuela]

## 📜 Licencia

Este proyecto es de dominio público o se puede licenciar bajo la **Licencia MIT**, que permite su libre uso, modificación y distribución.
