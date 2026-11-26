#ifndef _SPARK_H
#define _SPARK_H

/*
 =
 = Данный класс отвечает за ИСКРУ 
 =

В каком формате храним кадры для покадровой анимации:
```txt
json(
{
  "type": -1,
  "frames":[]
})json"
```
*/

#include <vector>
#include <ArduinoJson.h>
#include "magicNum.h"
#include "graphics.h"
#include "eventTouch.h"
#include "t_TouchData.h"
#include "animationLED.h"

class Spark
{
  /* Состояния ИСКРЫ */
  private: char STATE_SPARK_NONE           = 0;  // не известно
  private: char STATE_SPARK_POWER_ON       = 1;  // включение
  private: char STATE_SPARK_EXPECTATION    = 2;  // ожидание
  private: char STATE_SPARK_REACTION_TOUCH = 3;  // реакция на касание
  private: char STATE_SPARK_SURPRISED      = 4;  // удивленная морда
  private: char STATE_SPARK_GAME_OFFER     = 5;  // предложение игры
  private: char STATE_SPARK_DOZING         = 6;  // дремота

  // типы спрайтов
  private: char T_SPRITE_STATIC_HEAD           = 1;
  private: char T_SPRITE_STATIC_SURPRISED_HEAD = 2;
  private: char T_SPRITE_STATIC_PEEKS_OUT      = 3;
  private: char T_SPRITE_MOVING_PAW            = 4;
  private: char T_SPRITE_BLINKING              = 5;
  private: char T_SPRITE_LOOKS_AROUND          = 6;
  private: char T_SPRITE_TAIL_IS_MOVING        = 7;
  private: char T_SPRITE_CHANGE_POSE           = 8;
  private: char T_SPRITE_STATIC_TAIL           = 9;
  private: char T_SPRITE_FALLS_SLEEP           = 10;
  private: char T_SPRITE_DOZING                = 11;

  // Ключи на карте переменных startTime
  private: String STT_STATE_CHANGE_TIME = "spark_stateChangeTime";
  private: String STT_START_TIME        = "spark_startTime";
  private: String STT_START_TIME_ANIM   = "spark_startTimeAnim";
  private: String STT_START_TIME_MOVE   = "spark_startTimeMove";
  private: String STT_START_TIME_PAUSE  = "spark_startTimePause";
  private: String STT_START_TIME_DOZING = "spark_startTimeDozing";
  private: String STT_START_TIME_I      = "spark_startTimeI";
  private: String STT_TIME_MARK         = "spark_timeMark";

  private: char state = V_NULL;

  private: float stateChangeTime = 0;   // когда нужно поменять состояние
  private: float startTime       = 0;   // когда поменять момент в состояния
  private: float startTimeAnim   = 0;   // когда поменять момент в состоянии 
  private: float startTimeMove   = 0;   // когда поменять момент в состоянии 
  private: float startTimePause  = 0;   // когда поменять момент в состоянии
  private: float startTimeDozing = 0;   // время сна 
  private: float startTimeI      = 0;   // время начала итераций для кадров в моменте
  private: short countMoments    = 0;   // счетчик моментов
  private: short countFrames     = 0;   // счетчик кадров
  private: short countQuickTaps  = 0;   // счетчик быстрых нажатий

  private: short posX = 0;
  private: short posY = 0;
  private: short byDefPosX = 260;
  private: short byDefPosY = DISPLAY_HEIGHT;

  private: short randomAction = V_NULL;
  private: short randomPause  = 0;

  private: short targetY = V_NULL;

  private: float timeMark = 0;
  
  private: short pauseMoments = 15;

  private: JsonDocument sprites    = {};
  private: JsonDocument bufSprites = {};

  private: Graphics graph;
  private: EventTouch* etouch;
  private: AnimationLED animLED;

  private: String dirImg = "/spark/";

  // пути к кадрам
  private: String fileStaticHead          = "staticHead.json";
  private: String fileStaticSurprisedHead = "staticSurprisedHead.json";
  private: String fileStaticPeeksOut      = "staticPeeksOut.json";
  private: String fileMovingPaw           = "movingPaw.json";
  private: String fileBlinking            = "blinking.json"; 
  private: String fileLooksAround         = "looksAround.json";
  private: String fileTailIsMoving        = "tailIsMoving.json"; 
  private: String fileChangePose          = "changePose.json";
  private: String fileFallsSleep          = "fallsSleep.json";
  private: String fileDozing              = "dozing.json";

  // ID кнопок
  private: String BTN_REACTION_TOUCH = "spark__btn_reaction_touch";


  /* ... */
  public: Spark(Graphics& graph, EventTouch& etouch);

  /* /// */
  public: void reset(void);

  /* /// */
  public: void view(TouchData td);

  /* /// */
  private: void statePowerOn(void);

  /* /// */
  private: void stateExpectation(void);

  /* /// */
  private: void stateReactionTouch(TouchData td);

  /* /// */
  private: void stateSurprised(void);

  /* /// */
  private: void stateGameOffer(void);

  /* /// */
  private: void stateDozing(TouchData td);

  /* /// */
  private: void resetTimersAMPI(void);

  /* /// */
  private: void resetCountsForLED(void);

  /* /// */
  private: void updateTimePauseMoments(void);

  /* /// */
  private: void updateTimeChangeState(short n=2);

  /* /// */
  private: void updateTimeDozing(short n=5);

  /* /// */
  private: void pause(short nm, float st);

  /* /// */
  private: void movement(short nm, float st, JsonDocument sprites, 
                         bool up=true, short offsetY=-10, char axis='Y',
                         short minX=0, short maxX=DISPLAY_WIDTH, 
                         short minY=0, short maxY=DISPLAY_HEIGHT);

  /* /// */
  private: void animation(short nm, float st, float ci, JsonDocument sprites, 
                          bool clearCountFrames=true, short i=1, short scale=3);

  /* /// */
  private: void animationLED(
    short ci=0, bool bState=false, 
    std::vector<std::vector<float>> rgb={{0.0f,0.0f,0.0f}},
    std::vector<std::vector<float>> listPause={{0.0f,0.0f}}, 
    float pause=0.0f, short step=1);

  /* /// */
  private: bool checkCountLED(void);

  /* /// */
  private: JsonDocument getJSON(String path, String name);

  /* статическая голова */
  private: JsonDocument getImgStaticHead(void);

  /* удивленная статичная голова */
  private: JsonDocument getImgStaticSurprisedHead(void);

  /* статический хвост */
  private: JsonDocument getImgStaticTail(void);

  /* двигающаяся лапа */
  private: JsonDocument getImgMovingPaw(void);

  /* моргает глазами */
  private: JsonDocument getImgBlinking(void);

  /* осматривается по сторонам */
  private: JsonDocument getImgLooksAround(short ch=1);

  /* хвост шевелится */
  private: JsonDocument getImgTailIsMoving(void);

  /* смена позы - например двигает ушами */
  private: JsonDocument getImgChangePose(void);

  /* выглядывает слева/справа */
  private: JsonDocument getImgStaticPeeksOut(char lr='R');

  /* засыпает */
  private: JsonDocument getImgFallsSleep(void);

  /* спит */
  private: JsonDocument getImgDozing(void);
};

#endif
