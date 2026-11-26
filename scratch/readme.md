Для **ESP32-C6-Touch-LCD-1.47** лучше использовать библиотеки и версии, рекомендованные Waveshare. Для официальных примеров указаны следующие зависимости: **GFX_Library_for_Arduino 1.5.9**, **FastIMU 1.2.8**, **esp_lcd_touch_axs5106l 2.6.1** и **LVGL 8.4.0**. Версии лучше не смешивать, особенно для LVGL и драйвера сенсорного экрана. <citation src="1"></citation>

## Таблица возможностей и библиотек

| Возможность | Библиотека или API | Что использовать |
|---|---|---|
| Программирование ESP32-C6 | Arduino-ESP32 core | Пакет плат ESP32 от Espressif |
| GPIO: входы и выходы | Arduino API | `pinMode()`, `digitalRead()`, `digitalWrite()` |
| Аналоговый вход | Arduino-ESP32 core | `analogRead()` |
| PWM | Arduino-ESP32 core | `ledcAttach()`, `ledcWrite()` |
| UART | Arduino-ESP32 core | `HardwareSerial` |
| I²C | Arduino-ESP32 core | `Wire` |
| SPI | Arduino-ESP32 core | `SPI` |
| LCD | `GFX_Library_for_Arduino` | Версия **1.5.9** |
| Графический интерфейс | `lvgl` | Версия **8.4.0** |
| Сенсорный экран | `esp_lcd_touch_axs5106l` | Версия **2.6.1** |
| IMU QMI8658A | `FastIMU` | Версия **1.2.8** |
| microSD/TF-карта | Arduino API | `SD` или `SD.begin()` |
| Wi‑Fi | Arduino-ESP32 core | `WiFi.h` |
| Bluetooth LE | Arduino-ESP32 core | `BLEDevice.h` или BLE API ESP-IDF |
| Zigbee | ESP-IDF / Arduino Zigbee API | Компоненты Zigbee для ESP32-C6 |
| Thread | ESP-IDF OpenThread | OpenThread-компоненты ESP-IDF |
| USB | Arduino-ESP32 / TinyUSB / ESP-IDF | Зависит от USB-задачи |
| Аккумулятор | Arduino API + ADC | `analogRead()` для GPIO контроля VBAT |
| Зарядка аккумулятора | Аппаратная схема платы | Отдельная библиотека не нужна |
| Кнопки BOOT и RESET | Arduino API | BOOT читается как обычный GPIO; RESET аппаратный |
| Энергосбережение | ESP-IDF или Arduino-обёртки | `esp_sleep.h` |
| RGB-светодиод, если установлен на вашей ревизии | `Adafruit_NeoPixel` или FastLED | Требуется проверить наличие и GPIO светодиода |

## 1. Базовая поддержка платы

В Arduino IDE установите пакет **esp32 by Espressif Systems** и выберите:

```text
ESP32C6 Dev Module
```

Отдельная библиотека для самого микроконтроллера не нужна: периферия подключается средствами ядра Arduino-ESP32.

Базовые заголовочные файлы:

```cpp
#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
```

## 2. LCD-дисплей

Для официального примера Waveshare используется:

```cpp
#include <Arduino_GFX_Library.h>
```

Библиотека называется **GFX_Library_for_Arduino**, рекомендуемая версия — **1.5.9**.

Для этой платы дисплей настраивается как контроллер **ST7789**, несмотря на то, что на модуле используется дисплейный чип JD9853, совместимый с данной схемой инициализации. Пример конфигурации:

```cpp
Arduino_DataBus *bus = new Arduino_ESP32SPI(
    45,  // DC
    21,  // CS
    38,  // SCK
    39   // MOSI
);

Arduino_GFX *gfx = new Arduino_ST7789(
    bus,
    47,  // RST
    0,   // rotation
    false,
    172, // width
    320, // height
    34,  // col offset 1
    0,   // row offset 1
    34,  // col offset 2
    0    // row offset 2
);
```

Минимальный вывод текста:

```cpp
#include <Arduino_GFX_Library.h>

Arduino_DataBus *bus = new Arduino_ESP32SPI(45, 21, 38, 39);
Arduino_GFX *gfx = new Arduino_ST7789(
    bus, 47, 0, false, 172, 320, 34, 0, 34, 0
);

void setup() {
    gfx->begin();
    gfx->fillScreen(BLACK);
    gfx->setTextColor(WHITE);
    gfx->setTextSize(2);
    gfx->setCursor(10, 20);
    gfx->println("Hello");
}

void loop() {
}
```

Эта библиотека подходит для:

- текста;
- линий и прямоугольников;
- окружностей;
- заливки;
- растровых изображений;
- вывода буферов;
- базовой графики.

## 3. Графический интерфейс LVGL

Для окон, кнопок, списков, слайдеров, графиков и сложного сенсорного интерфейса используйте:

```cpp
#include <lvgl.h>
```

Рекомендуемая версия для официальных примеров платы — **LVGL 8.4.0**. Примеры Waveshare используют её вместе с GFX-библиотекой и драйвером AXS5106L. <citation src="1"></citation>

LVGL позволяет создавать:

- кнопки;
- переключатели;
- ползунки;
- выпадающие списки;
- вкладки;
- меню;
- графики;
- индикаторы;
- виртуальные клавиатуры;
- анимации;
- темы оформления;
- интерфейсы управления устройствами.

Минимальная логика обычно выглядит так:

```cpp
lv_init();

// Создание дисплея и буфера
// Подключение callback-функции вывода
// Подключение callback-функции сенсора

lv_obj_t *label = lv_label_create(lv_scr_act());
lv_label_set_text(label, "ESP32-C6");
lv_obj_center(label);
```

Для работы LVGL потребуется не только подключить библиотеку, но и написать адаптер между:

- LVGL и `Arduino_GFX_Library`;
- LVGL и `esp_lcd_touch_axs5106l`.

В официальном наборе Waveshare уже есть необходимые примеры и файл конфигурации `lv_conf.h`.

## 4. Сенсорный экран

Для контроллера **AXS5106L** используется:

```cpp
#include <esp_lcd_touch_axs5106l.h>
```

Рекомендуемая версия — **2.6.1**. В Arduino эта библиотека устанавливается вручную из комплекта примеров Waveshare. <citation src="1"></citation>

Сенсор подключён по I²C. Для низкоуровневой работы можно использовать `Wire`, но для получения координат и событий лучше применять драйвер AXS5106L.

С его помощью можно обрабатывать:

- координаты касания;
- нажатие;
- отпускание;
- несколько точек касания, если это поддерживается конкретной конфигурацией;
- события для LVGL;
- свайпы и жесты, реализованные программно.

Типовая логика обработки:

```cpp
if (touch.touched()) {
    int x = touch.x();
    int y = touch.y();

    Serial.printf("Touch: %d, %d\n", x, y);
}
```

Названия методов могут отличаться в зависимости от версии драйвера, поэтому для этой платы предпочтительнее взять готовый пример `04_lvgl_arduino_v8` и использовать его инициализацию без изменений.

## 5. IMU QMI8658A

Для акселерометра и гироскопа используется:

```cpp
#include <FastIMU.h>
```

Рекомендуемая версия — **1.2.8**. <citation src="1"></citation>

Библиотека позволяет получать:

- ускорение по осям X/Y/Z;
- угловую скорость;
- ориентацию;
- наклон;
- данные для распознавания встряхивания;
- данные для управления жестами.

В официальном наборе есть пример `02_qmi8658_output`, который выводит данные QMI8658 в последовательный порт, а пример `07_lvgl_qmi8658` отображает показания IMU на LCD через LVGL. <citation src="1"></citation>

Для более простой работы с QMI8658 также можно использовать `Wire` напрямую и отправлять команды регистрам датчика, но это потребует самостоятельно реализовать:

- инициализацию;
- проверку ID;
- настройку диапазонов;
- чтение регистров;
- пересчёт значений в `g` и °/с.

## 6. TF/microSD-карта

Для карты отдельная сторонняя библиотека обычно не нужна. Используется встроенная библиотека Arduino-ESP32:

```cpp
#include <SD.h>
#include <SPI.h>
```

Пример операций:

```cpp
if (!SD.begin(SD_CS)) {
    Serial.println("SD error");
    return;
}

File file = SD.open("/test.txt", FILE_WRITE);

if (file) {
    file.println("Hello World!");
    file.close();
}
```

Подходит для:

- чтения и записи файлов;
- хранения изображений;
- загрузки шрифтов;
- журналирования измерений;
- конфигурационных файлов;
- хранения ресурсов LVGL;
- проигрывания данных, если добавить соответствующий декодер.

Карта должна быть отформатирована в **FAT32**. Официальный пример платы называется `03_sd_card_test`. <citation src="1"></citation>

Учитывайте, что LCD и TF-карта используют SPI и имеют общие линии. Поэтому нужно правильно настроить отдельные сигналы `CS` и не обращаться к обоим устройствам одновременно без корректного выбора ведомого устройства.

## 7. Wi‑Fi

Для Wi‑Fi используется встроенная библиотека Arduino-ESP32:

```cpp
#include <WiFi.h>
```

Она позволяет создавать:

- Wi‑Fi-клиент;
- точку доступа;
- веб-сервер;
- HTTP-клиент;
- MQTT-клиент совместно с отдельной MQTT-библиотекой;
- OTA-загрузчик;
- сетевой монитор;
- синхронизацию времени через NTP.

Пример:

```cpp
#include <WiFi.h>

const char *ssid = "MyWiFi";
const char *password = "password";

void setup() {
    Serial.begin(115200);

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println(WiFi.localIP());
}

void loop() {
}
```

Для веб-сервера можно использовать:

```cpp
#include <WebServer.h>
```

Для MQTT — одну из библиотек:

```text
PubSubClient
AsyncMqttClient
ArduinoMqttClient
```

## 8. Bluetooth Low Energy

Для BLE используйте API ESP32 Arduino:

```cpp
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
```

Можно создавать:

- BLE-сервер;
- BLE-клиент;
- сервисы и характеристики;
- маяки;
- сканеры устройств;
- BLE-пульты;
- устройства для передачи показаний датчиков.

Для ESP32-C6 лучше проверять совместимость конкретной BLE-библиотеки с установленной версией Arduino-ESP32. Для новых проектов предпочтительнее использовать актуальный BLE API, который поставляется вместе с ядром, либо напрямую NimBLE-компоненты ESP-IDF.

## 9. Zigbee и Thread

ESP32-C6 аппаратно поддерживает не только Wi‑Fi и BLE, но также Zigbee и Thread. Однако для них обычно используют не классические Arduino-библиотеки, а **ESP-IDF**:

- Zigbee stack ESP-IDF;
- OpenThread;
- Matter поверх Thread или Wi‑Fi;
- компоненты Espressif Component Registry.

Для таких проектов рекомендуется:

```text
ESP-IDF
esp-zigbee-lib
OpenThread
esp-matter
```

Arduino подходит для простых Zigbee-проектов только при наличии соответствующей поддержки в установленном ядре. Для полноценного координатора, роутера или Matter-устройства лучше использовать ESP-IDF.

## 10. USB

Для обычной прошивки и последовательного монитора дополнительные библиотеки не требуются:

```cpp
Serial.begin(115200);
```

Для создания USB-устройств могут использоваться:

- встроенная USB-поддержка Arduino-ESP32;
- TinyUSB;
- USB-компоненты ESP-IDF.

В зависимости от задачи плата может выступать как:

- USB Serial/JTAG-устройство;
- HID-клавиатура;
- HID-мышь;
- пользовательское USB-устройство;
- CDC-устройство.

Совместимость конкретного USB-режима нужно проверять для выбранной версии ядра ESP32-C6.

## 11. Измерение напряжения аккумулятора

Для чтения напряжения батареи отдельная библиотека не нужна:

```cpp
int raw = analogRead(BATTERY_ADC_PIN);
```

Нужно учитывать:

- номер GPIO, подключённого к цепи измерения;
- коэффициент делителя напряжения;
- опорное напряжение ADC;
- калибровку ADC.

Расчёт обычно выглядит так:

\[
V_{\text{battery}} =
V_{\text{ADC}} \times
\frac{R_1 + R_2}{R_2}
\]

Но конкретные сопротивления делителя нужно брать из схемы именно вашей ревизии платы.

## 12. Управление яркостью LCD

Если подсветка подключена к PWM-управляемому GPIO, используется встроенный LEDC API Arduino-ESP32:

```cpp
const int backlightPin = /* GPIO подсветки */;

void setup() {
    ledcAttach(backlightPin, 5000, 8);
    ledcWrite(backlightPin, 128); // примерно 50%
}
```

Можно реализовать:

- регулировку яркости;
- автоматическое затемнение;
- выключение подсветки;
- ночной режим;
- экономию энергии.

В официальных примерах имеется `06_lvgl_brightness`, демонстрирующий управление яркостью и экраном через LVGL. <citation src="1"></citation>

## 13. Энергосбережение

Используйте заголовочный файл ESP-IDF:

```cpp
#include "esp_sleep.h"
```

Поддерживаются:

- light sleep;
- deep sleep;
- пробуждение по таймеру;
- пробуждение по GPIO;
- пробуждение по внешнему сигналу;
- отключение неиспользуемых периферийных блоков.

Пример:

```cpp
#include "esp_sleep.h"

void setup() {
    esp_sleep_enable_timer_wakeup(10ULL * 1000000ULL);
    esp_deep_sleep_start();
}

void loop() {
}
```

Перед переходом в deep sleep желательно отдельно выключить:

- подсветку LCD;
- Wi‑Fi;
- BLE;
- SD-карту;
- ненужные датчики.

## 14. Рекомендуемый набор библиотек для большинства проектов

Если нужен полноценный сенсорный графический проект, установите:

```text
ESP32 by Espressif Systems
GFX_Library_for_Arduino 1.5.9
lvgl 8.4.0
FastIMU 1.2.8
esp_lcd_touch_axs5106l 2.6.1
```

В коде обычно понадобятся:

```cpp
#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <WiFi.h>
#include <Arduino_GFX_Library.h>
#include <lvgl.h>
#include <FastIMU.h>
#include <esp_lcd_touch_axs5106l.h>
```

Для первого запуска разумно идти в таком порядке:

1. `01_gfx_helloworld` — проверить LCD.
2. `02_qmi8658_output` — проверить IMU.
3. `03_sd_card_test` — проверить TF-карту.
4. `04_lvgl_arduino_v8` — проверить LVGL.
5. `05_lvgl_battery` — проверить ADC аккумулятора.
6. `06_lvgl_brightness` — проверить подсветку.
7. `07_lvgl_qmi8658` — объединить интерфейс и IMU.
8. `08_lvgl_image` — вывести изображение с LVGL. <citation src="1"></citation>

Главное практическое правило: для этой платы не стоит сразу устанавливать самые новые версии всех библиотек. Официальные примеры Waveshare рассчитаны на согласованный набор версий, особенно **LVGL 8.4.0**, `GFX_Library_for_Arduino 1.5.9`, `FastIMU 1.2.8` и `esp_lcd_touch_axs5106l 2.6.1`.