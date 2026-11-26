#ifndef _JUST_FUNCTION_H
#define _JUST_FUNCTION_H

#include <Arduino.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#include "patterns.tpp"


// 
void printMemory(void);

// 
float getTime(float offsetOnSecond=0);

// 
float updateVarStartTime(float &v, const String k);

// 
bool exsitsFile(const String &path);

// 
bool saveFile(const String &path, JsonDocument dt={}, char *mode=FILE_WRITE);

// 
JsonDocument readFile(const String &path);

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


/* Нужно вызывать, если надо обновить файлы во flash-памяти */
// #include "initFileForProgs.h"

#endif
