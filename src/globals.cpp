#include "globals.h"

bool btnPowerOn  = true;
bool btnPowerOff = false;
short viewMode   = V_NULL;
unsigned int countResetMicros = 0;
JsonDocument config;
std::map<String, unsigned int> mapAllStartTime;
std::vector<float> prevValMicros = {0,0};
std::variant<
  std::monostate, 
  Spark, 
  Screensaver, 
  GameColorMatching,
  GameGuessNumber,
  GameChemicalReactions> obj;
float countsMircos[4] = 
{
  0.0f,     // счетчик времени
  0.0f,     // точка отчета
  1800.0f,  // минимальная граница
  2400.0f   // максимальная граница
};
