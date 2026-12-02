#include <Arduino.h>
#include "graphics.h"
#include "magicNum.h"


// 
Graphics::Graphics(void)
{
  this->ch = Chars();

  // ST7789 используется и для данного дисплея JD9853
  this->gfx = new Arduino_ST7789(
    new Arduino_ESP32SPI(LCD_DC, LCD_CS, LCD_SCLK, LCD_MOSI),
    LCD_RST,
    3,
    false,
    DISPLAY_HEIGHT,
    DISPLAY_WIDTH,
    34, 0, 34,0);
}

// 
void 
Graphics::init(void)
{
  pinMode(LCD_BL, OUTPUT);
  digitalWrite(LCD_BL, HIGH);

  this->gfx->begin();
  this->gfx->fillScreen(RGB565_BLACK);
}

// 
unsigned int  
Graphics::setColorBackground(unsigned int color)
{
  unsigned int tmp      = this->colorBackground;
  this->colorBackground = color;
  return tmp;
}

// 
void 
Graphics::drawPixel(Glyph_uint8 frame8, Glyph_uint16 frame16, 
  short offsetX, short offsetY, int color, bool clear)
{
  bool f8  = !frame8.empty();
  bool f16 = !frame16.empty();

  if (!f8 && !f16) return;
  
  short x, y;

  if (clear)
    this->fillScreen(this->colorBackground);

  for (y = 0; y < (f8?frame8.size():frame16.size()); y++)
  {
    std::vector<unsigned char>  line8;
    std::vector<unsigned short> line16;
    
    if (f8)  line8  = frame8[y];
    if (f16) line16 = frame16[y];

    for (x = 0; x < (f8?line8.size():line16.size()); x++)
    {
      unsigned int color = this->colorBackground;

      if ((f8?line8[x]:line16[x]) != 1)
        color = (color == V_NULL ? (f8?line8[x]:line16[x]) : color);

      this->gfx->drawPixel(
        x + (DISPLAY_WIDTH - offsetX), 
        y + offsetY, 
        color);
    }
  }
}

// 
void 
Graphics::drawRect(Glyph_uint8 frame8, Glyph_uint16 frame16, 
  short scale, short offsetX, short offsetY, int color, bool clear)
{
  bool f8  = !frame8.empty();
  bool f16 = !frame16.empty();

  if (!f8 && !f16) return;

  short x, y;

  if (clear)
    this->fillScreen(this->colorBackground);

  for (y = 0; y < (f8?frame8.size():frame16.size()); y++)
  {
    std::vector<unsigned char>  line8;
    std::vector<unsigned short> line16;

    if (f8)  line8  = frame8[y];
    if (f16) line16 = frame16[y];

    for (x = 0; x < (f8?line8.size():line16.size()); x++)
    {
      unsigned int colorCh = this->colorBackground;

      if ((f8?line8[x]:line16[x]) != 1)
        colorCh = (color == V_NULL ? (f8?line8[x]:line16[x]) : color);

      this->fillRect(
        x * scale + (DISPLAY_WIDTH - offsetX), 
        y * scale + offsetY, 
        scale, scale, colorCh);
    }
  }
}

// 
void 
Graphics::fillRect(short x, short y, short w, short h, unsigned int color)
{
  this->gfx->fillRect(x, y, w, h, color);
}

// 
void 
Graphics::drawLine(short x0, short y0, short x1, short y1, unsigned int color)
{
  this->gfx->drawLine(x0, y0, x1, y1, color);
}

// 
void 
Graphics::fillScreen(unsigned int color)
{
  this->setColorBackground(color);
  this->gfx->fillScreen(color);
}

// 
void 
Graphics::setCursor(unsigned short x, unsigned short y)
{
  this->gfx->setCursor(x, y);
}

// 
unsigned short 
Graphics::getCursorX(void)
{
  return this->gfx->getCursorX();
}

// 
unsigned short 
Graphics::getCursorY(void)
{
  return this->gfx->getCursorY();
}

// 
void 
Graphics::setTextColor(unsigned int color)
{
  this->gfx->setTextColor(color);
}

// 
void 
Graphics::setTextSize(unsigned short sz)
{
  this->gfx->setTextSize(sz);
}

// 
void 
Graphics::setRotation(unsigned short r)
{
  this->gfx->setRotation(r);
}

// 
void 
Graphics::print(
  String s, short scale, 
  short x, short y, 
  std::vector<std::vector<int>> colors, 
  short space, short lineHeight)
{
  short i, _x, offsetX, offsetY, clr;

  for (
    i = _x = offsetX = offsetY = clr = 0;
    i < s.length(); 
    ++i, clr=(clr>=colors.size()?0:clr))
  {
    short code1 = (short) s[i];
    short code2 = -1;

    std::vector<int> rgb = colors[clr++];

    if (code1 == 10)
    {
      offsetX  = _x = 0;
      offsetY += this->chH + lineHeight;
      continue;
    }
    else if (code1 == 32)
    {
      _x++;
      offsetX += this->chW;
      continue;
    }
    
    if (code1 > 127)
      code2 = (short) s[++i];

    Glyph_uint8 gl = this->ch.getChar(code1, code2);
    offsetX       += gl[0].size() * (_x>0?1:0) + (_x>0?space * scale:0);

    _x++;

    this->drawRect(
      gl, {}, scale, 
      x + offsetX * scale, 
      y + offsetY * scale, 
      RGB565(rgb[0], rgb[1], rgb[2]), false);
  }
}

// 
void 
Graphics::displayOn(void)
{
  this->gfx->displayOn();
}

// 
void 
Graphics::displayOff()
{
  this->gfx->displayOff();
}

// 
void 
Graphics::createButton(
    PRM_GUIButtom_Text text, 
    PRM_GUIButtom_Rect rect, 
    unsigned int color)
{
  this->setColorBackground(color);
  this->fillRect(DISPLAY_WIDTH - rect.x, rect.y, rect.w, rect.h, color);
  this->print(text.str, text.scale, text.x, text.y, text.color, 
    text.space, text.lineHeight);
}
