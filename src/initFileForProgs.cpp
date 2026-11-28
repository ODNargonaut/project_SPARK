#include "initFileForProgs.h"
#include "magicNum.h"
#include <vector>


char json[] = R"json(
{
  "type": -1,
  "frames":
  [

  ]
})json";



// 
void 
initFileForProgs()
{
  String pathRootDir  = ROOT_DIR;
         pathRootDir += "/spark";

  String path = pathRootDir + "/test.bin";

  mkdir(pathRootDir);

#if SERIAL_DEBUG
  Serial.println(exsitsFile(ROOT_DIR));
  Serial.println(exsitsFile(pathRootDir));
#endif

  if (!exsitsFile(pathRootDir))
  {
#if SERIAL_DEBUG
    Serial.println("Каталог отсутствует!");
#endif
    return;
  }

  std::vector<std::vector<unsigned char>> buf = 
  {
    {1,1,1,1,1},
    {1,1,1,1,1},
    {0,0,0,0,0},
    {1,1,1,1,0},
    {1,1,1,1,0},
    {1,0,0,0,0},
    {0,1,1,1,0},
    {0,1,1,1,0},
    {1,0,0,0,0}
  };

  short rows = buf.size();
  short cols = buf[0].size();
  
  size_t sz     = (size_t)rows * cols;
  uint8_t* data = new uint8_t[sz];

  for (short r=0; r < rows; r++)
    for (short c=0; c < cols; c++)
      data[r * cols + c] = buf[r][c];

  File fd = LittleFS.open(path, "w", true);
  if (!fd)
  {
#if SERIAL_DEBUG
    Serial.println("Не получилось открыть файл для записи");
#endif
    delete[] data;
    return;
  }

  fd.write(data, sz);
  fd.close();
  delete[] data;

  delay(5e2);

  fd = LittleFS.open(path, "r");
  if (!fd)
  {
#if SERIAL_DEBUG
    Serial.println("Не получилось открыть файл для чтения");
#endif
    return;
  }

  uint8_t* data2 = new uint8_t[sz];

  int bytesRead = fd.read(data2, sz);
  fd.close();

  if (bytesRead != (int)sz)
  {
#if SERIAL_DEBUG
    Serial.println("Прочитано неверное количество байт");
#endif
    delete[] data2;
    return;
  }

#if SERIAL_DEBUG
  Serial.printf("Результат из файла:\n");
  for (short r = 0; r < rows; r++)
  {
    for (short c = 0; c < cols; c++)
      Serial.print((int)data2[r * cols + c]);
    Serial.println();
  }
  Serial.println();
#endif

  delete[] data2;

/*
int rows = 10, cols = 20;
uint8_t* data = new uint8_t[rows * cols];

function(data);  // параметр const uint8_t*

delete[] data;


int rows = 10, cols = 20;
uint8_t* data = new uint8_t[rows * cols];

for (int row = 0; row < rows; ++row) {
    for (int col = 0; col < cols; ++col) {
        data[row * cols + col] = 0;
    }
}
*/

//   if (removeFile(path))
//   {
// #if SERIAL_DEBUG
//     Serial.println("Файл удален");
// #endif
//   }
//   else
//   {
// #if SERIAL_DEBUG
//     Serial.println("Не получилось удалить");
// #endif
//   }

//   JsonDocument img, tmp;
//   DeserializationError err = deserializeJson(img, json);

//   if (err)
//   {
// #if SERIAL_DEBUG
//     Serial.println("Error: Не получилось десерилизовать JSON");
// #endif
//     return;
//   }

//   if (img.isNull()) img.clear();

//   if (saveFile(path, img, FILE_WRITE))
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

//   delay(5e2);

//   tmp = readFile(path);

//   if (!tmp.isNull())
//   {
//     for (short i = 0; i < tmp["frames"].size(); ++i)
//     {
// #if SERIAL_DEBUG
//       Serial.printf("Кадр %d -> Кол-во данных: %d\n", i, img["frames"][i].size());
// #endif
//     }
//   }
//   else
//   {
// #if SERIAL_DEBUG
//     Serial.println("Пусто...");
// #endif
//   }
}