# Tarjeta SD - Arduino/ESP32

Programa Arduino/ESP32 para escribir, leer y gestionar archivos en una tarjeta SD usando la interfaz SPI. Sistema basico para almacenamiento de datos en sistemas embebidos.

---

## Descripcion

Este proyecto implementa un sistema de lectura/escritura en tarjeta SD que:

- Inicializa una tarjeta SD mediante interfaz SPI
- Crea archivos de texto en la tarjeta SD
- Escribe datos en archivos existentes
- Lee el contenido de archivos almacenados
- Maneja errores de conexion y operaciones de archivo

Ideal para proyectos de logging de datos, dataloggers, sistemas IoT o almacenamiento de informacion en microcontroladores.

---

## Componentes Necesarios

| Componente | Cantidad | Notas |
|:---|:---|:---|
| Arduino/ESP32 | 1 | Compatible con SPI |
| Modulo lector SD Card | 1 | Interfaz SPI |
| Tarjeta SD | 1 | Cualquier capacidad (recomendado: 2GB-32GB) |
| Cables DuPont | 6+ | Para conexiones |
| Breadboard (opcional) | 1 | Para facilitar montaje |

---

## Conexiones

Conecta el modulo de tarjeta SD al Arduino/ESP32 de la siguiente manera:

### Arduino UNO/MEGA

| Modulo SD | Arduino UNO | Arduino MEGA |
|:---|:---|:---|
| VCC | 5V | 5V |
| GND | GND | GND |
| MOSI | Pin 11 | Pin 51 |
| MISO | Pin 12 | Pin 50 |
| SCK | Pin 13 | Pin 52 |
| CS | Pin 5 | Pin 5 |

### ESP32

| Modulo SD | ESP32 |
|:---|:---|
| VCC | 3.3V |
| GND | GND |
| MOSI | GPIO 23 |
| MISO | GPIO 19 |
| SCK | GPIO 18 |
| CS | GPIO 5 |

**Nota:** El pin CS puede modificarse en el codigo si es necesario.

---

## Instalacion

### 1. Requisitos Previos

- Arduino IDE instalado
- Libreria SD.h (incluida por defecto en Arduino)
- Tarjeta SD formateada (FAT32 recomendado)

### 2. Verificar Libreria

La libreria SD.h viene incluida en Arduino IDE. Si usas ESP32, asegurate de tener el soporte de ESP32 instalado.

### 3. Cargar el Codigo

1. Copia el contenido de main.cpp
2. Pégalo en Arduino IDE
3. Selecciona tu placa: Tools → Board
4. Selecciona el puerto: Tools → Port
5. Haz clic en Upload

---

## Como Usar

1. **Abre el Monitor Serie:**
   - Arduino IDE → Tools → Serial Monitor
   - Velocidad: 9600 baud

2. **Esperaras ver:**

```
Iniciando SD ...
Inicializacion exitosa.
Creando/Escribiendo en archivo.txt...
Archivo escrito y guardado correctamente.

Leyendo el contenido de archivo.txt:
-------------------------
Hola! Este archivo ha sido creado directamente por el ESP32.
-------------------------
```

3. **El archivo se guardara en la raiz de la tarjeta SD** con el nombre "archivo.txt"

---

## Estructura del Codigo

### setup()

```
1. Inicializa comunicacion Serial a 9600 baud
2. Inicializa la tarjeta SD mediante SD.begin(CS_PIN)
3. Abre o crea archivo.txt en modo FILE_WRITE
4. Escribe contenido en el archivo
5. Cierra el archivo para guardar cambios
6. Abre el archivo en modo lectura
7. Lee e imprime el contenido linea por linea
8. Cierra el archivo
```

### loop()

- Esta vacio (el programa solo ejecuta una vez en setup)
- Puede modificarse para ejecutar operaciones periodicas

---

## Explicacion de Funciones Clave

### SD.begin(CS_PIN)

Inicializa la comunicacion SPI con la tarjeta SD.

```cpp
if (!SD.begin(CS_PIN)) {
  Serial.println("Error: no se pudo inicializar SD");
  return;
}
```

### SD.open(ruta, modo)

Abre un archivo. Modos disponibles:

- FILE_READ: Abre para lectura (por defecto)
- FILE_WRITE: Abre para lectura y escritura (crea si no existe)

```cpp
myFile = SD.open("/archivo.txt", FILE_WRITE);
```

### myFile.println() y myFile.write()

Escribe datos en el archivo.

```cpp
myFile.println("Contenido");     // Escribe con salto de linea
myFile.write(variable);           // Escribe bytes
```

### myFile.available() y myFile.read()

Lee datos del archivo.

```cpp
while (myFile.available()) {
  Serial.write(myFile.read());
}
```

### myFile.close()

Cierra el archivo y guarda cambios.

```cpp
myFile.close();
```

---

## Configuracion de Pines

El pin CS puede modificarse en la linea:

```cpp
const int CS_PIN = 5; // Cambia 5 por tu pin
```

Los pines SPI (MOSI, MISO, SCK) son fijos segun la placa:

- Arduino UNO: 11, 12, 13
- Arduino MEGA: 51, 50, 52
- ESP32: 23, 19, 18

---

## Solucion de Problemas

| Problema | Solucion |
|:---|:---|
| "No se pudo inicializar la tarjeta" | Verifica las conexiones SPI, especialemente MOSI, MISO, SCK |
| La tarjeta no se detecta | Formatea la SD en FAT32, intenta otro pin CS |
| Error al crear archivo | Verifica permisos de escritura, intenta con otro nombre |
| El archivo no aparece en la SD | Asegurate de usar myFile.close() para guardar cambios |
| Datos incompletos | Añade delays entre operaciones, verifica velocidad SPI |
| Caracteres raros al leer | Asegurate de que el archivo esta correctamente guardado |

---

## Ejemplos Adicionales

### Crear multiples archivos

```cpp
File file1 = SD.open("/datos.txt", FILE_WRITE);
file1.println("Datos 1");
file1.close();

File file2 = SD.open("/config.txt", FILE_WRITE);
file2.println("Configuracion");
file2.close();
```

### Verificar si archivo existe

```cpp
if (SD.exists("/archivo.txt")) {
  Serial.println("Archivo existe");
} else {
  Serial.println("Archivo no existe");
}
```

### Eliminar archivo

```cpp
SD.remove("/archivo.txt");
```

### Listar archivos en directorio

```cpp
File dir = SD.open("/");
File file = dir.openNextFile();

while (file) {
  Serial.println(file.name());
  file = dir.openNextFile();
}
```

---

## Consideraciones Importantes

1. **Siempre cierra archivos:** Usa myFile.close() para asegurar que los datos se escriban correctamente
2. **Formatea la SD:** Formatea en FAT32 antes de usar
3. **Voltaje:** ESP32 usa 3.3V, asegurate que el modulo SD sea compatible
4. **Velocidad SPI:** Puedes ajustar la velocidad si tienes problemas
5. **Manejo de errores:** Siempre verifica si las operaciones tuvieron exito
6. **Nombres de archivos:** Usa rutas como "/archivo.txt" o "/carpeta/archivo.txt"

---

## Recursos Utiles

- Documentacion Arduino SD: https://www.arduino.cc/en/Reference/SD
- Documentacion ESP32: https://docs.espressif.com/
- Estandar FAT32: https://en.wikipedia.org/wiki/File_Allocation_Table

---

## Licencia

Este proyecto es de codigo abierto y libre de usar para fines educativos y personales.

---

## Autor

Creado como practica de sistemas embebidos con Arduino/ESP32.
