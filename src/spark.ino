#include "magicNum.h"
#include "eventTouch.h"
#include "justFunctions.h"
#include "globals.h"

EventTouch etouch = EventTouch();
Graphics graph    = Graphics();

// short count = 0;
// std::vector<String> arr 
// {
//   "Аа Бб Вв Гг Дд\nЕе Ёё Жж Зз Ии\nЙй Кк Лл Мм Нн\nОо Пп Рр Сс Тт\nУу Фф Хх Цц Чч\nШш Щщ Ъъ Ыы Ьь\nЭэ Юю Яя",
//   "Aa Bb Cc Dd Ee\nFf Gg Hh Ii Jj\nKk Ll Mm Nn Oo\nPp Qq Rr Ss Tt\nUu Vv Ww Xx Yy Zz",
//   "0 1 2 3 4 5 6 7\n8 9",
//   "& ? ! : \" $ [ (\n< { , * _ \\ ` '\n] ) > } + % | =\n/ ^ ~ - . ; @ #",
//   "=== === === ===",
//   "   .  *  .       .  *  .\n*   С ДНЁМ РОЖДЕНИЯ!   *\n   .  *  .       .  *  .",
//   "    i       i       i\n    _|_     _|_     _|_\n   |   |   |   |   |   |\n __|___|___|___|___|___|__\n|                         |\n|     С ДНЁМ РОЖДЕНИЯ!    |\n|_________________________|"
// };


// static std::vector<String> chs = 
// {
//   "Аа","Бб","Вв","Гг","Дд","Ее","Ёё","Жж","Зз","Ии","Йй","Кк","Лл","Мм","Нн",
//   "Оо","Пп","Рр","Сс","Тт","Уу","Фф","Хх","Цц","Чч","Шш","Щщ","Ъъ","Ыы","Ьь",
//   "Ээ","Юю","Яя",

//   "Aa","Bb","Cc","Dd","Ee","Ff","Gg","Hh","Ii","Jj","Kk","Ll","Mm","Nn","Oo",
//   "Pp","Qq","Rr","Ss","Tt","Uu","Vv","Ww","Xx","Yy","Zz",

//   "0","1","2","3","4","5","6","7","8","9",

//   "!","\"","#","$","%","&","'","(",")","*","+",",","-",".","/",":",";","<","=",
//   ">","?","@","[","\\","]","^","_","`","{","|","}","~"
// };
// short n = 0;


// 
void setup(void)
{
#if SERIAL_DEBUG
  short countExpect = 0;
  Serial.begin(115200);
  while (countExpect++ <= 1e3 && !Serial) delay(10); 
  if (!Serial) return;
#endif

  LittleFS.begin(false);

  // initFileForProgs();

  initConfig();
  fileConf(true);

  etouch.init();
  graph.init();

#if VISIBLE_AREA_EVENT
  etouch.visibleAreaEvent(graph);
#endif

  // graph.print("АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ", 2, 20, 30, {{255,255,255}});
  // etouch.addEventOn("tt", EVENT_CLICK, DISPLAY_WIDTH-270, 90, {0,218, 0,34});

  obj = GameColorMatching{graph, etouch};

  ledcAttach(DISPLAY_PIN, 5000, 8);
  setBacklight();

  // char json[] = R"json(
  // {
  //   "title": "Привет, я эльфийски пень!"
  // })json";

  Glyph buf = 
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
  Glyph gl;
  String path = "/spark/test.json";
  JsonDocument tmp;
  // DeserializationError err = deserializeJson(tmp, json);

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
  // if (writeFileGlyph(path, "/spark/", buf))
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

  /* Прочитать Двоичный файл */
  if (!(gl = readFileGlyph(path)).empty())
  {
    for (short r = 0; r < gl.size(); r++)
    {
      for (short c = 0; c < gl[0].size(); c++)
         Serial.print(gl[r][c]);
      Serial.println();
    }
  }
  else 
    Serial.println("Пусто...");


  // if (rmdir(String("/spark")))
  //   Serial.println("Файл удален");
  // else 
  //   Serial.println("Не получилось удалить файл");

  showFilesDir("/spark");
}

// 
void loop(void)
{
  TouchData td = etouch.getDataTouch();

  switch(td.type)
  {
    case EVENT_PRESS:
#if SERIAL_DEBUG
      Serial.printf("Нажал. x=%d y=%d, ID: %s\n", td.x, td.y, td.id.c_str());
#endif
      break;

    case EVENT_CLICK:
#if SERIAL_DEBUG
      Serial.printf("Клик, x=%d y=%d, ID: %s\n", td.x, td.y, td.id.c_str());
#endif
      break;

    case EVENT_SWIPE_LEFT:
#if SERIAL_DEBUG
      Serial.printf("Swipe Left, x=%d y=%d, ID: %s\n", td.x, td.y, td.id.c_str());
#endif
      break;

    case EVENT_SWIPE_RIGHT:
#if SERIAL_DEBUG
      Serial.printf("Swipe Right, x=%d y=%d, ID: %s\n", td.x, td.y, td.id.c_str());
#endif
      break;

    case EVENT_SWIPE_UP:
#if SERIAL_DEBUG
      Serial.printf("Swipe Up, x=%d y=%d, ID: %s\n", td.x, td.y, td.id.c_str());
#endif
      break;

    case EVENT_SWIPE_DOWN:
#if SERIAL_DEBUG
      Serial.printf("Swipe Down, x=%d y=%d, ID: %s\n", td.x, td.y, td.id.c_str());
#endif
      break;
  }

  // if (td.type == EVENT_CLICK)
  // {
  //   if (count >= arr.size()) count = 0;
  //   graph.fillScreen();
  //   short scale = 2, x = 25, y = 5, lh = 2;

  //   switch(count)
  //   {
  //     case 5:
  //     {
  //       scale=2; y=40; lh=10;
  //       break;
  //     }

  //     case 6:
  //     {
  //       scale=2; x = 5;
  //       break;
  //     }
  //   }

  //   graph.print(arr[count++], scale, x, y, {{255,255,255}}, 1, lh);
  // }

  // if (td.type == EVENT_PRESS && td.id == "btn-1")
  // {
  //   Serial_println(btnPowerOff);

  //   if (btnPowerOn && viewMode == V_NULL)
  //   {
  //     Serial_println("Включаем...");
  //     ledcWrite(DISPLAY_PIN, 255);
  //     graph.displayOn();
  //     viewMode   = VIEW_MODE_SPARK;
  //     btnPowerOn = false;
  //   }
  //   // else if (btnPowerOff)
  //   // {
  //   //   Serial_println("Выключаем...");
  //   //   ledcWrite(DISPLAY_PIN, 0);
  //   //   graph.displayOff();
  //   //   viewMode    = V_NULL;
  //   //   obj         = std::monostate{};
  //   //   btnPowerOff = false;
  //   // }
  // }

  // else if (td.type == EVENT_SWIPE_RIGHT && td.id == "btn-2")
  // {
  //   Serial_println("Переключаемся на ИСКРУ");
  //   viewMode = VIEW_MODE_SPARK;
  // }

  // if (viewMode != V_NULL && std::holds_alternative<std::monostate>(obj))
  // {
  //   // switch(viewMode)
  //   // {
  //   //   case VIEW_MODE_SCREENSAVER:
  //   //     Serial_println("Создаем объект класса Screensaver");
  //   //     obj = Screensaver{graph};
  //   //     break;

  //   //   case VIEW_MODE_SPARK:
  //   //     Serial_println("Создаем объект класса Spark");
  //   //     obj = Spark{graph};
  //   //     break;
  //   // }
  // }


  if (!std::holds_alternative<std::monostate>(obj))
  {
    std::get<GameColorMatching>(obj).view(td);
  }
}
