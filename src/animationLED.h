#ifndef _ANIMATION_LED_H
#define _ANIMATION_LED_H

/*
 =
 = Данный класс отвечает за анимацию свотодиода
 =
*/

#include <Arduino.h>

class AnimationLED
{
  // Ключи на карте переменных startTime
  private: String STT_START_TIME_LED    = "animationLED_startTimeLED";
  private: String STT_START_TIME_I_LED  = "animationLED_startTimeILED";

  private: float startTimeLED  = 0;    // время начала для светодиода
  private: float startTimeILED = 0;    // время начала итераций для светодиода

  private: short countRGBLED    = 0;   // счетчик цветов
  private: short countFadesLED  = 0;   // счетчик затуханий светодиода
  private: short countLightsLED = 0;   // счетчик загораний светодиода
  private: short countPause     = 0;   // счетчик пауз
  private: float countK         = 100; // счетчик коэффициента

  private: bool bLED = true;  // когда загорелся/потух светодиод


  /* ... */
  public: AnimationLED(void);

  /* /// */
  public: void reset(void);

  /* /// */
  public: void animationLED(
    float ci=0, bool bState=false, 
    std::vector<std::vector<float>> rgb={{0.0f,0.0f,0.0f}},
    std::vector<std::vector<float>> listPause={{0.0f,0.0f}}, 
    float pause=0.0f, short step=1);

  /* /// */
  public: bool checkCountLED(void);
};

#endif