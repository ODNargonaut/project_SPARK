Да. Запишите данные как JSON-текст и разберите его через `deserializeJson()`:

```cpp
#include <ArduinoJson.h>

char json[] = "json(
{
  \"frames\": [
    [
      [0, 0, 0, 8452],
      [0, 8452, 65434, 8452]
    ]
  ]
}
)json";

JsonDocument scr;
DeserializationError error = deserializeJson(scr, json);

if (error) {
  Serial.println(error.c_str());
} else {
  serializeJson(scr, file);
}
```

В JSON шестнадцатеричная запись вроде `0x2104` недопустима. Запишите значения десятичными числами (`0x2104` → `8452`, `0xFF9A` → `65434`) либо строками (`"0x2104"`), если они должны остаться текстом. Если нужны именно числовые значения, используйте десятичную запись.
