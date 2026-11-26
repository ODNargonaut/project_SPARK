#ifndef _GAME_CHEMICAL_REACTIONS_H
#define _GAME_CHEMICAL_REACTIONS_H

/*
 =
 = Данный класс отвечает за игру "Химические реакции"
 =
*/

#include <FastIMU.h>
#include "magicNum.h"
#include "graphics.h"
#include "eventTouch.h"
#include "t_TouchData.h"
#include "animationLED.h"

class GameChemicalReactions
{
  private: short I2C_SDA     = 18;
  private: short I2C_SCL     = 19;
  private: short IMU_ADDRESS = 0x6B;

  // Порог для реальной тряски (подбирайте в пределах 1.2f - 2.0f)
  private: short SHAKE_THRESHOLD = 1.5f;

  private: short REQUIRED_SHAKES = 3;   // Сколько пиков нужно для срабатывания (2-3)
  private: short SHAKE_WINDOW    = 400; // За какое время (мс) должны пройти эти пики
  private: short PEAK_COOLDOWN   = 50;  // Мин. пауза между отдельными пиками (мс)
  private: short EVENT_INTERVAL  = 500; // Пауза после успешного срабатывания (мс)

  private: float startTime = 0;

  private: bool checkStartTime = false;
  private: bool gameBegin = false;

  private: Graphics graph;
  private: EventTouch* etouch;
  private: AccelData accelData;
  private: AnimationLED animLED;

  private: short selectedNum = V_NULL;

  private: calData calibration = {0};

  private: unsigned long lastShakeTime = 0;
  private: unsigned long lastPeakTime  = 0;
  private: unsigned long firstPeaktime = 0;

  private: int shakeCount = 0;

  // ID кнопок
  private: String BTN_START = "gameChemicalReactions__btn_start";


  /* ... */
  public: GameChemicalReactions(Graphics& graph, EventTouch& etouch);

  /* /// */
  public: void reset(void);

  /* /// */
  public: void view(TouchData td);

  /* /// */
  private: void updateGame(void);
};

#endif