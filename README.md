# Xiaozhi para ESP32-S3 N16R8 (2 USB-C) + INMP441 + PCM5102 + OLED + pulsador

Adaptacion de Xiaozhi 2.2.2 (base: Xiaozhi-for-XiaoESP32S3). Solo cambian las conexiones:
placa nueva `esp32s3-n16r8-pcm5102` en `main/boards/`.

## Conexiones

Todo GND comun. Usa un riel 3V3, un riel 5V y un riel GND en la protoboard.

| Componente | Pin del modulo | ESP32-S3 |
|---|---|---|
| INMP441 (micro) | SCK | GPIO4 |
| | WS | GPIO5 |
| | SD | GPIO6 |
| | L/R | GND |
| | VDD | 3V3 |
| | GND | GND |
| PCM5102 (DAC) | BCK | GPIO15 |
| | LCK (LRCK) | GPIO16 |
| | DIN | GPIO17 |
| | VIN | 5V |
| | GND | GND |
| | SCK | GND |
| OLED I2C | SDA | GPIO8 |
| | SCL | GPIO9 |
| | VCC | 3V3 |
| | GND | GND |
| Pulsador | pata 1 | GPIO10 |
| | pata 2 | GND |

Salida de audio: jack 3.5 mm del PCM5102 -> cable -> entrada AUX del parlante JBL.

Notas del PCM5102 (segun la version del modulo): puentes del reverso FLT=GND, DEMP=GND, XSMT=3V3 (o puente cerrado), FMT=GND.
Si no suena, revisa XSMT.

## Uso del pulsador
Mantener presionado = hablar; soltar = enviar.

## Obtener el .bin (compilacion en GitHub, sin instalar nada)
1. Sube este contenido a un repositorio nuevo de GitHub (raiz del repo = esta carpeta).
2. Ve a **Actions** > **Compilar firmware ESP32-S3 N16R8** > **Run workflow** (o se lanza solo al hacer push).
3. Espera ~15-25 min. En el resultado, baja el artifact `esp32s3-n16r8-pcm5102-merged-binary` (usa `-sh1106` si tu OLED es SH1106).
4. Descomprime: te queda `merged-binary.bin`.

## Flashear
Conecta el USB-C marcado **COM/UART** (el que tiene el chip USB-serie). Con esptool:

    pip install esptool
    esptool.py --chip esp32s3 --port COMx --baud 921600 write_flash 0x0 merged-binary.bin

(o en https://espressif.github.io/esptool-js/ con direccion 0x0).
Si no entra: manten BOOT, pulsa RESET, suelta BOOT, y repite.

## Compilar en tu PC (opcional, ESP-IDF 5.5.2)
    idf.py set-target esp32s3
    python scripts/release.py esp32s3-n16r8-pcm5102 --name esp32s3-n16r8-pcm5102
    # resultado: build/merged-binary.bin
