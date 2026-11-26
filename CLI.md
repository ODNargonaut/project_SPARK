Если использовать флаг --log-level info (или --log), утилита будет в реальном времени коротко писать, какой именно этап она выполняет прямо сейчас.

1. Проверка на ошибки (Только компиляция без прошивки)

```bash
arduino-cli compile --log-level info --fqbn espressif:esp32:esp32c6:UploadSpeed=115200,CDCOnBoot=cdc,FlashSize=8M,PartitionScheme=huge_app ~/Arduino/spark
```

2. Полный цикл: Компиляция + Загрузка на плату

```bash
arduino-cli compile --log-level info --fqbn espressif:esp32:esp32c6:UploadSpeed=115200,CDCOnBoot=cdc,FlashSize=8M,PartitionScheme=huge_app -p /dev/ttyACM0 --upload ~/Arduino/spark
```

3. Открытие Serial-монитора (Просмотр логов)

```bash
arduino-cli monitor -p /dev/ttyACM0 --config baudrate=115200
```
