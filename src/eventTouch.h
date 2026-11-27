#ifndef _EVENT_TOUCH_H
#define _EVENT_TOUCH_H

/*
 =
 = Данный класс отвечает за драйвер касаний
 =
*/

#include <map>
#include "magicNum.h"
#include "t_TouchData.h"

#if VISIBLE_AREA_EVENT
#include "graphics.h"
#endif

class EventTouch
{
  private: const short SDA_PIN    = 18;
  private: const short SCL_PIN    = 19;
  private: const short TOUCH_ADDR = 0x63;

  // Ключи на карте переменных startTime
  private: String STT_START_TIME = "eventTouch_startTime";

  private: short prevTouch    = V_NULL;
  private: short currentTouch = V_NULL;

  private: short firstPosX = V_NULL;
  private: short firstPosY = V_NULL;
  private: short nextPosX  = V_NULL;
  private: short nextPosY  = V_NULL;

  private: float startTime = V_NULL;
  private: float tapTime = V_NULL;

#if VISIBLE_AREA_EVENT
  private: Graphics graph;
#endif

  private: struct Area
  {
    short minX; 
    short maxX;
    short minY;
    short maxY;
  };

  private: struct TapTime
  {
    float min;
    float max;
  };

  private: struct EventData
  {
    Area area;
    String id;
    short type;
    short distance;
    char  axis;
    TapTime tapTime;
  };

  private: short countEvents = 0;
  private: std::map<String, EventData> events;


  /* ... */
  public: EventTouch(void) {}

  /* /// */
  public: void init(void);

#if VISIBLE_AREA_EVENT
  /* /// */
  public: void visibleAreaEvent(Graphics& graph);
#endif

  /* /// */
  private: void readEventTouch(void);

  /* /// */
  public: TouchData getDataTouch(void);
  
  /* /// */
  public: float getTapTime(void);

  /* /// */
  public: TouchData defineEvent(void);

  /* /// */
  public: void delEvent(String id);

  /* /// */
  public: void addEventOn(String id="", short type=V_NULL, 
                          short x=0, short y=0,
                          Area area={}, 
                          TapTime tapTime={}, 
                          short distance=V_NULL, char axis=V_NULL);

  /* /// */
  private: bool checkEventOnClick(EventData&);

  /* /// */
  private: bool checkEventOnPress(EventData&);

  /* /// */
  private: bool checkEventSwipe(EventData&);
};

#endif
