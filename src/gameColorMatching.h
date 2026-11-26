#ifndef _GAME_COLOR_MATCHING_H
#define _GAME_COLOR_MATCHING_H

/*
 =
 = Данный класс отвечает за игру "Сопоставление цвета"
 =
*/

#include <vector>
#include "magicNum.h"
#include "graphics.h"
#include "eventTouch.h"
#include "t_TouchData.h"

class GameColorMatching
{
  private: char WIN_SCREENSAVER       = 0;
  private: char WIN_BANNER_MANUAL     = 1;
  private: char WIN_MANUAL            = 2;
  private: char WIN_SCREENSAVER_COUNT = 3;
  private: char WIN_INSTRUCTION       = 4;
  private: char WIN_BANNER_EXIT       = 5;

  private: bool gameBegin = false;
  private: bool startGame = false;

  private: char selectedWin = V_NULL;
  private: char selectedBtn = V_NULL;
  private: char minQtBtns   = 0;
  private: char maxQtBtns   = 3;

  private: float _delay         = 3.0f;
  private: float maxDelay       = 1.0f;
  private: float rate           = 0.96;
  private: float startTimeDelay = 0;

  private: int count  = 0;
  private: int record = 0;

  private: Graphics graph;
  private: EventTouch* etouch;
  private: TouchData td;

  private: short nextStep  = 0; // шаги для руководства
  private: short totalStep = 11;

  // Цвета
  private: unsigned int colorBg     = RGB565( 83,  98, 128);  // фон
  private: unsigned int colorGreen  = RGB565(  0, 215,   0);  // зеленый
  private: unsigned int colorRed    = RGB565(235,   0,   0);  // красный
  private: unsigned int colorOrange = RGB565(245, 220,   0);  // ораньжевый

  // ID кнопок
  private: String BTN_LEFT  = "gameColorMatching__btn_left";
  private: String BTN_MID   = "gameColorMatching__btn_mid";
  private: String BTN_RIGHT = "gameColorMatching__btn_right";
  private: String BTN_PLAY  = "gameColorMatching__btn_play";
  private: String BTN_YES   = "gameColorMatching__btn_yes";
  private: String BTN_NO    = "gameColorMatching__btn_no";
  private: String BTN_PREV  = "gameColorMatching__btn_prev";
  private: String BTN_NEXT  = "gameColorMatching__btn_next";
  private: String BTN_EXIT  = "gameColorMatching__btn_exit";


  /* ... */
  public: GameColorMatching(Graphics& graph, EventTouch& etouch);

  /* /// */
  public: void reset(void);

  /* /// */
  public: void view(TouchData td);

  /* /// */
  private: void updateCount(bool b=false, bool bUI=false);

  /* /// */
  private: void updateGame(short n=V_NULL);

  /* /// */
  private: std::vector<std::vector<short>> getColors(void);

  /* /// */
  private: void winScreensaver(bool leaving=false);

  /* /// */
  private: void winScreensaverCount(bool leaving=false);

  /* /// */
  private: void winBannerManual(bool leaving=false);

  /* /// */
  private: void winManual(bool leaving=false);

  /* /// */
  private: void winInstruction(bool leaving=false);

  /* /// */
  private: void winBannerExit(bool leaving=false);
};

#endif