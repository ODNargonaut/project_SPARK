#ifndef _JUST_FUNCTION_H
#define _JUST_FUNCTION_H

#include <Arduino.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <vector>
#include "t_Glyph.h"
#include "magicNum.h"


// 
void printMemory(void);

// 
float getTime(float offsetOnSecond=0);

// 
float updateVarStartTime(float &v, const String k);

// 
bool exsitsFile(const String &path);

// 
void showFilesDir(const String &path="/", short maxCount=1e3);

// 
JsonDocument readFileJSON(const String &path);

// 
bool writeFileJSON(const String &path, JsonDocument data={});

// 
std::vector<Glyph_uint16> readFileGlyph(const String &path);

// 
bool writeFileGlyph(
  const String &path, std::vector<Glyph_uint8> &arr,
  String puthForSave="/", bool pushBack=false, 
  char *mode=FILE_WRITE);

// 
bool removeFile(const String &path);

// 
bool renameFile(const String &pathFrom, const String &pathTo);

// 
bool mkdir(const String &path);

// 
bool rmdir(const String &path);

// 
void initConfig(void);

// 
void fileConf(bool update=false);

// 
void setBacklight(short n=255);

// 
void setColorLED(float r=0.0f, float g=0.0f, float b=0.0f);

// 
template <typename T>
std::vector<String> array_keys(T& arr)
{
  std::vector<String> keys;
  
  for (auto& [key, value] : arr)
    keys.push_back(key);

  return keys;
}

/* Нужно вызывать, если надо обновить файлы во flash-памяти */
// #include "initFileForProgs.h"

#endif
