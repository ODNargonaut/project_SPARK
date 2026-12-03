#include <cstring>
#include <algorithm>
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
  Serial.print(uxTaskGetStackHighWaterMark(NULL)); Serial.println(" байт");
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
void 
showFilesDir(const String &path, short maxCount)
{
#if SERIAL_DEBUG
  if (path.length() <= 0) return;
  
  File fdir   = LittleFS.open(path);
  String name = "";
  int count   = 0;

  if (fdir)
  {
    while((name = fdir.getNextFileName()).length() > 0)
    {
      Serial.println(name);
      if (++count > maxCount) break;
    }
  }
#endif
}


// 
static bool 
openFile(File& fd, const String& path, const char* mode=FILE_READ)
{
  if (exsitsFile(path))
    fd = LittleFS.open(path, mode);

  else if (mode == FILE_WRITE || mode == FILE_APPEND)
    fd = LittleFS.open(path, mode, true);

  if (!fd) 
    return false;

  return true;
}

// 
static bool 
getJson(File& fd, JsonDocument& jd)
{
  DeserializationError err = deserializeJson(jd, fd);

  if (err || jd.isNull())
  {
#if SERIAL_DEBUG
    Serial.println("Ошибка объекта...");
#endif
    return false;
  }

  return true;
}


// 
JsonDocument 
readFileJSON(const String &path)
{
  File fd;
  JsonDocument jd;

  if (!openFile(fd, path))
    return {};

  getJson(fd, jd);
  fd.close();

  return jd;
}


// 
bool 
writeFileJSON(const String &path, JsonDocument data)
{
  File fd;
  JsonDocument jd;
  bool check = false;

  if (!openFile(fd, path, FILE_WRITE))
    return check;

  check = serializeJson(data, fd) > 0;
  fd.close();

  return check;
}


// 
std::vector<Glyph_uint16>   
readFileGlyph(const String &path)
{
  File fd1, fd2;
  JsonDocument jd;
  Glyph_uint16 gl;
  std::vector<Glyph_uint16> res = {};
  
  if (openFile(fd1, path) && 
      getJson(fd1, jd)    &&
      jd["glyphs"].is<JsonArray>()) 
  {
    fd1.close();
    short sz = jd["glyphs"].size();
    for (short i = 0; i < sz; i++)
    {
      JsonObject o = jd["glyphs"][i];

      if (!(o["rows"].is<short int>()      && 
            o["cols"].is<short int>()      && 
            o["file"].is<const char*>()    && 
            String(o["file"]).length() > 0 && 
            openFile(fd2, o["file"])))
      {
        continue;
      }

      short rows = o["rows"];
      short cols = o["cols"];

      size_t sz     = (size_t)rows * cols;
      uint8_t* data = new uint8_t[sz];

      int bytesRead = fd2.read(data, sz);
      fd2.close();

      if (bytesRead != (int)sz)
      {
#if SERIAL_DEBUG
        Serial.print("Прочитано неверное количество байт [");
        Serial.print((String)o["file"]); Serial.println("]");
#endif
      }
      else
      {
        for (unsigned short r = 0, n=0, i=1; r < rows; r++, n=0, i=1)
        {
          std::vector<unsigned short> tmp;
          for (short c = cols-1; c >= 0; c--)
          {
            char ch = data[r * cols + c];
            if (ch == '-') continue;
            if (ch != ' ')
            {
              switch(ch)
              {
                case '0': n += i * 0; break;
                case '1': n += i * 1; break;
                case '2': n += i * 2; break;
                case '3': n += i * 3; break;
                case '4': n += i * 4; break;
                case '5': n += i * 5; break;
                case '6': n += i * 6; break;
                case '7': n += i * 7; break;
                case '8': n += i * 8; break;
                case '9': n += i * 9; break;
              }
              i *= 10;
            }
            
            if (ch == ' ' || c == 0)
            {
              tmp.push_back(n);
              n = 0;
              i = 1;
            }
          }
          std::reverse(tmp.begin(), tmp.end());
          gl.push_back(tmp);
        }
        res.push_back(gl);
        gl.clear();
      }

      delete[] data;
    }
  }
  fd1.close();
  return res;
}


// 
bool 
writeFileGlyph(
  const String &path, std::vector<Glyph_uint8> &arr, 
  String pathForSave, bool pushBack, char *mode)
{
  File fd1, fd2;
  JsonDocument jd1, jd2;
  DeserializationError err;
  bool check = false, b = true;

  if (!exsitsFile(path))
  {
    b = openFile(fd1, path, FILE_WRITE);
    fd1.close();
  }

  if (!b || !openFile(fd1, path)) 
    return false;

  if (!(getJson(fd1, jd1) && jd1["glyphs"].is<JsonArray>()))
  {
    char json[] = R"json({"glyphs":[]})json";
    if (err = deserializeJson(jd1, json))
    {
#if SERIAL_DEBUG
      Serial.println("[0] Ошибка объекта...");
#endif
      b = false;
    }
    else
    {
      writeFileJSON(path, jd1);
      b = true;
    }
  }

  fd1.close();

  char json[] = R"json(
  {
    "rows": 0,
    "cols": 0,
    "file": ""
  })json";

  if (b && !jd1.isNull() && !(err = deserializeJson(jd2, json)))
  {
    if (!pushBack)
    {
      for (short i = 0; i < jd1["glyphs"].size();)
      {
        if (jd1["glyphs"][i].is<JsonObject>())
        {
          JsonObject o = jd1["glyphs"][i].as<JsonObject>();
          if (o["file"].is<const char*>() && String(o["file"]).length() > 0)
            removeFile((String)o["file"]);
        }
        jd1["glyphs"].remove(i);
      }
    }

    if (!arr.empty())
    {
      short sz = arr.size();
      for (short i = 0; i < sz; i++)
      {
        int ch1 = (int)random(1e4, 1e5);
        int ch2 = (int)random(1e4, 1e5);
        int ch3 = (int)random(1e4, 1e5);

        String name = String(ch1) + "-" + String(ch2) + "-" + String(ch3);

        jd2["file"] = (pathForSave.length()<=0?"/":pathForSave) + name + ".bin";

        if (openFile(fd2, jd2["file"], FILE_WRITE))
        {
          Glyph_uint8 gl = arr[i];

          short rows = gl.size();
          short cols = gl[0].size();
          
          size_t sz   = (size_t)rows * cols;
          uint8_t* dt = new uint8_t[sz];

          for (short r=0; r < rows; r++)
            for (short c=0; c < cols; c++)
              dt[r * cols + c] = gl[r][c];

          jd2["rows"] = rows;
          jd2["cols"] = cols;

          fd2.write(dt, sz);
          fd2.close();
          delete[] dt;

          jd1["glyphs"].add(jd2);
        }
        check = writeFileJSON(path, jd1);
      }
    }
  }

  return check;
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
  String fileConf    = "/spark.conf";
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
      writeFileJSON(pathConf, config);

    config = readFileJSON(pathConf);      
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
