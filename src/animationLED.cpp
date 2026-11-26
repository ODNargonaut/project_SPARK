#include "animationLED.h"
#include "justFunctions.h"
#include "globals.h"


// 
AnimationLED::AnimationLED(void)
{
  this->reset();
  
  mapAllStartTime[this->STT_START_TIME_LED]   = 0;
  mapAllStartTime[this->STT_START_TIME_I_LED] = 0;
}

// 
void 
AnimationLED::reset(void)
{
  this->startTimeLED   = this->startTimeILED = 
  this->countRGBLED    = this->countFadesLED = 
  this->countLightsLED = this->countPause    = 0;
  this->countK         = 100;
  setColorLED();
}

// 
void 
AnimationLED::animationLED(
  float ci, bool bState, 
  std::vector<std::vector<float>> rgb, 
  std::vector<std::vector<float>> listPause, 
  float pause, short step)
{
  if (this->checkCountLED())
  {
    this->startTimeILED    = getTime(ci);
    std::vector<float> tmp = {0,0,0};
    short brightness       = config["led"]["brightness"];

    if (this->countPause >= listPause.size()) 
      this->countPause = 0;

    std::vector<float> tp = listPause[this->countPause];

    if (tp[0] > 0)
    {
      if (bState && this->countFadesLED  >= tp[0] || 
         !bState && this->countLightsLED >= tp[0])
      {
        this->countPause++;
        this->countLightsLED = this->countFadesLED = 0;
        this->startTimeLED   = getTime(tp[1]);
        setColorLED();
        return;
      }
    }
    else
      this->countLightsLED = this->countFadesLED = 0;

    if (bState)
    {
      if (this->countRGBLED >= rgb.size())
        this->countRGBLED = 0;

      float r = rgb[this->countRGBLED][0];
      float g = rgb[this->countRGBLED][1];
      float b = rgb[this->countRGBLED][2];

      if (this->bLED)
      {
        float k = 1.0f - ((this->countK-=step) / 100.0f * 100.0f) / 100.0f;

        tmp[0] = r * k;
        tmp[1] = g * k;
        tmp[2] = b * k;

        if (this->countK <= brightness)
        {
          this->countK       = brightness;
          this->bLED         = false;
          this->startTimeLED = getTime(pause + (100-brightness)/10);
        }
      }
      else
      {
        float k = 1.0f - ((this->countK+=step) / 100.0f * 100.0f) / 100.0f;

        tmp[0] = r * k;
        tmp[1] = g * k;
        tmp[2] = b * k;

        if (this->countK >= 100)
        {
          this->countK       = 100;
          this->bLED         = true;
          this->startTimeLED = getTime(pause);
          this->countFadesLED++;
          this->countRGBLED++;
        }
      }
    }
    else
    {
      if (this->countRGBLED >= rgb.size())
        this->countRGBLED = 0;

      this->countLightsLED++;
      tmp = rgb[this->countRGBLED++];

      float k = 1.0f - ((brightness) / 100.0f * 100.0f) / 100.0f;

      tmp[0] *= k;
      tmp[1] *= k;
      tmp[2] *= k;
    }

    setColorLED(tmp[0], tmp[1], tmp[2]);
  }
}

// 
bool 
AnimationLED::checkCountLED(void)
{
  float gt  = getTime();
  String s1 = this->STT_START_TIME_LED;
  String s2 = this->STT_START_TIME_I_LED;
  bool b1   = (gt > updateVarStartTime(this->startTimeLED,  s1));
  bool b2   = (gt > updateVarStartTime(this->startTimeILED, s2));
  return b1 && b2;
}
