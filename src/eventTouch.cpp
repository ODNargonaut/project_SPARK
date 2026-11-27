#include <Arduino.h>
#include <Wire.h>
#include <cstring>
#include "eventTouch.h"
#include "justFunctions.h"
#include "globals.h"

// 
void 
EventTouch::init(void)
{
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(1e5);  // устанавливаем тактовую частоту шины I2C

  mapAllStartTime[this->STT_START_TIME] = 0;

  // this->addEventOn("btn-R", EVENT_CLICK, 0,0, {0, w, 0, DISPLAY_HEIGHT});
  // this->addEventOn("btn-G", EVENT_CLICK, w, 0, {0, w, 0, DISPLAY_HEIGHT});
  // this->addEventOn("btn-B", EVENT_CLICK, w*2, 0, {0, w, 0, DISPLAY_HEIGHT});
  // this->addEventOn("btn-1", EVENT_PRESS, {0, DISPLAY_WIDTH, 0, DISPLAY_HEIGHT}, {4, 4.2});
  // this->addEventOn("btn-2", EVENT_SWIPE_RIGHT, {0, DISPLAY_WIDTH, 0, DISPLAY_HEIGHT}, {0, 2}, DISPLAY_WIDTH, AXIS_X);
}

#if VISIBLE_AREA_EVENT
// 
void 
EventTouch::visibleAreaEvent(Graphics& graph)
{
  this->graph = graph;
}
#endif

// 
TouchData 
EventTouch::getDataTouch(void)
{
  this->readEventTouch();
  return this->defineEvent();
}

// 
void 
EventTouch::readEventTouch(void)
{
  // Выбираем регистр, начиная с которого будут читаться данные
  Wire.beginTransmission(TOUCH_ADDR);
  Wire.write(0x02);

  if (Wire.endTransmission() != 0)
  {
    delay(50);
    return;
  }

  uint8_t data[5];

  // читаем 5 байт данных сенсора
  uint8_t received = Wire.requestFrom(TOUCH_ADDR, (uint8_t)5);

  if (received != 5)
  {
    delay(50);
    return;
  }

  for (uint8_t i = 0; i < 5; i++)
    data[i] = Wire.read();

  // Младшие 4 бита первого байта содержит касание
  uint8_t touch = data[0] & 0x0F;

  if (touch > 0)
    this->currentTouch = EVENT_PRESS;

  else if (touch <= 0 && this->currentTouch == EVENT_PRESS)
    this->prevTouch = this->currentTouch = EVENT_RELEASE; 

  else
    this->currentTouch = V_NULL;

  this->tapTime = getTapTime();

  if (this->currentTouch == EVENT_PRESS)
  {
    this->nextPosY = ((data[1] & 0x0F) << 8) | data[2];
    this->nextPosX = ((data[3] & 0x0F) << 8) | data[4];

    if (this->prevTouch == EVENT_RELEASE)
      this->firstPosX = this->firstPosY = V_NULL;

    if (this->firstPosX == V_NULL) this->firstPosX = this->nextPosX;
    if (this->firstPosY == V_NULL) this->firstPosY = this->nextPosY;

    this->prevTouch = this->currentTouch;
  }
  else if (this->currentTouch == EVENT_RELEASE)
  {
    if (!btnPowerOn)
      btnPowerOff = true;

    if (!btnPowerOff)
      btnPowerOn = true;
  }

  delay(20);
}


// 
float 
EventTouch::getTapTime(void)
{
  float rtime = V_NULL;

  if (this->startTime == V_NULL && this->currentTouch == EVENT_PRESS)
    this->startTime = getTime();

  else if (this->startTime != V_NULL && this->currentTouch == EVENT_RELEASE)
  {
    rtime = (getTime() - updateVarStartTime(this->startTime, 
                                            this->STT_START_TIME));
    this->startTime = V_NULL;
  }

  return rtime;
}


// 
void 
EventTouch::addEventOn(String id, short type, short x, short y, Area a, 
                       TapTime tt, short distance, char axis)
{
  if (id.length() > 0 && type != V_NULL  && 
      a.minX >= 0 && a.maxX <= DISPLAY_WIDTH && 
      a.minY >= 0 && a.maxY <= DISPLAY_HEIGHT)
  {
    EventData ed;

    ed.id          = id;
    ed.type        = type;
    ed.distance    = distance;
    ed.axis        = axis;
    ed.tapTime.min = tt.min;
    ed.tapTime.max = tt.max;
    ed.area.minX   = a.minX + x;
    ed.area.minY   = a.minY + y;
    ed.area.maxX   = a.maxX + x;
    ed.area.maxY   = a.maxY + y;

    this->events[id] = ed;
    this->countEvents++;

#if VISIBLE_AREA_EVENT
    short dw = DISPLAY_WIDTH;
    short n  = 1;

    short x0 = dw - ed.area.minX;
    short y0 = ed.area.minY;
    short x1 = dw - ed.area.maxX;
    short y1 = ed.area.maxY;

    unsigned int color = RGB565_WHITE;

    this->graph.drawLine(x0-n,   y0, x1+n,   y0, color);
    this->graph.drawLine(x0-n,   y0, x0-n,   y1, color);
    this->graph.drawLine(x0-n, y1-n, x1+n, y1-n, color);
    this->graph.drawLine(x1+n, y1-n, x1+n,   y0, color);
#endif
  }
}

// 
void 
EventTouch::delEvent(String id)
{
  if (this->events.count(id))
  {
    this->events.erase(id);
    this->countEvents--;
  }
}


// 
bool 
EventTouch::checkEventOnClick(EventData& ed)
{
  if (this->currentTouch == EVENT_RELEASE && this->tapTime   <= 1.25          && 
      this->firstPosX >= ed.area.minX     && this->firstPosX <= ed.area.maxX  && 
      this->firstPosY >= ed.area.minY     && this->firstPosY <= ed.area.maxY)
  {
    return true;
  }

  return false;
}

// 
bool 
EventTouch::checkEventOnPress(EventData& ed)
{
  float rtime = (getTime() - updateVarStartTime(this->startTime, 
                                                this->STT_START_TIME));

  if (this->currentTouch == EVENT_PRESS                                      && 
                rtime >= ed.tapTime.min &&           rtime <= ed.tapTime.max && 
      this->firstPosX >= ed.area.minX   && this->firstPosX <= ed.area.maxX   &&
      this->firstPosY >= ed.area.minY   && this->firstPosY <= ed.area.maxY)
  {
    return true;
  }

  return false;
}

// 
bool 
EventTouch::checkEventSwipe(EventData& ed)
{
  short distX = abs(this->nextPosX - this->firstPosX);
  short distY = abs(this->nextPosY - this->firstPosY);

  if (this->currentTouch == EVENT_RELEASE                                    && 
      this->tapTime   >= ed.tapTime.min && this->tapTime   <= ed.tapTime.max && 
      this->firstPosX >= ed.area.minX   && this->firstPosX <= ed.area.maxX   &&
      this->firstPosY >= ed.area.minY   && this->firstPosY <= ed.area.maxY   && 
      (ed.axis == AXIS_X && distX >= ed.distance && this->nextPosX != this->firstPosX || 
       ed.axis == AXIS_Y && distY >= ed.distance && this->nextPosY != this->firstPosY))
  {
    return true;
  }

  return false;
}


// 
TouchData 
EventTouch::defineEvent(void)
{
  TouchData td;

  td.id   = "";
  td.type = V_NULL;

  std::vector<String> arrKeys = array_keys(this->events);

  for (short i = 0; i < arrKeys.size(); i++)
  {
    EventData ed = this->events[arrKeys[i]];
    bool b = false;
    
    switch(ed.type)
    {
      case EVENT_CLICK:
        b = this->checkEventOnClick(ed);
        break;

      case EVENT_PRESS:
        b = this->checkEventOnPress(ed);
        break;

      case EVENT_SWIPE_LEFT: case EVENT_SWIPE_RIGHT:
      case EVENT_SWIPE_DOWN: case EVENT_SWIPE_UP:
        b = this->checkEventSwipe(ed);
        break;
    }

    if (b)
    {
      td.id   = ed.id;
      td.type = ed.type;
      td.x    = firstPosX;
      td.y    = firstPosY;
    }
  }

  return td;
}
