#include "spark.h"
#include "globals.h"
#include "justFunctions.h"


// 
Spark::Spark(Graphics& graph, EventTouch& etouch)
{
  String path = ROOT_DIR + this->dirImg;
  mkdir(path);

  mapAllStartTime[this->STT_STATE_CHANGE_TIME] = 0;
  mapAllStartTime[this->STT_START_TIME]        = 0;
  mapAllStartTime[this->STT_START_TIME_ANIM]   = 0;
  mapAllStartTime[this->STT_START_TIME_MOVE]   = 0;
  mapAllStartTime[this->STT_START_TIME_PAUSE]  = 0;
  mapAllStartTime[this->STT_START_TIME_DOZING] = 0;
  mapAllStartTime[this->STT_START_TIME_I]      = 0;
  mapAllStartTime[this->STT_TIME_MARK]         = 0;
#if SERIAL_DEBUG
  mapAllStartTime[this->STT_LOADING_TIME]      = 0;
#endif

  this->graph   = graph;
  this->etouch  = &etouch;
  this->animLED = AnimationLED();
  this->state   = this->STATE_SPARK_POWER_ON;

  this->etouch->addEventOn(this->BTN_REACTION_TOUCH, EVENT_CLICK, 0,0, 
    {0, DISPLAY_WIDTH, 0, DISPLAY_HEIGHT});

  this->updateTimeChangeState();
  this->updateTimeDozing();

  this->posX = this->byDefPosX;
  this->posY = this->byDefPosY;

  this->graph.fillScreen(RGB565_BLACK);
}

// 
void 
Spark::reset(void)
{
  this->etouch->delEvent(this->BTN_REACTION_TOUCH);
}

// 
void 
Spark::view(TouchData td)
{
  if (this->state == this->STATE_SPARK_EXPECTATION)
  {
    if (td.type == EVENT_CLICK)
    {
      this->state = this->STATE_SPARK_REACTION_TOUCH;
      this->resetCountsForLED();
    }

    if (this->startTimeAnim  == 0 && 
        this->startTimeMove  == 0 && 
        this->startTimePause == 0 && 
        this->countMoments   == 0)
    {
      if (getTime() >= updateVarStartTime(this->stateChangeTime, 
                                          this->STT_STATE_CHANGE_TIME))
      {
        this->state = this->STATE_SPARK_GAME_OFFER;
        this->resetTimersAMPI();
        this->resetCountsForLED();
      }

      if (getTime() >= updateVarStartTime(this->startTimeDozing, 
                                          this->STT_START_TIME_DOZING))
      {
        this->state = this->STATE_SPARK_DOZING;
        this->resetTimersAMPI();
        this->resetCountsForLED();
      }
    }
  }

     if (this->state == this->STATE_SPARK_POWER_ON)       this->statePowerOn();
else if (this->state == this->STATE_SPARK_EXPECTATION)    this->stateExpectation();
else if (this->state == this->STATE_SPARK_REACTION_TOUCH) this->stateReactionTouch(td);
else if (this->state == this->STATE_SPARK_SURPRISED)      this->stateSurprised();
else if (this->state == this->STATE_SPARK_GAME_OFFER)     this->stateGameOffer();
else if (this->state == this->STATE_SPARK_DOZING)         this->stateDozing(td);

  // if (td.type == EVENT_CLICK)
  // {
  //   JsonDocument sprites = this->getImgDozing();
  //   this->graph.drawRect({}, sprites[this->countFrames++], 2, this->byDefPosX, 0);
  // 
  //   if (this->countFrames >= sprites.size())
  //     this->countFrames = 0;
  // }
}

// 
void 
Spark::statePowerOn(void)
{
  this->animationLED(0.01, true, {{255,191,64}});

  // if (this->countMoments == 0)
  //   this->movement(1, 10, this->getImgStaticHead(), true, -6);

  // else if (this->countMoments == 1)
  //   this->animation(2, 1.4, 0.35, this->getImgBlinking());

  // else if (this->countMoments == 2)
  //   this->animation(3, 2, 0.5, this->getImgLooksAround());

  // else if (this->countMoments == 3)
  //   this->pause(4, 2);

  if (this->countMoments == 0)
    this->movement(5, 5, this->getImgStaticTail(), false, 10);

  else if (this->countMoments == 5)
  {
    this->posX -= 55;
    this->countMoments = 6;
  }

  else if (this->countMoments == 6)
    this->movement(7, 5, this->getImgStaticTail(), true, -5, 'Y',0,0,20);

  else if (this->countMoments == 7)
    this->animation(8, 4, 0.28, this->getImgTailIsMoving(), false);

  // else if (this->countMoments == 8)
  //   this->pause(9, 0.5);

  // else if (this->countMoments == 9)
  //   this->movement(10, 5, this->sprites, false, 10);

  // else if (this->countMoments == 10)
  // {
  //   this->posX = this->byDefPosX;
  //   this->countMoments = 11;
  // }

  // else if (this->countMoments == 11)
  // {
  //   this->countFrames = 0;
  //   this->movement(12, 5, this->getImgStaticHead(), true, -10);
  // }

  // else if (this->countMoments == 12)
  // {
  //   this->countMoments = 0;
  //   this->state        = this->STATE_SPARK_EXPECTATION;
  //   this->resetTimersAMPI();
  //   this->resetCountsForLED();
  //   this->updateTimePauseMoments();
  // }
}

// 
void 
Spark::stateExpectation(void)
{
  this->animationLED(0.02, true, {{95,150,145}}, {{1,1}}, 0.5);

  if (getTime() >= updateVarStartTime(this->startTime, this->STT_START_TIME))
  {
    if (this->randomAction == V_NULL)
    {
      this->randomAction = (short)random(0, 5);
      this->randomPause  = (short)random(25, 40);
    }
    else
    {
      bool b = false;
      switch(this->randomAction)
      {
        // двигает ушами
        case 0:
        {
          if (this->countMoments == 0)
            this->animation(1, 1.2, 0.3, this->getImgMovesEars());

          else if (this->countMoments == 1) b = true;

          break;
        }
        
        // двигает хвостом
        case 1:
        {
          if (this->countMoments == 0)
            this->movement(2, 5, this->getImgStaticHead(), false, 10);

          else if (this->countMoments == 2)
          {
            this->posX -= 55;
            this->countMoments = 3;
          }

          else if (this->countMoments == 3)
            this->movement(4, 5, this->getImgStaticTail(), true, -5, 'Y',0,0,20);

          else if (this->countMoments == 4)
            this->animation(5, 4, 0.28, this->getImgTailIsMoving(), false);

          else if (this->countMoments == 5)
            this->pause(6, 0.5);

          else if (this->countMoments == 6)
            this->movement(7, 5, this->sprites, false, 10);

          else if (this->countMoments == 7)
          {
            this->posX += 55;
            this->countMoments = 8;
          }

          else if (this->countMoments == 8)
          {
            this->countFrames = 0;
            this->movement(9, 5, this->getImgStaticHead(), true, -10);
          }

          else if (this->countMoments == 9) b = true;

          break;
        }

        // моргает
        case 2:
        {
          if (this->countMoments == 0)
            this->animation(1, 1.2, 0.3, this->getImgBlinking());

          else if (this->countMoments == 1) b = true;

          break;
        }

        // выглядывает cправа
        case 3:
        {
          if (this->countMoments == 0)
            this->movement(1, 5, this->getImgStaticHead(), false, 10);

          else if (this->countMoments == 1)
            this->pause(2, 1.5);

          else if (this->countMoments == 2)
          {
            this->countMoments = 3;
            this->posX         = DISPLAY_WIDTH + 64 * 2;
            this->posY         = 0;
          }

          else if (this->countMoments == 3)
            this->movement(
              4, 5, this->getImgStaticPeeksOut('L'), true, -10, 'X', DISPLAY_WIDTH-10);
          
          else if (this->countMoments == 4)
            this->pause(5, 1.5);

          else if (this->countMoments == 5)
            this->movement(
              6, 5, this->getImgStaticPeeksOut('L'), false, 10, 'X', 0, DISPLAY_WIDTH+64*2);

          else if (this->countMoments == 6)
          {
            this->countMoments = 7;
            this->posX         = this->byDefPosX;
            this->posY         = this->byDefPosY;
          }

          else if (this->countMoments == 7)
            this->movement(8, 5, this->getImgStaticHead());

          else if (this->countMoments == 8) b = true;

          break;
        }

        // выглядывает слева
        case 4:
        {
          if (this->countMoments == 0)
            this->movement(1, 5, this->getImgStaticHead(), false, 10);

          else if (this->countMoments == 1)
            this->pause(2, 1.5);

          else if (this->countMoments == 2)
          {
            this->countMoments = 3;
            this->posX         = 64;
            this->posY         = 0;
          }

          else if (this->countMoments == 3)
            this->movement(
              4, 5, this->getImgStaticPeeksOut('R'), false, 10, 'X', 0, 64*3+10);
          
          else if (this->countMoments == 4)
            this->pause(5, 1.5);

          else if (this->countMoments == 5)
            this->movement(
              6, 5, this->getImgStaticPeeksOut('R'), true, -10, 'X', 0, -64*3);

          else if (this->countMoments == 6)
          {
            this->countMoments = 7;
            this->posX         = this->byDefPosX;
            this->posY         = this->byDefPosY;
          }

          else if (this->countMoments == 7)
            this->movement(8, 5, this->getImgStaticHead());

          else if (this->countMoments == 8) b = true;

          break;
        }
      }

      if (b)
      {
        this->resetTimersAMPI();
        this->countMoments = 0;
        this->randomAction = -1;
        this->startTime    = getTime(this->randomPause);
      }
    }
  }
}

// 
void 
Spark::stateReactionTouch(TouchData td)
{
  if (this->checkCountLED())
    setColorLED();

  if (td.type == EVENT_CLICK)
  {
    this->animationLED(0.2, false, {{0,255,0}});

    if (getTime() - updateVarStartTime(this->timeMark, 
                                       this->STT_TIME_MARK) <= 0.5f)
    { 
      this->countQuickTaps++;
    }
    else 
      this->countQuickTaps = 0;

    this->timeMark      = getTime();
    this->targetY       = td.y;
    this->posX          = td.x + 65;
    this->posY          = DISPLAY_HEIGHT;
    this->countMoments  =  1;
    this->randomAction  = V_NULL;
    this->resetTimersAMPI();
  }

  if (this->countQuickTaps >= 15)
  {
    this->posX           = this->byDefPosX;
    this->countQuickTaps = this->countMoments = this->posY = 0;
    this->state          = this->STATE_SPARK_SURPRISED;
    this->resetCountsForLED();
    this->resetTimersAMPI();
    return;
  }

  if (this->countMoments == 1)
  {
    this->movement(
      2, 5, this->getImgMovingPaw(), true, -50, 'Y', 0, 
      DISPLAY_WIDTH, this->targetY-50);
  }

  else if (this->countMoments == 2)
    this->pause(3, 0.5);

  else if (this->countMoments == 3)
    this->movement(4, 5, this->getImgMovingPaw(), false, 50, 'Y',0,0,0, DISPLAY_HEIGHT+50);

  else if (this->countMoments == 4)
  {
    this->posX         = this->byDefPosX;
    this->posY         = 0;
    this->countMoments = 5;
  }

  else if (this->countMoments == 5)
    this->pause(6, 0.5);

  else if (this->countMoments == 6)
    this->animation(7, 0.1, 0, this->getImgStaticHead());

  else if (this->countMoments == 7)
  {
    this->state        = this->STATE_SPARK_EXPECTATION;
    this->countMoments = 0;

    this->resetCountsForLED();
    this->resetTimersAMPI();
    this->updateTimePauseMoments();
    this->updateTimeChangeState();
    this->updateTimeDozing();
  }
}

// 
void 
Spark::stateSurprised(void)
{
  this->animationLED(CLS_TM_MINUTE, false, {{255,255,0}});

  if (this->countMoments == 0)
    this->animation(1, 0.5, 1, this->getImgStaticSurprisedHead(), true, 0);

  else if (this->countMoments == 1)
    pause(2, 3);
  
  else if (this->countMoments == 2)
    this->animation(3, 0.5, 1, this->getImgStaticHead(), true, 0);

  else if (this->countMoments == 3)
  {
    this->countMoments = 0;
    this->state        = this->STATE_SPARK_EXPECTATION;

    this->resetTimersAMPI();
    this->resetCountsForLED();
    this->updateTimePauseMoments();
    this->updateTimeChangeState();
    this->updateTimeDozing();
  }
}

// 
void 
Spark::stateGameOffer(void)
{
  this->animationLED(CLS_TM_MINUTE, false, {{128,0,128}});

  if (this->countMoments == 0)
  {
    this->posY         = DISPLAY_HEIGHT;
    this->countMoments = 1;
  }

  else if (this->countMoments == 1)
    this->movement(2, 5, this->getImgStaticHead(), true, -10, 'Y',0,0,DISPLAY_HEIGHT-130);

  else if (this->countMoments == 2)
  {
    this->countMoments = 3;
    this->graph.print("ПО-ИГРАЙ СО МНОЙ!", 2, 65, 25, {{255,255,255}});
  }

  else if (this->countMoments == 3)
    this->pause(4, 10);

  else if (this->countMoments == 4)
    this->movement(5, 5, this->getImgStaticHead(), false, 10, 'Y',0,0,0,DISPLAY_HEIGHT+30);

  else if (this->countMoments == 5)
  {
    this->posY = 0;
    this->animation(6, 0.1, 0, this->getImgStaticHead());
  }

  else if (this->countMoments == 6)
  {
    this->countMoments = 0;
    this->state        = this->STATE_SPARK_EXPECTATION;
    
    this->resetTimersAMPI();
    this->resetCountsForLED();
    this->updateTimePauseMoments();
    this->updateTimeChangeState(4);
  }
}

// 
void 
Spark::stateDozing(TouchData td)
{
  if (td.type == EVENT_CLICK)
  {
    this->state        = this->STATE_SPARK_SURPRISED;
    this->posY        += 70;
    this->countMoments = 0;

    this->resetCountsForLED();
    this->resetTimersAMPI();
    setBacklight();
  }

  else if (this->countMoments == 0)
  {
    this->posY -= 70;
    this->countMoments = 1;
  }

  else if (this->countMoments == 1)
    this->animation(2, 18, 6, this->getImgFallsSleep());

  else if (this->countMoments == 2)
  {
    setBacklight(16);
    this->countMoments = 3;
  }

  else if (this->countMoments == 3)
  {
    this->animationLED(0.02, true, {{70,90,120}}, {{1,3}});
    this->animation(3, 6, 3, this->getImgDozing());
  }
}

// 
void 
Spark::resetTimersAMPI(void)
{
  this->startTime      = this->startTimeAnim = this->startTimeMove = 
  this->startTimePause = this->startTimeI        = 0;
}

// 
void 
Spark::resetCountsForLED(void)
{
  this->animLED.reset();
}

// 
void 
Spark::updateTimePauseMoments(void)
{
  this->startTime = getTime(this->pauseMoments);
}

// 
void 
Spark::updateTimeChangeState(short n)
{
  this->stateChangeTime = getTime(CLS_TM_MINUTE * n);
}

// 
void 
Spark::updateTimeDozing(short n)
{
  this->startTimeDozing = getTime(CLS_TM_MINUTE * n);
}

// 
void 
Spark::pause(short nm, float st)
{
  if (this->startTimePause == 0)
    this->startTimePause = getTime(st);
  
  if (getTime() >= updateVarStartTime(this->startTimePause, 
                                      this->STT_START_TIME_PAUSE))
  {
    this->startTimePause = 0;
    this->countMoments   = nm;
  }
}

// 
void 
Spark::movement(short nm, float st, std::vector<Glyph_uint16> sprites, 
                bool b, short offset, char axis, 
                short minX, short maxX, short minY, short maxY)
{
  if (this->startTimeMove == 0)
    this->startTimeMove = getTime(st);

  if (getTime() < updateVarStartTime(this->startTimeMove, 
                                     this->STT_START_TIME_MOVE))
  {
    if (this->countFrames < sprites.size())
    {
      if (axis == 'Y')
        this->posY += offset;

      if (axis == 'X')
        this->posX += offset;

      short y = this->posY;
      short x = this->posX;

      if (b)
      {
        if (axis == 'Y')
          this->posY = y = (y < minY ? minY : y);

        else if (axis == 'X')
          this->posX = x = (x < minX ? minX : x);
      }
      else
      {
        if (axis == 'Y')
          this->posY = y = (y > maxY ? maxY : y);
        
        else if (axis == 'X')
          this->posX = x = (x > maxX ? maxX : x);
      }

      if (axis == 'Y' && (b && y >= minY || !b && y <= maxY) || 
          axis == 'X' && (b && x >= minX || !b && x <= maxX))
      {
        this->graph.drawRect({}, sprites[this->countFrames], 3, x, y);
      }
      
      if (!(axis == 'Y' && (b && y > minY || !b && y < maxY) || 
            axis == 'X' && (b && x > minX || !b && x < maxX)))
      {
        this->startTimeMove = getTime();
      }
    }
  }
  else
  {
    this->startTimeMove = 0;
    this->countMoments  = nm;
  }
}

// 
void 
Spark::animation(short nm, float st, float ci, 
                 std::vector<Glyph_uint16> sprites, 
                 bool clearCountFrames, short i, short scale) 
{
  if (this->startTimeAnim == 0)
    this->startTimeAnim = getTime(st);  

  if (getTime() < updateVarStartTime(this->startTimeAnim, 
                                     this->STT_START_TIME_ANIM))
  {
    if (getTime() >= updateVarStartTime(this->startTimeI, 
                                        this->STT_START_TIME_I))
    {
      this->startTimeI = getTime(ci);

      if (this->countFrames >= sprites.size()) 
        this->countFrames = 0;

      if (this->countFrames < sprites.size())
      {
        short x = this->posX;
        short y = this->posY;

        this->graph.drawRect({}, sprites[this->countFrames], scale, x, y);
        this->countFrames += i;
      }
    }
  }
  else
  {
    this->startTimeAnim = this->startTimeI = 0;
    this->countMoments  = nm;
    this->countFrames   = (clearCountFrames ? 0 : this->countFrames-1);
  }
}

// 
void 
Spark::animationLED(
  short ci, bool bState, 
  std::vector<std::vector<float>> rgb, 
  std::vector<std::vector<float>> listPause, 
  float pause, short step)
{
  this->animLED.animationLED(ci, bState, rgb, listPause, pause, step);
}

// 
bool 
Spark::checkCountLED(void)
{
  return this->animLED.checkCountLED();
}

// 
std::vector<Glyph_uint16> 
Spark::getFrames(String path, String name)
{
#if SERIAL_DEBUG
  printMemory();
  float oldTime = getTime();
#endif

  std::vector<Glyph_uint16> sprites = readFileGlyph(path);

#if SERIAL_DEBUG
  oldTime = updateVarStartTime(oldTime, this->STT_LOADING_TIME);
  float n = getTime() - oldTime;
  this->loadingTime = n * (n<0?-1:1);
  printMemory();
#endif

  if (sprites.empty())
  {
#if SERIAL_DEBUG
    Serial.printf("Не получилось прочитать JSON файл для ф-ии %s\n", name.c_str());
#endif
  }
  return sprites;
}

// статическая голова 
std::vector<Glyph_uint16> 
Spark::getImgStaticHead(void)
{
  if (this->sprites.empty() || this->typeSprites != this->T_SPRITE_STATIC_HEAD)
  {
    String path       = ROOT_DIR + this->dirImg + this->fileStaticHead;
    this->sprites     = this->getFrames(path, "getImgStaticHead");
    this->typeSprites = this->T_SPRITE_STATIC_HEAD;
  }

  return this->sprites;
}

// удивленная статичная голова
std::vector<Glyph_uint16> 
Spark::getImgStaticSurprisedHead(void)
{
  if (this->sprites.empty() || this->typeSprites != this->T_SPRITE_STATIC_SURPRISED_HEAD)
  {
    String path       = ROOT_DIR + this->dirImg + this->fileStaticSurprisedHead;
    this->sprites     = this->getFrames(path, "getImgStaticSurprisedHead");
    this->typeSprites = this->T_SPRITE_STATIC_SURPRISED_HEAD;
  }

  return this->sprites;
}

// статический хвост
std::vector<Glyph_uint16> 
Spark::getImgStaticTail(void)
{
  if (this->sprites.empty() || this->typeSprites != this->T_SPRITE_STATIC_TAIL)
  {
    short n;
    Glyph_uint16 tmp;
    String path = ROOT_DIR + this->dirImg + this->fileTailIsMoving;
    
    this->sprites     = this->getFrames(path, "getImgStaticTail");
    this->typeSprites = this->T_SPRITE_STATIC_TAIL;

    n   = random(0, this->sprites.size());
    tmp = this->sprites[n];

    this->sprites.clear();
    this->sprites.push_back(tmp);
  }

  return this->sprites;
}

// выглядывает слева/справа
std::vector<Glyph_uint16> 
Spark::getImgStaticPeeksOut(char lr)
{
  if (this->sprites.empty() || this->typeSprites != this->T_SPRITE_STATIC_PEEKS_OUT)
  {
    String path       = ROOT_DIR + this->dirImg + this->fileStaticPeeksOut;
    this->sprites     = this->getFrames(path, "getImgStaticPeeksOut");
    this->typeSprites = this->T_SPRITE_STATIC_PEEKS_OUT;
  }

  std::vector<Glyph_uint16> tmp;
  tmp.push_back(lr == 'L' ? this->sprites[0] : this->sprites[1]);

  return this->sprites;
}

// двигающаяся лапа
std::vector<Glyph_uint16> 
Spark::getImgMovingPaw(void)
{
  if (this->sprites.empty() || this->typeSprites != this->T_SPRITE_MOVING_PAW)
  {
    String path       = ROOT_DIR + this->dirImg + this->fileMovingPaw;
    this->sprites     = this->getFrames(path, "getImgStaticPaw");
    this->typeSprites = this->T_SPRITE_MOVING_PAW;
  }

  return this->sprites;
}

// моргает глазами
std::vector<Glyph_uint16> 
Spark::getImgBlinking(void)
{
  if (this->sprites.empty() || this->typeSprites != this->T_SPRITE_BLINKING)
  {
    String path       = ROOT_DIR + this->dirImg + this->fileBlinking;
    this->sprites     = this->getFrames(path, "getImgBlinking");
    this->typeSprites = this->T_SPRITE_BLINKING;
  }

  return this->sprites;
}

// осматривается по сторонам
std::vector<Glyph_uint16> 
Spark::getImgLooksAround()
{
  if (this->sprites.empty() || this->typeSprites != this->T_SPRITE_LOOKS_AROUND)
  {
    String path       = ROOT_DIR + this->dirImg + this->fileLooksAround;
    this->sprites     = this->getFrames(path, "getImgLooksAround");
    this->typeSprites = this->T_SPRITE_LOOKS_AROUND;
  }

  return this->sprites;
}

// хвост шевелится
std::vector<Glyph_uint16> 
Spark::getImgTailIsMoving(void)
{
  if (this->sprites.empty() || this->typeSprites != this->T_SPRITE_TAIL_IS_MOVING)
  {
    String path       = ROOT_DIR + this->dirImg + this->fileTailIsMoving;
    this->sprites     = this->getFrames(path, "getImgTailIsMoving");
    this->typeSprites = this->T_SPRITE_TAIL_IS_MOVING;
  }

  return this->sprites;
}

// двигает ушами
std::vector<Glyph_uint16> 
Spark::getImgMovesEars(void)
{
  if (this->sprites.empty() || this->typeSprites != this->T_SPRITE_MOVES_EARS)
  {
    String path       = ROOT_DIR + this->dirImg + this->fileMovesEars;
    this->sprites     = this->getFrames(path, "getImgMovesEars");
    this->typeSprites = this->T_SPRITE_MOVES_EARS;
  }

  return this->sprites;
}

// засыпает
std::vector<Glyph_uint16> 
Spark::getImgFallsSleep(void)
{
  if (this->sprites.empty() || this->typeSprites != this->T_SPRITE_FALLS_SLEEP)
  {
    String path       = ROOT_DIR + this->dirImg + this->fileFallsSleep;
    this->sprites     = this->getFrames(path, "getImgFallsSleep");
    this->typeSprites = this->T_SPRITE_FALLS_SLEEP;
  }

  return this->sprites;
}

// спит
std::vector<Glyph_uint16> 
Spark::getImgDozing(void)
{
  if (this->sprites.empty() || this->typeSprites != this->T_SPRITE_DOZING)
  {
    String path       = ROOT_DIR + this->dirImg + this->fileDozing;
    this->sprites     = this->getFrames(path, "getImgDozing");
    this->typeSprites = this->T_SPRITE_DOZING;
  }

  return this->sprites;
}
