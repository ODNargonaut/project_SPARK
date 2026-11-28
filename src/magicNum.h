#ifndef _MAGIC_NUM_H
#define _MAGIC_NUM_H

/* Включает/Отлкючает Serial откладку */
#define SERIAL_DEBUG 1
/* Включает/Отключает подстветку области у событий */
#define VISIBLE_AREA_EVENT 0

/* Типы событий */
#define EVENT_RELEASE 1
#define EVENT_PRESS 2
#define EVENT_CLICK 3
#define EVENT_SWIPE_LEFT 4
#define EVENT_SWIPE_RIGHT 5
#define EVENT_SWIPE_UP 6
#define EVENT_SWIPE_DOWN 7

/* Типы данных */
#define TYPE_DT_JSON 0
#define TYPE_DT_BIN 1

/* Ось */
#define AXIS_X 0
#define AXIS_Y 1

/* Неизвестные значения */
#define V_NULL -1

/* Режимы отображения */
#define VIEW_MODE_SCREENSAVER 1
#define VIEW_MODE_SPARK 2

/* Подсветка */
#define DISPLAY_PIN 23

/* Размеры дисплея */
#define DISPLAY_WIDTH 320
#define DISPLAY_HEIGHT 172

/* Стороны:           *
 *   ______           *
 *  /  T   \          *
 * |        |         *
 * | L    R |         *
 * |        |         *
 * |   B    |         *
 *  \______/          *
 *     ,^             *
 *    /               *
 *  Тут type-C разъем */
#define SIDE_LEFT 0
#define SIDE_TOP 1
#define SIDE_RIGHT 2
#define SIDE_BOTTON 3

/* Корневой каталог */
#define ROOT_DIR "/projectSPARK"

/* Классы времени измеряемые в секундах */
#define CLS_TM_MINUTE 60
#define CLS_TM_HOUR 3600

#endif
