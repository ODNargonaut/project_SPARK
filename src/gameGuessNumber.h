#ifndef _GAME_GUESS_NUMBER_H
#define _GAME_GUESS_NUMBER_H

/*
 =
 = Данный класс отвечает за игру "Угадай число"
 =
*/

#include <FastIMU.h>
#include "magicNum.h"
#include "graphics.h"
#include "eventTouch.h"
#include "t_TouchData.h"
#include "animationLED.h"

class GameGuessNumber
{
  private: short I2C_SDA     = 18;
  private: short I2C_SCL     = 19;
  private: short IMU_ADDRESS = 0x6B;

  // Порог для реальной тряски (подбирайте в пределах 1.2f - 2.0f)
  private: short SHAKE_THRESHOLD = 1.5f;

  private: short REQUIRED_SHAKES = 3;   // Сколько пиков нужно для срабатывания (2-3)
  private: short SHAKE_WINDOW    = 400; // За какое время (мс) должны пройти эти пики
  private: short PEAK_COOLDOWN   = 50;  // Мин. пауза между отдельными пиками (мс)
  private: short EVENT_INTERVAL  = 500; // Пуза после успешного срабатывания (мс)

  private: float startTime = 0;

  private: bool checkStartTime = false;
  private: bool gameBegin      = false;

  private: unsigned int selectedNum = 0;
  private: unsigned int countLevels = 0;

  private: Graphics graph;
  private: EventTouch* etouch;
  private: AccelData accelData;
  private: AnimationLED animLED;

  private: calData calibration = {0};
  
  private: unsigned long lastShakeTime = 0;
  private: unsigned long lastPeakTime  = 0;
  private: unsigned long firstPeaktime = 0;

  private: int shakeCount = 0;

  // ID кнопок
  private: String BTN_START = "gameGuessNumber__btn_start";


  /* ... */
  public: GameGuessNumber(Graphics& graph, EventTouch& etouch);

  /* /// */
  public: void reset(void);

  /* /// */
  public: void view(TouchData td);

  /* /// */
  private: void updateGame(void);
};

#endif