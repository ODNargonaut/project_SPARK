#ifndef _GRAPHICS_H
#define _GRAPHICS_H

/*
 =
 = Данный класс отвечает за всю графику на дисплее
 =
*/

#include <vector>
#include <Arduino_GFX_Library.h>
#include <ArduinoJson.h>
#include "chars.h"
#include "t_Glyph.h"

class Graphics
{
  private: 
    Arduino_GFX *gfx;
    Chars ch;

    // Расположение выводов платы
    int8_t LCD_SCLK = 1;
    int8_t LCD_MOSI = 2;
    int8_t LCD_CS   = 14;
    int8_t LCD_DC   = 15;
    int8_t LCD_RST  = 22;
    int8_t LCD_BL   = 23;

  private: JsonArray oldFrame; 
  private: bool saveOldFrame = true;

  private: short chW = 5;  // ширина символа
  private: short chH = 9;  // высота символа

  private: unsigned int colorBackground = 0;

  private: struct PRM_GUIButtom_Text
  {
    String str="";
    short scale=1;
    short x=0;
    short y=0;
    std::vector<std::vector<int>> color={{0,0,0}};
    short space=1;
    short lineHeight=0;
  };

  private: struct PRM_GUIButtom_Rect
  {
    short x=0;
    short y=0;
    short w=0;
    short h=0;
  };


  /* ... */
  public: Graphics(void);

  /* /// */
  public: void init(void);

  /* /// */
  public: unsigned int setColorBackground(unsigned int color=0);

  /* /// */
  public: int getColor(char *name);

  /* /// */
  public: bool getValSaveOldFrame(void) { return saveOldFrame; }

  /* /// */
  public: void enableSaveOldFrame(void) { saveOldFrame = true; }

  /* /// */
  public: void disableSaveOldFrame(void) { saveOldFrame = false; }

  /* /// */
  public: void drawPixel(JsonArray frame, 
    short offsetX=0, short offsetY=0, 
    int color=V_NULL, bool clear=true);

  /* /// */
  public: void drawRect(JsonArray frame, 
    short scale=1, short offsetX=0, short offsetY=0, 
    int color=V_NULL, bool clear=true);

  /* /// */
  public: void drawRect2(Glyph frame, 
    short scale=1, short offsetX=0, short offsetY=0, 
    int color=V_NULL, bool clear=true);

  /* /// */
  public: void fillRect(
    short x=0, short y=0, short w=0, short h=0, unsigned int color=0);

  /* /// */
  public: void drawLine(
    short x0, short y0, short x1, short y1, unsigned int color=0);

  /* /// */
  public: void fillScreen(unsigned int color=0);

  /* /// */
  public: void setCursor(unsigned short x, unsigned short y);

  /* /// */
  public: unsigned short getCursorX(void);
  public: unsigned short getCursorY(void);

  /* /// */
  public: void setTextColor(unsigned int color);
  public: void setTextSize(unsigned short sz);

  /* /// */
  public: void setRotation(unsigned short r);

  /* /// */
  public: void print(
    String s, short scale=1, 
    short x=0, short y=0, 
    std::vector<std::vector<int>> color={{0,0,0}}, 
    short space=1, short lineHeight=0);

  /* /// */
  public: void displayOn(void);

  /* /// */
  public: void displayOff(void);

  /* /// */
  public: void createButton(
    PRM_GUIButtom_Text text, 
    PRM_GUIButtom_Rect rect, 
    unsigned int color=0);
};

#endif
