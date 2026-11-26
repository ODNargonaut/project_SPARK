#include "gameColorMatching.h"
#include "justFunctions.h"
#include "globals.h"


static std::vector<std::vector<short>> palette 
{
  { 16,  40, 152}, {136, 208,   0}, {168,  16, 112}, {184,  44,  16}, { 16, 148, 192},
  {192,  24, 224}, { 32,   8, 136}, {128,   8,  40}, {192, 116,   0}, {160,   4, 184},
  {192,  12,  40}, {224,   8, 232}, {  0,  64, 120}, { 80, 124,   8}, { 96, 152,  16},
  {184, 244,  16}, {  0,  20, 136}, { 72,  16, 168}, {192,   8,  16}, { 24,   4, 224},
  {104, 244,  16}, {200,  16, 152}, {  0, 176,  64}, { 88, 192,  16}, { 24, 252, 112},
  {  8, 112, 120}, {224, 152,   8}, { 16, 168,  96}, {248,  12,  16}, {216,  24, 184},
  { 16,   8, 152}, { 16,  40, 176}, {  0, 236, 168}, { 64, 140,   8}, {152,   0,  80},
  {128,  12, 224}, { 16, 132, 160}, {232,  28,   0}, {120,   8, 120}, {120,   0,  88},
  { 24, 220, 200}, {112,  16, 176}, { 16, 172, 232}, { 16, 188, 104}, { 64,  12, 152},
  {176,   4,   8}, {  0, 144,   8}, {144, 200,  16}, {144, 232,   0}, {208, 100,  16},
  {  8, 132, 224}, {104,  12, 128}, { 96,   8, 248}, {160, 100,   8}, {  8, 152, 104},
  { 88, 176,   0}, {136,   0,  56}, { 16, 168, 152}, {248, 100,  16}, {  0, 252, 136},
  {  0,  92, 136}, { 40, 196,   0}, {120, 116,   0}, {184, 208,   8}, {144, 240,  24},
  {104, 200,   8}, {208,  20,  96}, { 56, 220,  16}, {248, 120,  16}, {144,  16,  16},
  { 96, 236,   0}, {136,   8,  96}, {200,   4, 200}, {112,   4,   8}, {184,  16, 208},
  {  8, 112,  64}, { 96,   4, 144}, {232,  36,  24}, {232,  12, 136}, { 32, 224,   0},
  {144,   0, 120}, {120, 224,  24}, {232, 216,   0}, {232,   4,  32}, {160,  28,   0},
  {232,   4,  96}, {120, 176,   0}, { 24, 144,   0}, { 16,  52, 248}, {248,  24,  64},
  { 80,  16, 200}, {  8, 180, 192}, { 56, 112,   0}, {160,  68,   0}, { 40, 172,   8},
  {  8, 132,  56}, {  0, 208, 104}, {  8, 204, 120}, {  0, 224, 184}, {184, 184,  16},
  { 16,  60, 224}, {120, 148,  16}, {  0, 124, 104}, {  0, 140,  72}, { 24,  36, 216},
  {232,  84,  16}, {  0, 208, 152}, {216,   8, 144}, {120,  12, 200}, {208, 176,  16},
  {  8, 108, 144}, { 16, 164,  56}, {128,   4, 248}, {  8,  64, 144}, { 16, 200, 160},
  {128,  24,   0}, { 16, 168, 128}, {160, 220,  16}, {  0, 228,  64}, {  0,  24, 200},
  { 72,   0, 136}, {208,  44,  16}, {208,  16,  64}, { 24, 116, 248}, {  8, 160,  40},
  {224,   8,  56}, { 64,  12, 216}, {  8, 136, 176}, { 96,  20, 232}, { 24, 232,  80},
  {208, 224,  16}, {  0, 212,   8}, {176,  96,   0}, {104, 156,   0}, {  8, 100, 184},
  {  0, 160,  88}, {128,  96,   8}, { 64, 192,   0}, { 64,  24, 232}, {176,  56,   0},
  {200, 144,   0}, {144,  16, 184}, {  8,  88, 248}, {200,   4,  88}, {  0,   4, 168},
  {128,  12, 136}, { 72, 208,  16}, { 32,   0, 184}, {232, 128,   0}, {  0, 140, 248},
  {  8,   8, 120}, {192,  16, 104}, { 16, 208,  32}, {  8, 168,   0}, { 24, 180, 248},
  {128,   8,  72}, { 16, 220, 232}, {184,  16, 240}, {  0, 144, 152}, { 56, 252,   8},
  { 16, 188, 176}, {  8, 188,  16}, {152,  24, 216}, { 40,   4, 168}, {  0,   8, 248},
  {  0, 108, 232}, {248, 232,  16}, {232,   4, 208}, { 16, 216,  72}, { 16, 188,  56},
  {200,  96,   0}, { 24,  16, 176}, { 16, 232, 136}, {144, 180,   8}, { 16,   4, 200},
  {248, 200,   8}, {  0, 188, 224}, {136,   4, 160}, {  0, 116,  24}, {  8, 164, 208},
  {192,  28,   0}, {  0, 116,  48}, { 16, 248,  64}, {  0, 120, 160}, { 24, 144, 216},
  { 24, 240,  24}, {128,   0, 184}, {120,  60,   0}, { 40,   4, 200}, {  8, 128,  88},
  {  8,  80, 160}, {208, 156,  16}, {104,   0, 216}, {160,   8,  32}, { 16, 116, 200},
  {  0, 192,  40}, {208,   4, 248}, { 24, 116,   8}, { 80,   4, 120}, {200,  76,  16},
  {  8, 152, 136}, { 32, 220,  24}, {  0, 224, 224}, {192,  16, 184}, {144,  16, 240},
  {184,   8, 160}, {152, 148,   8}, {168,  12,  64}, {152,   4, 208}, {  8, 140,  32},
  {216,  24, 208}, { 96,  12, 184}, { 24, 180,   0}, {248,  16, 240}, {120, 236,   8},
  { 48, 132,   0}, {144,  52,   8}, {120,  16, 152}, { 32,   8, 112}, { 24, 240, 184},
  {104, 172,  16}, { 16,  64, 168}, { 24,  28, 248}, {184,  80,   8}, {  8, 252, 208},
  {224,  68,   8}, {168, 180,   0}, { 48,   8, 224}, { 40, 140,  16}, {104,   0, 160},
  {240, 180,  16}, {  8,  88, 208}, { 24, 236,  48}, {  0,  44, 120}, {176, 132,   0},
  {128, 136,   0}, {176,   4, 128}, {160,  56,  16}, {168, 156,   0}, {152,   0, 232},
  {240,  16, 112}, {  8, 196, 240}, {240, 252,   0}, {  8, 244,  96}, {248,  20,  40},
  {224, 240,   0}, {  0, 208, 208}, { 48, 240,  24}, {  8,  76, 192}, { 56,  20, 192},
  {  8, 128, 144}, {120,  40,   8}, {  8, 208,  56}, {192, 128,  16}, { 24, 208,   8},
  {  0, 244, 240}, { 24, 252, 248}, {240,  52,   0}, {152,  12, 168}, {208,  20,  24},
  {  8,  84, 112}, {168,  12, 232}, {176, 236,   0}, {  0, 248,  16}, {  0, 172,  24},
  {  0,  64, 208}, {  0,  48, 160}, {  0, 232,   0}, { 16, 192,  80}, {120, 212,   8},
  {  0, 196,  72}, {248, 160,  16}, {  8,  44, 200}, {  0, 180,  88}, {216, 120,  24},
  { 56, 188,  16}, {144, 120,   8}, { 72, 232,  16}, {184,  20, 136}, { 56, 164,   0},
  {  0, 164, 120}, {216, 180,   0}, { 24, 172, 200}, {184,   0, 112}, {  8, 184, 136},
  { 16, 152, 248}, {152, 196,   0}, {  0,  96, 168}, {168,   8,  88}, {128,   0,   0},
  {  0, 232,  32}, { 72,   0, 232}, {160,   0, 136}, {248,   4,  80}, {  0,  28, 176},
  {208,   8, 168}, {232, 228,  24}, { 24, 244, 224}, {224,   0,  16}, {112,   0, 240},
  {168,   8, 200}, {232,  24,  96}, {  0, 168, 168}, {168, 144,  16}, {160,   0, 104},
  {168,   0,  48}, {208,  60,   0}, { 16, 212, 176}, { 48,  12, 128}, {208,   4, 112},
  {136,  80,   0}, {  0, 152,  56}, { 24,   4, 248}, { 16, 148,  80}, { 16, 196, 208},
  {128, 192,   8}, {  0, 232, 112}, {104, 136,   0}, {232,   4, 184}, {  0,  68, 232},
  {160, 184,  16}, { 16, 244,   0}, { 24, 208, 128}, {248,   0, 224}, {  8, 132, 120},
  {  0,   8, 224}, {176, 164,  16}, { 24,  88, 224}, {176, 112,  16}, { 96,   8, 112},
  {  8, 112, 216}, {192,   0, 232}, {200, 212,   0}, { 72, 172,  16}, {232,   4,   0},
  { 24,  76, 240}, {112,  84,   0}, {184,  16,  80}, {224,  24, 152}, {  0,   0, 136},
  { 16, 252,  40}, {240,  80,   0}, {248, 140,  16}, { 88, 216,   8}, {112,   4,  64},
  { 16, 216,  96}, {208,   0,  40}, {  8,  32, 240}, {240,  24, 168}, {120,   0,  24},
  {152,  16,  56}, {  0, 168, 224}, {192,   0,  64}, { 80, 252,  16}, { 72, 248,   0},
  {224, 108,   8}, {216, 208,   8}, { 16,  84, 144}, { 16, 152,  16}, {208,  16, 128},
  {160,  16, 152}, {192, 212,  24}, {224,   8,  80}, { 80,  16, 240}, {120,  24, 248},
  { 64, 212,   0}, {  0, 120, 192}, { 24,  68, 208}, {136,  68,  16}, { 56,   0, 248},
  {248,  24, 128}, {232, 196,   0}, {152, 252,   8}, {128,  20, 168}, {192, 168,   8},
  {  0, 248,  48}, { 56,   4, 112}, {248,  32,  16}, { 80,   0, 184}, {104,  24, 216},
  {  8,   0, 184}, {216,  72,  24}, {176,  24,   8}, {152,   0,   8}, {248,  16, 152},
  { 16, 248, 152}, {176,  20,  32}, {240, 104,   0}, {224, 184,  24}, {128, 172,  16},
  {232, 148,  24}, {  8, 128,   0}, { 16, 160, 176}, {240,   0, 168}, {  0, 196, 184},
  { 80, 156,   8}, {136,  16, 208}, { 40,  16, 152}, {176,  12, 176}, {208,  20, 232},
  {248,  20, 208}, {224,  20, 248}, { 24, 200, 248}, { 16, 184,  32}, {208,   0, 216},
  {168, 216,   0}, {224, 252,  16}, {  8,  28, 112}, {  0,  40, 224}, { 24, 128, 232},
  {  0, 236, 200}, {208, 124,   8}, { 88,  12, 160}, {208, 196,  24}, { 64,   0, 200},
  {248,  80,  24}, {224,   4, 160}, {192,   0, 144}, {  0, 220, 248}, {224,   0, 120},
  { 16,  84, 176}, {  0, 180, 248}, { 16, 104, 160}, {248,   0,  48}, {248,  56,  16},
  {  0, 228,  88}, {136, 220,  16}, { 96, 116,   0}, { 32,  20, 208}, {  0, 252, 112},
  {168, 236,  24}, {128, 156,   0}, {184,  16,  56}, {  8, 252, 184}, { 16, 212, 144},
  {  0, 188, 160}, { 56,   8, 176}, { 32, 188,  16}, { 40,  24, 240}, {144,  88,  16},
  {248, 212,  24}, {216,  40,   0}, {200, 244,   0}, { 24,  92, 200}, { 80,  16, 144},
  { 56, 232,   0}, {  0, 136, 208}, {128, 252,   0}, {184, 148,   8}, { 24, 224, 248},
  {208,   4,   8}, {240, 156,   0}, {112,  12, 104}, { 56,  20, 248}, {  8,  56, 184},
  {168,  24, 248}, {232,  60,  24}, {240,  24, 192}, {192, 188,   0}, {  0, 192,   0},
  {104, 220,  16}, {168,  84,  16}, {  0, 252,  80}, {  0, 120, 248}, {240,   0, 248},
  {200, 248,  24}, { 48,   0, 144}, {  0, 212,  40}, { 24, 228, 112}, {  0, 156, 184},
  {240,  24, 224}, {248,   4, 128}, {192, 228,   8}, {144,   8, 144}, { 88,  12, 216},
  {216,  24,  48}, { 24, 252,  80}, {176,   0, 216}, {  0, 220, 136}, { 16,  28, 192},
  {  0, 184, 112}, { 16, 132,  16}, {  0,  72, 176}, { 16, 224,  16}, {224,  24, 120},
  { 24, 252, 168}, { 40, 244,   0}, {152,  16, 128}, {200,  24, 248}, {168, 204,  24},
  { 16,  40, 128}, { 16, 116, 176}, {152,  36,  16}, { 24, 252, 136}, { 16, 224, 160},
  {120, 252,  24}, {216,   0, 192}, { 88, 236,  24}, {232, 104,  24}, {240, 248,  24},
};

// 
GameColorMatching::GameColorMatching(Graphics& graph, EventTouch& etouch)
{
  this->graph  = graph;
  this->etouch = &etouch;
  this->record = config["games"]["color_matching"]["record"];

  this->winScreensaver();
  // this->winBannerManual();
  // this->winScreensaverCount();
  // this->nextStep = 0;
  // this->winManual();
}

// 
void 
GameColorMatching::reset(void)
{
  this->etouch->delEvent(this->BTN_LEFT);
  this->etouch->delEvent(this->BTN_MID);
  this->etouch->delEvent(this->BTN_RIGHT);
  this->etouch->delEvent(this->BTN_PLAY);
}

// 
void 
GameColorMatching::view(TouchData td)
{
  this->td = td;

  if (!this->gameBegin && td.type == EVENT_CLICK)
  {
    short dw = DISPLAY_WIDTH;
    short dh = DISPLAY_HEIGHT;
    char sw = this->selectedWin;

         if (sw == this->WIN_SCREENSAVER)       this->winScreensaver(true);
    else if (sw == this->WIN_BANNER_MANUAL)     this->winBannerManual(true);
    else if (sw == this->WIN_MANUAL)            this->winManual(true);
    else if (sw == this->WIN_SCREENSAVER_COUNT) this->winScreensaverCount(true);
    else if (sw == this->WIN_BANNER_EXIT)       this->winBannerExit(true);

    // else if (td.id == this->BTN_EXIT)
    // {
    //   this->graph.setColorBackground(this->colorRed);
    //   this->graph.fillRect(dw-(80+52), dh-37+5, 120, 25, this->colorRed);
    //   this->graph.print("[ ВЫЙТИ ]", 2, 15+10, dh-35+5, {{255,255,255}});
    // }
  }

  else if (this->gameBegin)
  {
    bool bstt = getTime() >= this->startTimeDelay;

    if (this->startGame && td.type == EVENT_CLICK || bstt)
    {
      char n          = V_NULL;
      this->startGame = false;

           if (td.id == this->BTN_LEFT)  n = 0;
      else if (td.id == this->BTN_MID)   n = 1;
      else if (td.id == this->BTN_RIGHT) n = 2;

      if (n >= 0 || bstt)
        this->updateGame(n);
    }
  }
}

// 
void 
GameColorMatching::updateCount(bool b, bool bUI)
{
  if (!bUI)
  {
    this->count += (b?1:-1);
    this->count  = (this->count < 0 ? 0 : this->count);

    if (this->count > this->record)
    {
      config["games"]["color_matching"]["record"] = 
      this->record = this->count;
      fileConf(true);
    }
  }

  String s  = "Счет: " + String(this->count)  + " ";
         s += "("      + String(this->record) + ")";

  unsigned short tmpBg = this->graph.setColorBackground();

  this->graph.fillRect(0, 0, DISPLAY_WIDTH, 25);
  this->graph.print(s, 2, 20, 0, {{255,255,255}});

  this->graph.setColorBackground(tmpBg);
}

// 
void 
GameColorMatching::updateGame(short n)
{
  this->_delay = this->maxDelay + (this->_delay - this->maxDelay) * this->rate;
  /*
  
  Как это почувствует игрок (при ставке)

  - Через 15 ходов (~35 секунд игры): падает до 2.1 сек.
  - Через 35 ходов (~1 минута игры): уже 1.5 сек.
  - Через 70 ходов (~2 минуты игры): 1.1 сек - дальше стабилизируется 1.0 сек.

  */

  short sbtn = this->selectedBtn;
  this->updateCount(n != V_NULL && n == sbtn);

  this->selectedBtn = (char)random(this->minQtBtns, this->maxQtBtns);

  short dw = DISPLAY_WIDTH;
  short w  = dw/3;
  std::vector<std::vector<short>> colors = this->getColors();
  
  for (short i = 0; i < colors.size(); i++)
  {
    this->graph.fillRect(dw-w*(i+1), 0, w, DISPLAY_HEIGHT, 
      RGB565(colors[i][0], colors[i][1], colors[i][2]));
  }

  std::vector<short> color = colors[selectedBtn];
  setColorLED(color[0], color[1], color[2]);

  this->updateCount(false, true);
  this->startTimeDelay = getTime(this->_delay);
  this->startGame      = true;
}

// 
std::vector<std::vector<short>> 
GameColorMatching::getColors(void)
{
  std::vector<std::vector<short>> arr;

  short n1 = V_NULL;
  short n2 = V_NULL;
  short n3 = V_NULL;

  do
  {
    short n = (short)random(0, palette.size());
         if (n1 == V_NULL)                       { n1 = n; arr.push_back(palette[n]); }
    else if (n2 == V_NULL && n != n1)            { n2 = n; arr.push_back(palette[n]); }
    else if (n3 == V_NULL && n != n1 && n != n2) { n3 = n; arr.push_back(palette[n]); }
  }
  while(n1 == V_NULL || n2 == V_NULL || n3 == V_NULL);

  return arr;
}

// 
void 
GameColorMatching::winScreensaver(bool leaving)
{
  this->selectedWin = this->WIN_SCREENSAVER;

  auto displayGUIBtnPlay = [this](unsigned int color)
  {
    this->graph.guiButtom(
      {"[ ИГРАТЬ ]", 3, 70, 90, {{255,255,255}}},
      {DISPLAY_WIDTH-270, 90, 218, 34}, color);
  };

  if (!leaving)
  {
    this->etouch->addEventOn(
      this->BTN_PLAY, EVENT_CLICK, DISPLAY_WIDTH-270, 90, {0,218, 0,34});

    this->graph.fillScreen(this->colorBg);
    this->graph.setColorBackground(this->colorBg);
    this->graph.print("СОПОСТАВЛЕНИЕ ЦВЕТА", 2, 40, 30, {{245,245,245}});

    // displayGUIBtnPlay(this->colorGreen);

    // this->graph.setColorBackground();
    // this->graph.print("(^_^) Соня с днём рождения! (^_^)", 1, 70, 160, {{255,255,255}});
  }
  else
  {
    // if (this->td.id == this->BTN_PLAY)
    // {
    //   displayGUIBtnPlay(this->colorBg);
    //   delay(100);
    //   this->winBannerManual();
    // }
  }
}

// 
void 
GameColorMatching::winScreensaverCount(bool leaving)
{
  this->selectedWin = this->WIN_SCREENSAVER_COUNT;

  short n = 5;
  short w = DISPLAY_WIDTH/3;
  short h = DISPLAY_HEIGHT;

  this->etouch->delEvent(this->BTN_YES);
  this->etouch->delEvent(this->BTN_NO);

  this->graph.fillScreen();
  this->graph.print("СТАРТ ЧЕРЕЗ", 3, 50, 30, {{255,255,255}});
  this->graph.print(String(n), 5, DISPLAY_WIDTH/2+10, 90, {{255,255,255}});

  delay(500);
  for (short i = n; i >= 0; i--)
  {
    this->graph.print(String(i), 5, DISPLAY_WIDTH/2+10, 90, {{255,255,255}});
    delay(1e3);
  }

  this->graph.fillScreen();
  this->graph.print("ИГРА НАЧАЛАСЬ", 3, 30, DISPLAY_HEIGHT/2-30, {{0,255,0}});

  delay(500);
  this->gameBegin = true;
  this->updateGame();

  this->etouch->addEventOn(this->BTN_LEFT,  EVENT_CLICK,  0,   0, {0, w, 0, h});
  this->etouch->addEventOn(this->BTN_MID,   EVENT_CLICK,  w,   0, {0, w, 0, h});
  this->etouch->addEventOn(this->BTN_RIGHT, EVENT_CLICK, w*2, 0,  {0, w, 0, h});
}

// 
void 
GameColorMatching::winBannerManual(bool leaving)
{
  this->selectedWin = this->WIN_BANNER_MANUAL;

  auto displayGUIBtnYes = [this](unsigned int color)
  {
    this->graph.guiButtom({"[ ДА ]", 3, 30, 90, {{255,255,255}}}, 
      {DISPLAY_WIDTH-133, 90, 119, 34}, color);
  };

  auto displayGUIBtnNo = [this](unsigned int color)
  {
    this->graph.guiButtom({"[ НЕТ ]", 3, 175, 90, {{255,255,255}}},
      {18, 90, 143, 34}, color);
  };

  if (!leaving)
  {
    short dw = DISPLAY_WIDTH;

    this->etouch->delEvent(this->BTN_PLAY);

    this->etouch->addEventOn(this->BTN_YES, EVENT_CLICK,     10, 90, {0,119, 0,34});
    this->etouch->addEventOn(this->BTN_NO,  EVENT_CLICK, dw-153, 90, {0,143, 0,34});

    this->graph.fillScreen(this->colorBg);
    this->graph.setColorBackground(this->colorBg);
    this->graph.print("ХОЧЕШЬ ПРОЙТИ ОБУЧЕНИЕ?", 2, 15, 30, {{255,255,255}});

    displayGUIBtnYes(this->colorGreen);
    displayGUIBtnNo(this->colorRed);
  }
  else
  {
    if (this->td.id == this->BTN_YES)
    {
      displayGUIBtnYes(this->colorBg);      
      delay(100);
      this->winManual();
    }

    else if (this->td.id == this->BTN_NO)
    {      
      displayGUIBtnNo(this->colorBg);
      delay(100);
      this->winScreensaverCount();
    }
  }
}

// 
void 
GameColorMatching::winManual(bool leaving)
{
  this->selectedWin = this->WIN_MANUAL;

  short dw = DISPLAY_WIDTH;
  short dh = DISPLAY_HEIGHT;

  auto displayGUIBtn = [this, &dw, &dh](String btn, unsigned int color)
  {

    // if (btn == "next")
    // {
    //   this->graph.guiButtom(
    //     {"[ >> ]", 2, dw-76, dh-30, {{255,255,255}}}, {12, dh-32, 76, 25}, color);
    // }
    // else if (btn == "prev")
    // {
    //   this->graph.guiButtom(
    //     {"[ << ]", 2, 25, dh-30, {{255,255,255}}}, {dw-90, dh-32, 77, 25}, color);
    // }
    // else if (btn == "exit")
    // {
    //   this->graph.guiButtom({"[ ВЫЙТИ ]", 2, 25, dh-30, {{255,255,255}}},
    //     {dw-132, dh-32, 120, 25}, color);
    // }
  };

  // auto displayGUIBtnPrev = [this, &dw, &dh](unsigned int color){
  //   this->graph.guiButtom(
  //     {"[ << ]", 2, 25, dh-30, {{255,255,255}}}, {dw-90, dh-32, 77, 25}, color);
  // };

  // auto displayGUIBtnExit = [this, &dw, &dh](unsigned int color){
  //   this->graph.guiButtom({"[ ВЫЙТИ ]", 2, 25, dh-30, {{255,255,255}}},
  //     {dw-132, dh-32, 120, 25}, color);
  // };

  if (!leaving)
  {
    short pause = 1500;

    this->etouch->delEvent(this->BTN_YES);
    this->etouch->delEvent(this->BTN_NO);
    this->etouch->delEvent(this->BTN_PREV);
    this->etouch->delEvent(this->BTN_NEXT);
    this->etouch->delEvent(this->BTN_EXIT);

    this->graph.fillScreen(this->colorBg);
    this->graph.print(String(this->nextStep+1)+"/"+String(this->totalStep+1), 
      1, dw/2-5 + (this->nextStep==0?20:0), dh-15, {{255,255,255}});

#define ADD_EVENT_BTN_NEXT this->etouch->addEventOn(this->BTN_NEXT, EVENT_CLICK, dw-15-78, dh-37+5, {0,78,0,25});
#define ADD_EVENT_BTN_PREV this->etouch->addEventOn(this->BTN_PREV, EVENT_CLICK,       10, dh-37+5, {0,78,0,25});
#define ADD_EVENT_BTN_EXIT this->etouch->addEventOn(this->BTN_EXIT, EVENT_CLICK,       10, dh-37+5, {0,78,0,25});

    switch(this->nextStep)
    {
      case 0:
      {
        ADD_EVENT_BTN_EXIT
        ADD_EVENT_BTN_NEXT
        this->graph.print(
          "И ТАК, СОНЯ, ЧИТАЙ \nВНИМАТЕЛЬНО: КАК \nИГРАТЬ В ИГРУ.", 2, 25, 30, 
          {{255,255,255}}, 1, 5);
        delay(pause);
        displayGUIBtn("next", this->colorOrange);
        displayGUIBtn("exit", this->colorRed);

        break;
      }

      case 1:
      {
        ADD_EVENT_BTN_NEXT
        ADD_EVENT_BTN_PREV

        this->graph.setColorBackground();
        this->graph.fillRect(0, 0, dw, 25);
        this->graph.print("Счет: 0 (0)", 2, 20, 0, {{255,255,255}});
        this->graph.setColorBackground(this->colorBg);

        this->graph.print(
          "В ВЕРХНЕЙ ЧАСТИ ЭКРАНА\nОТОБРАЖАЕТСЯ ТВОЙ СЧЁТ,\nА В СКОБКАХ - РЕКОРД.\n        ПОНЯТНО?", 
          2, 25, 35, {{255,255,255}}, 1, 5);
        delay(pause);
        displayGUIBtn("next", this->colorOrange);
        displayGUIBtn("prev", this->colorOrange);

        break;
      }

      // case 2:
      // {
      //   ADD_EVENT_BTN_NEXT
      //   ADD_EVENT_BTN_PREV
      //   this->graph.print(
      //     "ТВОЯ ЗАДАЧА - ВЫБРАТЬ\nЦВЕТ, КОТОРЫМ СЕЙЧАС\nСВЕТИТСЯ СВЕТОДИОД.", 
      //     2, 25, 30, {{255,255,255}}, 1, 5);
      //   delay(pause);
      //   this->graph.setColorBackground(this->colorOrange);
      //   this->graph.fillRect(15, dh-37+5, 78, 25, this->colorOrange);
      //   this->graph.print("[ >> ]", 2, dw-80, dh-35+5, {{255,255,255}});

      //   // this->graph.fillRect(dw-(80+10), dh-37+5, 77, 25, this->colorOrange);
      //   this->graph.print("", 2, 15+10, DISPLAY_HEIGHT-35+5);

      //   break;
      // }
    }

#undef ADD_EVENT_BTN_NEXT
#undef ADD_EVENT_BTN_PREV
#undef ADD_EVENT_BTN_EXIT
  }
  
  else
  {
    if (this->td.id == this->BTN_NEXT)
    {
      displayGUIBtn("next", this->colorBg);
      delay(100);
      this->nextStep++;
      this->winManual();
    }
    else if (this->td.id == this->BTN_PREV)
    {
      displayGUIBtn("prev", this->colorBg);
      delay(100);
      this->nextStep--;
      this->winManual();
    }
  }
}

// 
void 
GameColorMatching::winInstruction(bool leaving)
{
  this->selectedWin = this->WIN_INSTRUCTION;
}

// 
void 
GameColorMatching::winBannerExit(bool leaving)
{
  this->selectedWin = this->WIN_BANNER_EXIT;
}
