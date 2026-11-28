#ifndef _JUST_FUNCTION_H
#define _JUST_FUNCTION_H

#include <Arduino.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <variant>
#include "t_Glyph.h"
#include "t_Resource.h"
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
bool writeFile(const String &path, JsonDocument dt={}, char *mode=FILE_WRITE);

// 
JsonDocument readFile(const String &path);

// 
__Resource readFile2(const String &path, short type=TYPE_DT_JSON);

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


// 
template <typename T>
bool writeFile2(
  const String& path, T& dt={}, short type=TYPE_DT_JSON, char *mode=FILE_WRITE)
{
  auto openFile = [](File& fd, const String& path, char *mode=FILE_WRITE)
  {
    if (mode != FILE_WRITE && mode != FILE_APPEND) 
      return false;

    if (!exsitsFile(path))
      fd = LittleFS.open(path, mode, true);
    else
      fd = LittleFS.open(path, mode);

    if (!fd) 
      return false;

    return true;
  };

  File fd1, fd2;
  bool check = false;

  if (!openFile(fd1, path, mode))
    return false;

  if (type == TYPE_DT_JSON)
  {
    check = serializeJson(dt, fd1) > 0;
  }

  else if (type == TYPE_DT_BIN)
  {
    JsonDocument tmp;
    DeserializationError err = deserializeJson(tmp, fd1);

    if (err)
    {
#if SERIAL_DEBUG
    Serial.println("Ошибка объекта...");
#endif
    }
    else if (tmp.isNull())
    {
      char json[] = R"json(
      {
        "rows": 0,
        "cols": 0,
        "file": ""
      })json";

      err = deserializeJson(tmp, json);

      if (err)
      {
#if SERIAL_DEBUG
        Serial.println("Ошибка объекта...");
#endif
      }
      else
      {
        short ch1 = (short)random(1e4, 9999);
        short ch2 = (short)random(1e4, 9999);
        short ch3 = (short)random(1e4, 9999);

        String name = String(ch1) + "-" + String(ch2) + "-" + String(ch3);

        tmp["file"] = "./" + name + ".bin";
      }
    }

    if (!err && !tmp.isNull() && openFile(fd2, tmp["file"]))
    {
      short rows = dt.size();
      short cols = dt[0].size();
      
      size_t sz     = (size_t)rows * cols;
      uint8_t* data = new uint8_t[sz];

      for (short r=0; r < rows; r++)
        for (short c=0; c < cols; c++)
          data[r * cols + c] = dt[r][c];

      tmp["rows"] = rows;
      tmp["cols"] = cols;

      fd2.write(data, sz);
      fd2.close();
      delete[] data;
    }
  }

  fd1.close();

  return check;
}

/* Нужно вызывать, если надо обновить файлы во flash-памяти */
#include "initFileForProgs.h"

#endif
