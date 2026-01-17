# ESP32 DHT11 MQTT Client

Este proyecto permite leer datos de temperatura y humedad de un sensor **DHT11** y publicarlos en un broker **MQTT** utilizando un **ESP32**. 

## Características
* Lectura de temperatura y humedad.
* Conexión mediante Wi-Fi.
* Publicación de datos vía protocolo MQTT.

## Requisitos Hardware
* **Microcontrolador:** ESP32.
* **Sensor:** DHT11.
* **Resistencia:** 10kΩ (si tu módulo DHT11 no la incluye).
* **Cables:** Jumpers y protoboard.

## Configuración del Software

### 1. Gestión de información privada (Seguridad)
Por seguridad, las credenciales de Wi-Fi y MQTT no se suben al repositorio.
1.  Navega a la carpeta `include/`.
2.  Renombra `secrets.h.example` a `secrets.h`.
3.  Introduce tus credenciales reales:
    ```cpp
    #define WIFI_SSID "TU_WIFI"
    #define WIFI_PASS "TU_PASSWORD"
    #define MQTT_SERVER "IP_BROKER"
    ```

### 1. Clonar el repositorio
```bash
1.  git clone https://github.com/alexLara97/esp32-dht11-mqtt.git
2.  Abre la carpeta en VS Code con PlatformIO.
3.  Pulsa en Build y luego en Upload.
