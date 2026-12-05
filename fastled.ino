#include <FastLED.h>

// Настройка пинов
#define LED_PIN     6
#define NUM_LEDS    8
#define ENC_CLK     2
#define ENC_DT      3
#define ENC_SW      4
#define BTN_LEFT    7
#define BTN_RIGHT   8

// Настройка времени удержания
#define LONG_PRESS_MS      1500 // 1.5 сек для смены цвета/алгоритма
#define DUAL_LONG_PRESS_MS 3000 // 3.0 сек для активации SOS

CRGB leds[NUM_LEDS];

// Палитра ярких основных и смешанных цветов
const CRGB colors[] = {
  CRGB::Red,      // 0: Красный
  CRGB::OrangeRed,// 1: Оранжевый
  CRGB::Yellow,   // 2: Желтый
  CRGB::Green,    // 3: Зеленый
  CRGB::Cyan,     // 4: Голубой
  CRGB::Blue,     // 5: Синий
  CRGB::Magenta,  // 6: Пурпурный
  CRGB::White     // 7: Белый
};
const int numColors = sizeof(colors) / sizeof(colors[0]);

// Состояния системы
// 0: Статика
// 1: Бегущая Вправо, 2: Бегущая Влево, 3: Пламя, 4: Мигалка, 5: Стробоскоп, 6: Радуга
// 7: Сканер KITT, 8: Дыхание, 9: Столкновение, 10: Светлячки, 11: SOS
int currentMode = 0; 
const int totalModes = 12;

int colorIndex = 0;
int brightness = 150;      // Яркость (10 - 255)
int animSpeed = 50;        // Скорость анимации (5 - 100)
int policeSubMode = 0;     // Вариант мигалки (0 или 1)

// Переменные для энкодера
int lastClkState;
bool lastEncBtnState = HIGH;
unsigned long lastEncPressTime = 0;

// Переменные для сенсорных кнопок
bool leftBtnState = LOW, lastLeftBtnState = LOW;
unsigned long leftPressTime = 0;
bool leftActionHandled = false;

bool rightBtnState = LOW, lastRightBtnState = LOW;
unsigned long rightPressTime = 0;
bool rightActionHandled = false;

// Переменные для одновременного удержания двух кнопок
unsigned long dualPressTime = 0;
bool dualPressActive = false;
bool dualActionHandled = false;

// Таймеры и переменные для анимаций
unsigned long lastAnimUpdate = 0;
int animStep = 0;
int animDir = 1;
uint8_t hue = 0;
uint8_t breathPhase = 0;

// Последовательность SOS в условных единицах времени (1 = точка, 3 = тире)
// Четные индексы (0, 2, 4...) — диоды горят, нечетные — пауза
const uint8_t sosPattern[] = {
  1, 1, 1, 1, 1, 3, // S (три точки и пауза после буквы)
  3, 1, 3, 1, 3, 3, // O (три тире и пауза после буквы)
  1, 1, 1, 1, 1, 7  // S (три точки и длинная пауза в конце слова)
};
const int sosLen = sizeof(sosPattern) / sizeof(sosPattern[0]);

void setup() {
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(brightness);

  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);
  
  pinMode(BTN_LEFT, INPUT);
  pinMode(BTN_RIGHT, INPUT);

  lastClkState = digitalRead(ENC_CLK);
}

void loop() {
  handleButtons();
  handleEncoder();
  runAnimation();
}

// Обработка вращения и нажатия энкодера
void handleEncoder() {
  int clkState = digitalRead(ENC_CLK);
  if (clkState != lastClkState && clkState == LOW) {
    int direction = (digitalRead(ENC_DT) != clkState) ? 1 : -1;
    bool anyBtnPressed = (leftBtnState == HIGH || rightBtnState == HIGH);

    if (currentMode == 0 || anyBtnPressed) {
      brightness = constrain(brightness + (direction * 15), 10, 255);
      FastLED.setBrightness(brightness);
      
      if (leftBtnState == HIGH) leftActionHandled = true;
      if (rightBtnState == HIGH) rightActionHandled = true;
    } else {
      animSpeed = constrain(animSpeed + (direction * 5), 5, 100);
    }
  }
  lastClkState = clkState;

  bool encBtnState = digitalRead(ENC_SW);
  if (encBtnState == LOW && lastEncBtnState == HIGH && (millis() - lastEncPressTime > 250)) {
    lastEncPressTime = millis();
    if (currentMode != 0) {
      currentMode = 0;
    } else {
      colorIndex = (colorIndex + 1) % numColors;
    }
  }
  lastEncBtnState = encBtnState;
}

// Обработка сенсорных кнопок
void handleButtons() {
  leftBtnState = digitalRead(BTN_LEFT);
  rightBtnState = digitalRead(BTN_RIGHT);

  // Фиксация начала нажатия каждой кнопки
  if (leftBtnState == HIGH && lastLeftBtnState == LOW) {
    leftPressTime = millis();
    leftActionHandled = false;
  }
  if (rightBtnState == HIGH && lastRightBtnState == LOW) {
    rightPressTime = millis();
    rightActionHandled = false;
  }

  // --- ПРОВЕРКА ОДНОВРЕМЕННОГО ЗАЖАТИЯ ДВУХ КНОПОК (3 СЕК) ---
  if (leftBtnState == HIGH && rightBtnState == HIGH) {
    if (!dualPressActive) {
      dualPressActive = true;
      dualPressTime = millis();
      dualActionHandled = false;
    }
    // Блокируем одиночное удержание на 1.5 сек, пока зажаты обе кнопки
    leftActionHandled = true;
    rightActionHandled = true;

    if (!dualActionHandled && (millis() - dualPressTime >= DUAL_LONG_PRESS_MS)) {
      currentMode = 11; // Включаем режим SOS
      resetModeDefaults();
      colorIndex = 0;   // Красный цвет по умолчанию для SOS
      dualActionHandled = true;
    }
  } else {
    dualPressActive = false;
  }

  // --- ОДИНОЧНОЕ УДЕРЖАНИЕ (1.5 СЕК) ---
  if (leftBtnState == HIGH && rightBtnState == LOW && !leftActionHandled && (millis() - leftPressTime >= LONG_PRESS_MS)) {
    handleLongPress();
    leftActionHandled = true;
  }
  if (rightBtnState == HIGH && leftBtnState == LOW && !rightActionHandled && (millis() - rightPressTime >= LONG_PRESS_MS)) {
    handleLongPress();
    rightActionHandled = true;
  }

  // --- КОРОТКОЕ НАЖАТИЕ (ПРИ ОТПУСКАНИИ) ---
  if (leftBtnState == LOW && lastLeftBtnState == HIGH) {
    if (!leftActionHandled && (millis() - leftPressTime > 50)) {
      currentMode--;
      if (currentMode < 1) currentMode = totalModes - 1;
      resetModeDefaults();
    }
  }
  if (rightBtnState == LOW && lastRightBtnState == HIGH) {
    if (!rightActionHandled && (millis() - rightPressTime > 50)) {
      currentMode++;
      if (currentMode >= totalModes) currentMode = 1;
      resetModeDefaults();
    }
  }

  lastLeftBtnState = leftBtnState;
  lastRightBtnState = rightBtnState;
}

// Сброс параметров при входе в новый режим
void resetModeDefaults() {
  animStep = 0;
  animDir = 1;
  breathPhase = 0;
  lastAnimUpdate = 0; // Чтобы анимация стартовала мгновенно
  FastLED.clear();
  if (currentMode == 5) {
    colorIndex = 7; // Белый цвет по умолчанию для стробоскопа
  }
}

// Действие при удержании одной кнопки 1.5 секунды
void handleLongPress() {
  // Режимы со сменой цвета: Бегущие (1, 2), Стробоскоп (5), Сканер (7), Дыхание (8), Светлячки (10), SOS (11)
  if (currentMode == 1 || currentMode == 2 || currentMode == 5 || 
      currentMode == 7 || currentMode == 8 || currentMode == 10 || currentMode == 11) {
    colorIndex = (colorIndex + 1) % numColors;
  } else if (currentMode == 4) {
    policeSubMode = (policeSubMode + 1) % 2;
    animStep = 0;
  }
}

// Отрисовка эффектов
void runAnimation() {
  unsigned long currentMillis = millis();
  int delayTime = map(animSpeed, 5, 100, 280, 12);

  if (currentMode == 0) {
    fill_solid(leds, NUM_LEDS, colors[colorIndex]);
    FastLED.show();
    return;
  }

  // Для режима SOS используется собственная длительность шагов (точка/тире/пауза)
  if (currentMode == 11) {
    int unitTime = map(animSpeed, 5, 100, 350, 50); // Базовая длительность одной "точки"
    unsigned long stepDuration = (unsigned long)sosPattern[animStep] * unitTime;

    if (currentMillis - lastAnimUpdate < stepDuration) return;
    lastAnimUpdate = currentMillis;

    if (animStep % 2 == 0) {
      fill_solid(leds, NUM_LEDS, colors[colorIndex]); // Вспышка
    } else {
      FastLED.clear(); // Пауза
    }
    FastLED.show();
    animStep = (animStep + 1) % sosLen;
    return;
  }

  if (currentMillis - lastAnimUpdate < delayTime) return;
  lastAnimUpdate = currentMillis;

  switch (currentMode) {
    case 1: // Бегущая строка слева направо
      FastLED.clear();
      leds[animStep] = colors[colorIndex];
      animStep = (animStep + 1) % NUM_LEDS;
      break;

    case 2: // Бегущая строка справа налево
      FastLED.clear();
      leds[NUM_LEDS - 1 - animStep] = colors[colorIndex];
      animStep = (animStep + 1) % NUM_LEDS;
      break;

    case 3: // Эффект пламени
      for (int i = 0; i < NUM_LEDS; i++) {
        uint8_t flicker = random(150, 255);
        leds[i] = CRGB(flicker, flicker / random(3, 6), 0);
      }
      break;

    case 4: // Мигалка красно-синяя
      FastLED.clear();
      if (policeSubMode == 0) {
        if (animStep % 2 == 0) {
          for (int i = 0; i < 4; i++) leds[i] = CRGB::Red;
        } else {
          for (int i = 4; i < 8; i++) leds[i] = CRGB::Blue;
        }
        animStep++;
      } else {
        if (animStep == 0 || animStep == 2) {
          for (int i = 4; i < 8; i++) leds[i] = CRGB::Blue;
        } else if (animStep == 4 || animStep == 6) {
          for (int i = 0; i < 4; i++) leds[i] = CRGB::Red;
        }
        animStep = (animStep + 1) % 8;
      }
      break;

    case 5: // Стробоскоп
      if (animStep % 2 == 0) {
        fill_solid(leds, NUM_LEDS, colors[colorIndex]);
      } else {
        FastLED.clear();
      }
      animStep++;
      break;

    case 6: // Радуга
      fill_rainbow(leds, NUM_LEDS, hue, 32);
      hue += 5;
      break;

    case 7: // Сканер KITT
      fadeToBlackBy(leds, NUM_LEDS, 110);
      leds[animStep] = colors[colorIndex];
      animStep += animDir;
      if (animStep >= NUM_LEDS - 1 || animStep <= 0) {
        animDir = -animDir;
      }
      break;

    case 8: // Дыхание
      {
        uint8_t breath = sin8(breathPhase);
        CRGB c = colors[colorIndex];
        c.nscale8_video(breath);
        fill_solid(leds, NUM_LEDS, c);
        breathPhase += 8;
      }
      break;

    case 9: // Столкновение двух огней
      FastLED.clear();
      if (animStep == 4) {
        leds[3] = CRGB::White;
        leds[4] = CRGB::White;
        animStep = 0;
        animDir = 1;
      } else {
        leds[animStep] = CRGB::Red;
        leds[NUM_LEDS - 1 - animStep] = CRGB::Blue;
        animStep++;
      }
      break;

    case 10: // Светлячки
      fadeToBlackBy(leds, NUM_LEDS, 60);
      if (random(10) < 4) {
        int pos = random(NUM_LEDS);
leds[pos] = colors[colorIndex];
}
break;
}
FastLED.show();
}
