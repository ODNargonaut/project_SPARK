#include <ArduinoJson.h>
#include "screensaver.h"
#include "justFunctions.h"
#include "globals.h"


// 
Screensaver::Screensaver(Graphics graph)
{
  mkdir(this->rootDir + this->dirImg);
  mkdir(this->rootDir + this->dirImg + this->dirIData);

  this->graph = graph;

  this->updateFMap(false);
}

// 
void 
Screensaver::view(void)
{ 
  if (!config["screensaver"].is<JsonVariant>()) 
    return;

  JsonDocument scr;
  String name = config["screensaver"];

  // if ( this->fmap[name].is<JsonVariant>() && 
  //     !(scr = readFile(this->fmap[name])).isNull() )
  // {
  //   this->graph.drawRect(scr["frames"][0], 7, 220, 30);
  // }
}

// 
void 
Screensaver::updateFMap(bool save)
{
  String path = this->rootDir + this->dirImg + this->fileMap + this->format;

  // if (save)
  //   writeFile(path, this->fmap);

  // JsonDocument json = readFile(path);
  
  // if (!json.isNull())
  //   this->fmap = json;
}

// 
JsonDocument 
Screensaver::getFMap()
{
  this->updateFMap(false);
  return this->fmap;
}

// 
bool 
Screensaver::addImg(String name, char json[])
{
  long n = random(1234, 1e5);

  JsonDocument dt;
  String path  = this->rootDir + this->dirImg + this->dirIData;
         path += name + n + this->format;
  
  DeserializationError err = deserializeJson(dt, json);
  
  if (err)
  {
#if SERIAL_DEBUG
    Serial.println("Error: Не получилось десерилизовать JSON заставку!");
#endif
  }
  
//   else if (writeFile(path, dt))
//   {
//     this->fmap[name] = path;
//     this->updateFMap();

// #if SERIAL_DEBUG
//     Serial.println("Файл с заставкой был сохраненен!");
//     Serial.println((String)this->fmap[name]);
// #endif
//   }
}
