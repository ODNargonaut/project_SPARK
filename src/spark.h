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
  "glyphs":
  [
    {
      "rows": 0,
      "cols": 0,
      "file": "test.bin"
    }
  ]
})json"

test.bin:
std::vector<Glyph_uint8> arr = 
{
  {
    {'1',' ','1',' ','1', ...},
    {'1',' ','1',' ','1', ...},
    {'1',' ','1',' ','1', ...},
    ... 
  }
};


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
  private: char T_SPRITE_MOVES_EARS            = 8;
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
#if SERIAL_DEBUG
  private: String STT_LOADING_TIME      = "spark_loadingTime";
#endif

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

#if SERIAL_DEBUG
  private: float loadingTime = 0;
#endif

  private: char typeSprites = -1;
  private: std::vector<Glyph_uint16> sprites = {};

  private: Graphics graph;
  private: EventTouch* etouch;
  private: AnimationLED animLED;

  private: String dirImg = "/spark/";

  // пути к кадрам
  private: String fileStaticHead          = "StaticHead/staticHead.json";
  private: String fileStaticSurprisedHead = "StaticSurprisedHead/staticSurprisedHead.json";
  private: String fileStaticPeeksOut      = "StaticPeeksOut/staticPeeksOut.json";
  private: String fileMovingPaw           = "MovingPaw/movingPaw.json";
  private: String fileBlinking            = "Blinking/blinking.json"; 
  private: String fileLooksAround         = "LooksAround/looksAround.json";
  private: String fileTailIsMoving        = "TailIsMoving/tailIsMoving.json"; 
  private: String fileMovesEars           = "MovesEars/movesEars.json";
  private: String fileFallsSleep          = "FallsSleep/fallsSleep.json";
  private: String fileDozing              = "Dozing/dozing.json";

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
  private: void movement(short nm, float st, std::vector<Glyph_uint16> sprites, 
                         bool up=true, short offsetY=-10, char axis='Y',
                         short minX=0, short maxX=DISPLAY_WIDTH, 
                         short minY=0, short maxY=DISPLAY_HEIGHT);

  /* /// */
  private: void animation(
    short nm, float st, float ci, std::vector<Glyph_uint16> sprites, 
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
  private: std::vector<Glyph_uint16> getFrames(String path, String name);

  /* статическая голова */
  private: std::vector<Glyph_uint16> getImgStaticHead(void);

  /* удивленная статичная голова */
  private: std::vector<Glyph_uint16> getImgStaticSurprisedHead(void);

  /* статический хвост */
  private: std::vector<Glyph_uint16> getImgStaticTail(void);

  /* двигающаяся лапа */
  private: std::vector<Glyph_uint16> getImgMovingPaw(void);

  /* моргает глазами */
  private: std::vector<Glyph_uint16> getImgBlinking(void);

  /* осматривается по сторонам */
  private: std::vector<Glyph_uint16> getImgLooksAround();

  /* хвост шевелится */
  private: std::vector<Glyph_uint16> getImgTailIsMoving(void);

  /* двигает ушами */
  private: std::vector<Glyph_uint16> getImgMovesEars(void);

  /* выглядывает слева/справа */
  private: std::vector<Glyph_uint16> getImgStaticPeeksOut(char lr='R');

  /* засыпает */
  private: std::vector<Glyph_uint16> getImgFallsSleep(void);

  /* спит */
  private: std::vector<Glyph_uint16> getImgDozing(void);
};

#endif
