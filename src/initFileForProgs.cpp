// #include "initFileForProgs.h"
// #include "magicNum.h"


// char json[] = R"json(
// {
//   "type": -1,
//   "frames":
//   [

//   ]
// })json";



// // 
// void 
// initFileForProgs()
// {
//   String pathRootDir  = ROOT_DIR;
//          pathRootDir += "/spark";

//   String path = pathRootDir + "/dozing.json";

//   mkdir(pathRootDir);

// #if SERIAL_DEBUG
//   Serial.println(exsitsFile(ROOT_DIR));
//   Serial.println(exsitsFile(pathRootDir));
// #endif

//   if (!exsitsFile(pathRootDir))
//   {
// #if SERIAL_DEBUG
//     Serial.println("Каталог отсутствует!");
// #endif
//     return;
//   }

// //   if (removeFile(path))
// //   {
// // #if SERIAL_DEBUG
// //     Serial.println("Файл удален");
// // #endif
// //   }
// //   else
// //   {
// // #if SERIAL_DEBUG
// //     Serial.println("Не получилось удалить");
// // #endif
// //   }

// //   JsonDocument img, tmp;
// //   DeserializationError err = deserializeJson(img, json);

// //   if (err)
// //   {
// // #if SERIAL_DEBUG
// //     Serial.println("Error: Не получилось десерилизовать JSON");
// // #endif
// //     return;
// //   }

// //   if (img.isNull()) img.clear();

// //   if (saveFile(path, img, FILE_WRITE))
// //   {
// // #if SERIAL_DEBUG
// //     Serial.println("Данные сохранены!");
// // #endif
// //   }
// //   else
// //   {
// // #if SERIAL_DEBUG
// //     Serial.println("Не получилось сохранить");
// // #endif
// //   }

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
// }