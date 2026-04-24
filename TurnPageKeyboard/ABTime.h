#pragma once


/* Utilizza la funzione millis per calcolare il tempo trascorso*/
class GETimeMillis
{
  unsigned long m_tStart;
  unsigned long m_timeout;

  bool m_IsTimeout;
  unsigned long m_elapsed;

  public:
  GETimeMillis()
  {
    m_tStart = 0;
    m_timeout = 0;
    m_IsTimeout = false;
    m_elapsed = 0;
  }
  
  void Start(unsigned long millisecondi)
  {
    m_tStart = millis();
    m_IsTimeout = false;
    m_timeout = m_tStart + millisecondi;
  }

  bool timeout()
  {
    return m_IsTimeout;
  }

  unsigned long elapsed()
  {
    return m_elapsed;
  }

  void run()
  {
    unsigned long m_millis = millis();
    //if(!m_tStart) return;
    if(m_timeout <= m_millis){
      m_IsTimeout = true;
      m_tStart = 0;
      m_elapsed = 0;
      return;
    }
    /// Calcola il tempo trascorso dalla partenza del timer
    m_elapsed = m_millis - m_tStart;
    return;
  }
  

};

class GETimeMicros
{
  unsigned long m_tStart;
  unsigned long m_timeout;

  bool m_IsTimeout;
  unsigned long m_elapsed;

public:
  GETimeMicros()
  {
    m_tStart = 0;
    m_timeout = 0;
    m_IsTimeout = true;
    m_elapsed = 0; 
  }

  void Start(unsigned long microsecondi)
  {
    m_tStart = micros();
    m_IsTimeout = false;
    m_timeout = m_tStart + microsecondi;
  }

  bool timeout()
  {
    return m_IsTimeout;
  }

  unsigned long elapsed()
  {
    return m_elapsed;
  }

  void run()
  {
    unsigned long m_millis = micros();
    //if(!m_tStart) return;
    if(m_timeout <= m_millis){
      m_IsTimeout = true;
      m_tStart = 0;
      m_elapsed = 0;
      return;
    }
    /// Calcola il tempo trascorso dalla partenza del timer
    m_elapsed = m_millis - m_tStart;
    return;
  }
};
