#include <cstring>
#include "justFunctions.h"
#include "globals.h"
#include "magicNum.h"


// 
void 
printMemory(void) 
{
  uint32_t total   = ESP.getHeapSize();
  uint32_t freeNow = ESP.getFreeHeap();
  uint32_t minFree = ESP.getMinFreeHeap();

#if SERIAL_DEBUG
  Serial.print("\nОстаток стека: ");
  Serial.println(uxTaskGetStackHighWaterMark(NULL));
  Serial.printf("Куча всего: %u байт\n", total);
  Serial.printf("Свободно сейчас: %u байт\n", freeNow);
  Serial.printf("Использовано кучей: %u байт\n", total - freeNow);
  Serial.printf("Минимум свободной кучи с запуска: %u байт\n", minFree);
#endif
}


// 
float 
getTime(float offsetOnSecond)
{
  float n = micros() / 1e6;
  countsMircos[0] = n - (countsMircos[1]=(countsMircos[1]>n?0:countsMircos[1]));

  if (countsMircos[0] > countsMircos[3])
  {
    countsMircos[0] = 0;
    countsMircos[1] = n;
  }

  n = countsMircos[0];

  if (n < prevValMicros[1])
  {
    countResetMicros++;
    prevValMicros[0] = prevValMicros[1];
    prevValMicros[1] = n;
  }
  else
    prevValMicros[1] = n;

  return (n + offsetOnSecond);
}


// 
float 
updateVarStartTime(float &v, const String k)
{
  if (k.length() > 0           && 
      mapAllStartTime.count(k) && 
      mapAllStartTime[k] < countResetMicros)
  {
    mapAllStartTime[k]++;
    
    if (v >= countsMircos[3])
    {
      float n  = prevValMicros[0] - v;
            n *= (n<0?-1:1);
      v = getTime(n);
    }
    else if (getTime() <= 10.0f && v > countsMircos[2])
    {
      v = 0;
    }
  }

  return v;
}


// 
bool 
exsitsFile(const String &path)
{
  return LittleFS.exists(path);
}

// 
__Resource 
readFile2(const String &path, short type)
{
  File fd1, fd2;
  DeserializationError err;
  JsonDocument r1 = {};
  Glyph r2        = {};

  auto openFile = [](File& fd, const String& path)
  {
    if (exsitsFile(path))
      fd = LittleFS.open(path, FILE_READ);

    if (!fd) 
      return false;

    return true;
  };

  auto getJson = [r1, fd1]()
  {
    DeserializationError err = deserializeJson(r1, fd1);

    if (err || r1.isNull())
    {
#if SERIAL_DEBUG
      Serial.println("Ошибка объекта...");
 #endif
      return false;
    }

    return true;
  };
  
  if (!openFile(fd1, path))
    return {};

  if (type == TYPE_DT_JSON)
  {
    if (!getJson()) return {};
  }
  else if (type == TYPE_DT_BIN)
  {
    if (!getJson() || 
        !r1["rows"].is<JsonVariant>() && 
        !r1["cols"].is<JsonVariant>() && 
        !r1["file"].is<JsonVariant>() || !openFile(fd2, r1["file"])) 
    {
      return {};
    }

    short rows = r1["rows"];
    short cols = r1["cols"];

    size_t sz     = (size_t)rows * cols;
    uint8_t* data = new uint8_t[sz];

    int bytesRead = fd2.read(data, sz);
    fd2.close();

    if (bytesRead != (int)sz)
    {
#if SERIAL_DEBUG
      Serial.println("Прочитано неверное количество байт");
#endif
    }
    else
    {
      for (short r = 0; r < rows; r++)
        for (short c = 0; c < cols; c++)
          r2[r][c] = data[r * cols + c];
    }

    delete[] data;
  }

  fd1.close();

       if (type == TYPE_DT_JSON) return r1;
  else if (type == TYPE_DT_BIN)  return r2;
}

// 
bool 
writeFile(const String &path, JsonDocument dt, char *mode)
{
  if (mode != FILE_WRITE && mode != FILE_APPEND) 
    return false;

  File file;

  if (!exsitsFile(path))
    file = LittleFS.open(path, mode, true);
  else
    file = LittleFS.open(path, mode);

  if (!file) 
    return false;

  bool check = serializeJson(dt, file) > 0;
  file.close();

  return check;
}


// 
JsonDocument 
readFile(const String &path)
{
  File file;

  if (!exsitsFile(path))
    file = LittleFS.open(path, FILE_READ, true);
  else
    file = LittleFS.open(path, FILE_READ);

  if (!file)
  {
#if SERIAL_DEBUG
    Serial.println("Ошибка файла...");
#endif
    return {};
  }

  JsonDocument dt;
  DeserializationError error = deserializeJson(dt, file);

  file.close();

  if (error || dt.isNull())
  {
#if SERIAL_DEBUG
    Serial.println("Ошибка объекта...");
#endif
    return {};
  }

  return dt;
}


// 
bool 
removeFile(const String &path)
{
  if (!exsitsFile(path))
    return false;

  return LittleFS.remove(path);
}


// 
bool 
renameFile(const String &pathFrom, const String &pathTo)
{
  if (!exsitsFile(pathFrom))
    return false;

  return LittleFS.rename(pathFrom, pathTo);
}


// 
bool 
mkdir(const String &path)
{
  if (exsitsFile(path))
    return true;

  return LittleFS.mkdir(path);
}


// 
bool rmdir(const String &path)
{
  if (!exsitsFile(path))
    return false;

  return LittleFS.rmdir(path);
}


// 
void 
initConfig(void)
{
  /*
  
  Примечание: 
    Яркость задается так, что ноль это ярко, а 100 это не говорит вообще. 
    Соответственно, если указано 25, то это нужно понимать так: гореть 
    будет на 25% меньше обычного (т.е. на 75%), а не будет гореть всего на 25%.
  
  */

  char json[] = R"json(
  {
    "screensaver": "byDefault",
    "led":
    {
      "brightness": 0
    },
    "games":
    {
      "color_matching":
      {
        "record": 0
      }
    }
  })json";

  DeserializationError err = deserializeJson(config, json);

  if (err)
  {
#if SERIAL_DEBUG
    Serial.println("Не получилось десерилизовать config-JSON...");
#endif
  }
}


// 
void 
fileConf(bool update)
{
  String pathRootDir = ROOT_DIR;
  String pathConfDir = "/conf";
  String fileConf    = "spark.conf";
  String pathConf    = pathRootDir + pathConfDir + fileConf;

  bool check1 = true;
  bool check2 = true;

  if (!exsitsFile(pathConf))
  {
    check1 = mkdir(pathRootDir);
    check2 = mkdir(pathRootDir + pathConfDir);

#if SERIAL_DEBUG
    Serial.println(check1);
    Serial.println(check2);
#endif
  }
  
  if (check1 && check2)
  {
    if (update)
      writeFile(pathConf, config);

    config = readFile(pathConf);      
  }
}


// 
void 
setBacklight(short n)
{
  ledcWrite(DISPLAY_PIN, n < 0 ? 0 : n > 255 ? 255 : n);
}


// 
void 
setColorLED(float r, float g, float b)
{
  int LED_R = 7;
  int LED_G = 9;
  int LED_B = 4;

  analogWrite(LED_R, 255 - r);
  analogWrite(LED_G, 255 - g);
  analogWrite(LED_B, 255 - b);
}
