#include "initFileForProgs.h"
/*
= ! ВНИМАНИЕ !
=
= Перед тем как записывать данные во flash-память, вспомни, что ты добавил в 
= функцию `writeFileGlyph` важный параметр `several`. По умолчанию его 
= значение `false`: предыдущие данные удаляются перед записью новых.
=
= Если установить `several` в значение `true`, новые данные будут добавляться в 
= конец, не удаляя предыдущие. Это напоминает массив с методом `push_back`.
=
*/

/*
Блок для спрайта "Статичная голова".
...
...
...
*/


// static std::vector<Glyph_uint8> arr = 
// {

// };



// 
void 
initFileForProgs()
{
//   String pathRootDir = String(ROOT_DIR) + "/spark/Dozing/";
//   String path        = pathRootDir      + "dozing.json";

//   mkdir(pathRootDir);

// #if SERIAL_DEBUG
//   Serial.print("ROOT_DIR="); 
//   Serial.println(exsitsFile(ROOT_DIR)?"true":"false");
//   Serial.print("pathRootDir=");
//   Serial.println(exsitsFile(pathRootDir)?"true":"false");
// #endif

//   if (!exsitsFile(pathRootDir))
//   {
// #if SERIAL_DEBUG
//     Serial.println("Каталог отсутствует!");
// #endif
//     return;
//   }


//   if (writeFileGlyph(path, arr, pathRootDir))
//   {
// #if SERIAL_DEBUG
//     Serial.println("Данные сохранены!");
// #endif
//   }
//   else
//   {
// #if SERIAL_DEBUG
//     Serial.println("Не получилось сохранить");
// #endif
//   }

// #if SERIAL_DEBUG
//     Serial.println();
// #endif

//   printMemory();
//   Serial.printf("===\n\n");

//   delay(5e2);
//   std::vector<Glyph_uint16> arr = readFileGlyph(path);

//   /* Прочитать Двоичный файл */
//   if (!arr.empty())
//   {
//     for (short i = 0; i < arr.size(); i++)
//     {
//       Glyph_uint16 gl = arr[i];

//       short h = gl.size();
//       short w = gl[0].size();

// #if SERIAL_DEBUG
//       Serial.printf("\n[%d] width=%d height=%d total=%d\n\n", i, w, h, w*h);
//       // for (short r = 0; r < gl.size(); r++)
//       // {
//       //   for (short c = 0; c < gl[r].size(); c++)
//       //     Serial.printf("%d,",gl[r][c]);
//       //   Serial.println();
//       // }
// #endif
//       gl.clear();
//     }
//   }
//   else
//   {
// #if SERIAL_DEBUG
//     Serial.println("Пусто...");
// #endif
//   }


  /* Удалить файл */
  // if (removeFile(String("")))
  //   Serial.println("Файл удален");
  // else 
  //   Serial.println("Не получилось удалить файл");

  // showFilesDir(pathRootDir);
  // printMemory();







  /* Проверка файла на существование */
  // if (exsitsFile(path))
  //   Serial.println("Файл существует!");
  // else
  //   Serial.println("его нет!");

  /* Записать JSON */
  // if (!err && writeFileJSON(path, tmp))
  //   Serial.println("Данные записаны!");
  // else
  //   Serial.println("Не получилось записать данные...");

  /* Записать Двоичный файл */
  // if (writeFileGlyph(path, "/t/", buf))
  //   Serial.println("Данные записаны!");
  // else
  //   Serial.println("Не получилось записать данные...");

  /* Прочитать JSON */
  // if (!(tmp = readFileJSON(path)).isNull()) //  && tmp["title"].is<const char*>()
  // {
  //   Serial.println((String)tmp["rows"]);
  //   Serial.println((String)tmp["cols"]);
  //   Serial.println((String)tmp["file"]);
  // }
  // else
  //   Serial.println("Пусто...");
}
