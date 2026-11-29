#ifndef _SCREENSAVER_H
#define _SCREENSAVER_H

/*
 =
 = Данный класс отвечает за заставку
 =
*/

#include "graphics.h"
#include "magicNum.h"

class Screensaver
{
  Graphics graph;

  String rootDir  = ROOT_DIR;
  String dirImg   = "/img/";
  String dirIData = "/data/";
  String format   = ".json";

  String fileByDef  = "byDefault";
  String fileMap    = "fmap";
  JsonDocument fmap = {};


  /* ... */
  public: Screensaver(Graphics graph);

  /* /// */
  public: void view(void);

  /* /// */
  private: void updateFMap(bool save=true);

  /* /// */
  public: JsonDocument getFMap();

  /* /// */
  public: bool addImg(String name, char json[]);
};

#endif
