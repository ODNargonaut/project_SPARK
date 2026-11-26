#ifndef _CHARS_H
#define _CHARS_H

/*
 =
 = Данный класс содержит все символы в виде глифов
 =

 АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ
 абвгдеёжзийклмнопрстуфхцчшщъыьэюя

 ABCDEFGHIJKLMNOPQRSTUVWXYZ
 abcdefghijklmnopqrstuvwxyz

 0123456789

 !"#$%&'()*+,-./:;<=>?@[\]^_`{|}~
*/

#include <ArduinoJson.h>
#include <array>
#include "magicNum.h"
#include "t_Glyphs.h"

class Chars
{
  /* ... */
  public: Chars(void) {}

  /* /// */
  public: Glyphs getChar(short code1=V_NULL, short code2=V_NULL);
};

#endif
