#include <Arduino.h>
#include <SPI.h>
#include <SD.h>

File myFile;
const int CS_PIN = 5; // Pin CS para el ESP32

void setup() {
  Serial.begin(9600);
  delay(1000);
  Serial.println("\nIniciando SD ...");
  
  if (!SD.begin(CS_PIN)) {
    Serial.println("❌ No se pudo inicializar la tarjeta. Revisa los cables.");
    return;
  }
  Serial.println("✅ Inicializacion exitosa.");
 
  // --- PASO 1: CREAR Y ESCRIBIR EL ARCHIVO ---
  Serial.println("Creando/Escribiendo en archivo.txt...");
  // FILE_WRITE crea el archivo si no existe, o añade texto al final si ya existe
  myFile = SD.open("/archivo.txt", FILE_WRITE); 
  
  if (myFile) {
    myFile.println("¡Hola! Este archivo ha sido creado directamente por el ESP32.");
    myFile.close(); // Cerramos para guardar los cambios físicamente
    Serial.println("✅ Archivo escrito y guardado correctamente.\n");
  } else {
    Serial.println("❌ Error al crear el archivo.");
  }

  // --- PASO 2: LEER EL ARCHIVO ---
  Serial.println("Leyendo el contenido de archivo.txt:");
  myFile = SD.open("/archivo.txt"); // Por defecto se abre en modo lectura
  
  if (myFile) {
    Serial.println("-------------------------");
    while (myFile.available()) {
      Serial.write(myFile.read()); // Imprime el texto letra por letra
    }
    Serial.println("\n-------------------------");
    myFile.close(); 
  } else {
    Serial.println("❌ Error al abrir el archivo para leerlo.");
  }
}

void loop() {
  // Vacío
}