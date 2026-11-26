Минимальный пример для **GFX_Library_for_Arduino**:

```cpp
#include <Arduino_GFX_Library.h>

#define COLOR_BLACK   0x0000
#define COLOR_WHITE   0xFFFF
#define COLOR_RED     0xF800
#define COLOR_GREEN   0x07E0
#define COLOR_BLUE    0x001F
#define COLOR_YELLOW  0xFFE0
#define COLOR_CYAN    0x07FF
#define COLOR_MAGENTA 0xF81F
#define COLOR_ORANGE  0xFD20
#define COLOR_PURPLE  0x780F
#define COLOR_GRAY    0x8410
#define COLOR_BROWN   0xA145
#define COLOR_PINK    0xF81F

#define LCD_SCK   1
#define LCD_MOSI  2
#define LCD_MISO  3
#define LCD_CS   14
#define LCD_DC   15
#define LCD_RST  22
#define LCD_BL   23

Arduino_DataBus *bus = new Arduino_ESP32SPI(
  LCD_DC,
  LCD_CS,
  LCD_SCK,
  LCD_MOSI,
  LCD_MISO
);

Arduino_GFX *gfx = new Arduino_ST7789(
  bus,
  LCD_RST,  // GPIO22
  0,         // rotation
  true,      // IPS / инверсия для IPS
  172,       // width
  320,       // height
  34,        // col_offset1
  0,         // row_offset1
  34,        // col_offset2
  0          // row_offset2
);

void setup() {
  // Подсветка
  ledcAttach(LCD_BL, 5000, 8);
  ledcWrite(LCD_BL, 180);

  // Запуск дисплея
  gfx->begin();
  gfx->fillScreen(BLACK);

  // Текст
  gfx->setTextColor(WHITE);
  gfx->setTextSize(2);
  gfx->setCursor(10, 20);
  gfx->println("ESP32-C6");

  // Прямоугольник
  gfx->drawRect(10, 60, 150, 80, GREEN);

  // Круг
  gfx->fillCircle(86, 220, 30, BLUE);

  // Линия
  gfx->drawLine(0, 300, 171, 300, RED);
}

void loop() {
}
```

Распиновка:

```text
LCD_SCK  GPIO1
LCD_MOSI GPIO2
LCD_MISO GPIO3
LCD_CS   GPIO14
LCD_DC   GPIO15
LCD_RST  GPIO22
LCD_BL   GPIO23
```

Установка библиотеки:

```text
Arduino IDE → Инструменты → Управление библиотеками
→ Arduino_GFX_Library
```

Если изображение перевёрнуто, измени параметр:

```cpp
0
```

на:

```cpp
1
```

или:

```cpp
2
```

или:

```cpp
3
```