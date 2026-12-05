# 💡 Адресный RGB-светильник на Arduino Nano (WS2812B)

Прошивка и схема сборки компактного настольного или портативного RGB-светильника на базе **Arduino Nano** и линейки из **8 адресных светодиодов WS2812B**. Управление реализовано с помощью энкодера и двух сенсорных кнопок.

---

## 🛠 Необходимые компоненты
<img width="427" height="320" alt="image" src="https://github.com/user-attachments/assets/446e8631-6bec-44b4-bf8a-a076765bf8dd" />

* **Микроконтроллер:** Arduino Nano (ATmega328P, Old Bootloader) с разъемом Type-C / Mini-USB
* **Светодиодный модуль:** Линейка или кольцо на 8 адресных светодиодов (WS2812B)
* **Энкодер:** Поворотный энкодер с кнопкой (например, KY-040)
* **Кнопки:** 2 емкостные сенсорные кнопки (TTP223) — располагаются слева и справа от энкодера
* **Дополнительно:** Резистор 220–470 Ом (на линию данных светодиодов), провода, кабель питания Type-C

---

## 🔌 Схема подключения (Распиновка)

Питание на все модули подается от пина **5V** платы Arduino.

| Компонент | Контакт модуля | Пин Arduino | Примечание |
| :--- | :--- | :--- | :--- |
| **Светодиоды (WS2812B)** | VCC / 5V | `5V` | Общее питание 5 В |
| | GND | `GND` | Общий минус |
| | DIN / IN | `D6` | Рекомендуется резистор 220–470 Ом в разрыв |
| **Энкодер (KY-040)** | CLK (S1) | `D2` | Аппаратное прерывание |
| | DT (S2) | `D3` | Направление вращения |
| | SW (Key) | `D4` | Кнопка энкодера |
| | + / VCC | `5V` | Питание подтяжки |
| | GND | `GND` | Общий минус |
| **Левая кнопка (TTP223)** | I/O (OUT) | `D7` | Сенсорная кнопка (активный уровень HIGH) |
| | VCC | `5V` | Питание |
| | GND | `GND` | Общий минус |
| **Правая кнопка (TTP223)** | I/O (OUT) | `D8` | Сенсорная кнопка (активный уровень HIGH) |
| | VCC | `5V` | Питание |
| | GND | `GND` | Общий минус |

---

## 🎮 Управление
<img width="427" height="320" alt="image" src="https://github.com/user-attachments/assets/fe7c936c-fa2a-46c2-851d-b1a78a0ee46a" />

Устройство включается сразу при подаче питания в **Режиме 0 (Однотонное свечение)**.

### Энкодер
* **Поворот влево / вправо:**
  * В *однотонном режиме* — плавная регулировка **яркости**.
  * В *режимах анимации* — изменение **скорости** эффекта.
* **Короткое нажатие:**
  * В *однотонном режиме* — смена цвета по кругу (Красный, Оранжевый, Желтый, Зеленый, Голубой, Синий, Пурпурный, Белый).
  * Из *любой анимации* — мгновенный возврат в однотонный режим.

### Сенсорные кнопки (Левая и Правая)
* **Короткое нажатие (Левая / Правая):** переключение режимов анимации назад / вперед по кругу.
* **Удержание любой одной кнопки (1,5 сек):**
  * Смена цвета в поддерживаемых режимах (*Бегущая строка, Стробоскоп, Сканер, Дыхание, Светлячки, SOS*).
  * В режиме *«Мигалка»* — переключение алгоритма вспышек.
* **Удержание любой одной кнопки + поворот энкодера:** изменение **общей яркости** прямо во время работы любой анимации.
* **Одновременное зажатие обеих кнопок (3 сек):** экстренный запуск режима **SOS** из любого состояния.

---

## ✨ Режимы работы
<img width="427" height="320" alt="image" src="https://github.com/user-attachments/assets/488532c0-0cd9-45a2-af30-1bb21cea296f" />

0. **Однотонный свет** — статичное свечение выбранным цветом.
1. **Бегущая строка (Вправо)** — огонек бежит от 1-го к 8-му диоду *(настраивается цвет)*.
2. **Бегущая строка (Влево)** — огонек бежит от 8-го к 1-му диоду *(настраивается цвет)*.
3. **Эффект пламени** — случайное теплое мерцание в красно-оранжевом спектре.
4. **Мигалка (Полиция)** — 2 алгоритма красно-синих спецсигналов (попеременное мигание половин / двойные стробоскопические вспышки).
5. **Стробоскоп** — резкие вспышки на всю линейку, по умолчанию белый цвет *(настраивается цвет)*.
6. **Радуга** — плавное переливание всего цветового спектра.
7. **Сканер KITT** — бегающий туда-обратно огонек с плавно затухающим хвостом *(настраивается цвет)*.
8. **Дыхание** — мягкая синусоидальная пульсация яркости *(настраивается цвет)*.
9. **Столкновение** — красный и синий огни летят навстречу друг другу и дают белую вспышку в центре.
10. **Светлячки** — случайные искры, вспыхивающие и плавно гаснущие на темном фоне *(настраивается цвет)*.
11. **SOS** — подача международного сигнала бедствия азбукой Морзе (`• • • — — — • • •`), по умолчанию красный *(настраивается цвет)*.

# 💡 Addressable RGB Lamp on Arduino Nano (WS2812B)

Firmware and wiring diagram for a compact desktop or portable RGB lamp based on **Arduino Nano** and a strip of **8 addressable WS2812B LEDs**. Controlled via a rotary encoder and two capacitive touch buttons.

---

## 🛠 Required Components

* **Microcontroller:** Arduino Nano (ATmega328P, Old Bootloader) with Type-C / Mini-USB port
* **LED Module:** 8-LED addressable strip or ring (WS2812B)
* **Encoder:** Rotary encoder with push-button (e.g., KY-040)
* **Buttons:** 2 capacitive touch sensor buttons (TTP223) — placed to the left and right of the encoder
* **Additional:** 220–470 Ohm resistor (for the LED data line), jumper wires, Type-C power cable

---

## 🔌 Wiring Diagram (Pinout)

Power for all modules is supplied from the Arduino's **5V** pin.

| Component | Module Pin | Arduino Pin | Notes |
| :--- | :--- | :--- | :--- |
| **LEDs (WS2812B)** | VCC / 5V | `5V` | Common 5V power |
| | GND | `GND` | Common ground |
| | DIN / IN | `D6` | A 220–470 Ohm resistor in series is recommended |
| **Encoder (KY-040)** | CLK (S1) | `D2` | Hardware interrupt |
| | DT (S2) | `D3` | Rotation direction |
| | SW (Key) | `D4` | Encoder push-button |
| | + / VCC | `5V` | Pull-up power |
| | GND | `GND` | Common ground |
| **Left Button (TTP223)** | I/O (OUT) | `D7` | Touch sensor (active HIGH) |
| | VCC | `5V` | Power |
| | GND | `GND` | Common ground |
| **Right Button (TTP223)** | I/O (OUT) | `D8` | Touch sensor (active HIGH) |
| | VCC | `5V` | Power |
| | GND | `GND` | Common ground |

---

## 🎮 Controls

The device powers on immediately when connected to power in **Mode 0 (Solid Color)**.

### Rotary Encoder
* **Rotate Left / Right:**
  * In *Solid Color mode* — smooth **brightness** adjustment.
  * In *Animation modes* — adjusts the effect **speed**.
* **Short Press:**
  * In *Solid Color mode* — cycles through colors (Red, Orange, Yellow, Green, Cyan, Blue, Magenta, White).
  * From *any animation* — instantly returns to Solid Color mode.

### Touch Buttons (Left and Right)
* **Short Press (Left / Right):** Cycles backward / forward through the animation modes.
* **Hold any single button (1.5 sec):**
  * Changes the color in supported modes (*Running Light, Strobe, Scanner, Breathing, Fireflies, SOS*).
  * In *Police Strobe* mode — switches between flash patterns.
* **Hold any single button + Rotate Encoder:** Adjusts **overall brightness** on the fly during any animation.
* **Hold both buttons simultaneously (3 sec):** Emergency activation of **SOS mode** from any state.

---

## ✨ Lighting Modes

0. **Solid Color** — static glow in the selected color.
1. **Running Light (Right)** — a single dot runs from the 1st to the 8th LED *(color customizable)*.
2. **Running Light (Left)** — a single dot runs from the 8th to the 1st LED *(color customizable)*.
3. **Fire Effect** — random warm flickering in the red-orange spectrum.
4. **Police Strobe** — 2 red-and-blue emergency flash patterns (alternating halves / double strobe flashes).
5. **Strobe** — sharp full-strip flashes, white by default *(color customizable)*.
6. **Rainbow** — smooth cycling across the entire color spectrum.
7. **KITT Scanner** — back-and-forth scanning dot with a smoothly fading tail *(color customizable)*.
8. **Breathing** — gentle sinusoidal brightness pulsing *(color customizable)*.
9. **Collision** — red and blue lights fly toward each other and create a white flash upon colliding in the center.
10. **Fireflies** — random sparks flashing and softly fading out against a dark background *(color customizable)*.
11. **SOS** — transmits the international Morse code distress signal (`• • • — — — • • •`), red by default *(color customizable)*.

---

## 📦 Installation & Flashing

1. Install **Arduino IDE**.
2. Open *Library Manager* and install the **FastLED** library (by *Daniel Garcia*).
3. Under the **Tools** menu, select:
   * **Board:** `Arduino Nano`
   * **Processor:** `ATmega328P (Old Bootloader)`
   * **Port:** your active `COM` port
4. Upload the sketch to the board.
