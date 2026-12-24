#pragma once

#include "ABTime.h"

/*
 * Pulsante con antirimbalzo.
 * Un nuovo livello viene accettato solo se resta stabile per DEBOUNCE_MS:
 * i rimbalzi, sia alla pressione che al rilascio, vengono ignorati.
 */
class Button
{
  static constexpr unsigned long DEBOUNCE_MS = 25;

  uint8_t m_pin;
  uint8_t m_pressedLevel;

  bool m_stable;
  bool m_last;
  GETimeMillis m_timer;

  bool read()
  {
    return digitalRead(m_pin) == m_pressedLevel;
  }

public:
  /* pressedLevel: LOW se il pulsante chiude verso GND, HIGH se chiude verso 3V3 */
  Button(uint8_t pin, uint8_t pressedLevel)
  {
    m_pin = pin;
    m_pressedLevel = pressedLevel;
    m_stable = false;
    m_last = false;
  }

  void begin()
  {
    pinMode(m_pin, m_pressedLevel == LOW ? INPUT_PULLUP : INPUT_PULLDOWN);
    delay(1); // attende che il livello si assesti

    // Un pedale tenuto premuto all'accensione non deve generare un comando
    m_stable = m_last = read();
  }

  /* Da chiamare a ogni loop: ritorna true una sola volta per ogni pressione */
  bool pressed()
  {
    bool now = read();

    if(now != m_last){
      m_last = now;
      m_timer.Start(DEBOUNCE_MS);
      return false;
    }

    m_timer.run();
    if(now == m_stable || !m_timer.timeout()) return false;

    m_stable = now;
    return m_stable;
  }
};
