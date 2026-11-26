#ifndef _GLOBALS_H
#define _GLOBALS_H

#include <ArduinoJson.h>
#include <variant>
#include <vector>
#include <map>
#include "spark.h"
#include "screensaver.h"
#include "gameColorMatching.h"
#include "gameGuessNumber.h"
#include "gameChemicalReactions.h"

extern bool btnPowerOn;
extern bool btnPowerOff;
extern short viewMode;
extern unsigned int countResetMicros;
extern JsonDocument config;
extern std::map<String, unsigned int> mapAllStartTime;
extern std::vector<float> prevValMicros;
extern float countsMircos[4];
extern std::variant<
  std::monostate, 
  Spark, 
  Screensaver, 
  GameColorMatching,
  GameGuessNumber,
  GameChemicalReactions> obj;

#endif
