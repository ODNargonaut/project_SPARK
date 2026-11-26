#include <cmath>
#include <climits>
#include <Wire.h>
#include "gameGuessNumber.h"
#include "justFunctions.h"

static QMI8658 IMU;

// 
GameGuessNumber::GameGuessNumber(Graphics& graph, EventTouch& etouch)
{
  this->graph   = graph;
  this->etouch  = &etouch;
  this->animLED = AnimationLED();

  short w = DISPLAY_WIDTH;
  short h = DISPLAY_HEIGHT;

  this->etouch->addEventOn(this->BTN_START, EVENT_CLICK, 0, 0, {0, w, 0, h});
  this->graph.fillScreen();

  Wire.begin(this->I2C_SDA, this->I2C_SCL);
  Wire.setClock(4e5);

  int err = IMU.init(this->calibration, this->IMU_ADDRESS);
  if (err != 0)
  {
#if SERIAL_DEBUG
     Serial.print("Ошибка инициализации QMI8658: ");
     Serial.println(err);
#endif
  }
  else
  {
#if SERIAL_DEBUG
  Serial.println("QMI8658 успешно инициализирован!");
#endif
  
    // Ставим 8g, чтобы при резкой тряске датчик не упирался в потолок
    IMU.setAccelRange(8);
    IMU.setAccelODR(1e3);
  }
}

// 
void 
GameGuessNumber::reset(void)
{
  this->etouch->delEvent(this->BTN_START);
}

// 
void 
GameGuessNumber::view(TouchData td)
{
  if (!this->gameBegin && td.type == EVENT_CLICK)
  {
    this->startTime      = getTime(2);
    this->checkStartTime = true;

    this->graph.fillScreen();
    this->graph.print("=== ЗАГАДЫВАЮ ЧИСЛО ===", 2, 15, 70, {{255,255,255}});
  }

  if (this->gameBegin)
  {
    IMU.update();
    IMU.getAccel(&this->accelData);

    // Суммарное ускорение.
    // В покое при вертикальной плате будет примерно 1 g.
    float acceleration =
      sqrt(
        this->accelData.accelX * this->accelData.accelX +
        this->accelData.accelY * this->accelData.accelY +
        this->accelData.accelZ * this->accelData.accelZ
      );

    // Убираем постоянное ускорение свободного падения.
    // При тряске величина будет отклоняться от 1 g.
    float shakeValue = fabs(acceleration - 1.0f);

    unsigned long now = millis();

    // Сбрасываем счетчик, если тряска прекратилась и окно премени вышло
    if (this->shakeCount > 0 && 
        (now - this->firstPeaktime > this->SHAKE_WINDOW))
    {
      this->shakeCount = 0;
    }

    // Фиксируем отдельный пик тряски
    if (shakeValue > this->SHAKE_THRESHOLD && 
        (now - this->lastPeakTime > this->PEAK_COOLDOWN))
    {
      if (this->shakeCount == 0)
        this->firstPeaktime = now;

      this->shakeCount++;
      this->lastPeakTime = now;

      // Если выбрали нужное число колебаний подряд - срабатываем!
      if (this->shakeCount >= this->REQUIRED_SHAKES && 
          (now - this->lastShakeTime > this->EVENT_INTERVAL))
      {
        String s = "ЗАГАДАЛ ЧИСЛО:\n" + String(this->selectedNum);
        this->graph.fillScreen();
        this->graph.print(s, 3, 20, 30, {{255,255,255}}, 1, 8);
        this->gameBegin = false;

        this->lastShakeTime = now;
        this->shakeCount    = 0;
      }
    }
  }
  
  if (this->checkStartTime && getTime() > this->startTime)
  {
    this->updateGame();
    this->gameBegin = !(this->checkStartTime = false);
  }
  else if (this->checkStartTime)
    this->animLED.animationLED(0.5, false, {{0,120,255},{0,0,0}});
}

// 
void 
GameGuessNumber::updateGame(void)
{
  int MAX = 99999;
  int n = ++this->countLevels;
  double _min, _max, w;

  do
  {
    // 1. Считываем нижнюю границу (min)
    _min = round(2 + pow(1.15, n) * (1.5 + sin(n * 1.7)));

    // 2. Считываем ширину коридора (width)
    w = round(5 + pow(1.12, n) * (1.3 + cos(n * 2.3)));

    // 3. Считываем верхнюю границу (max)
    _max = _min + w;

    if (_min > MAX || _max > MAX)
      this->countLevels = n = 0; 
  }
  while((_min < 0 || _min > MAX) && w < 0 && _max > MAX);

  unsigned int min = _min;
  unsigned int max = _max;

  this->selectedNum = (unsigned int)random(min, max);

  String s = "УГАДАЙ ЧИСЛО:\n" + String(min) + " до " + String(max);

  this->graph.fillScreen();
  this->graph.print(s, 3, 20, 30, {{255,255,255}}, 1, 8);
}
