#pragma once


class Graphics
{

  static const unsigned char constexpr image_bluetooth_bits[] = {0x01,0x00,0x02,0x80,0x02,0x40,0x22,0x20,0x12,0x20,0x0a,0x40,0x06,0x80,0x03,0x00,0x06,0x80,0x0a,0x40,0x12,0x20,0x22,0x20,0x02,0x40,0x02,0x80,0x01,0x00,0x00,0x00};
  static const unsigned char constexpr image_bluetooth_connected_bits[] = {0x01,0x00,0x02,0x80,0x02,0x40,0x22,0x20,0x12,0x20,0x4a,0x48,0x26,0x90,0x33,0x30,0x26,0x90,0x4a,0x48,0x12,0x20,0x22,0x20,0x02,0x40,0x02,0x80,0x01,0x00,0x00,0x00};

  Adafruit_SSD1306 *m_screen;

  bool bluetoothConnected;
  bool bluetoothDisconnected;
  

public:

Graphics(Adafruit_SSD1306 *screen)
{
  m_screen = screen;
}

void ClearMainScreen()
{
  m_screen->fillRect(4, 10, 35, 22, SSD1306_BLACK);
  m_screen->fillRect(89, 10, 35, 22, SSD1306_BLACK);
  m_screen->display();
}
void SetMainScreen()
{
  ClearMainScreen();
  
  m_screen->setTextColor(SSD1306_WHITE);
  m_screen->setTextSize(3);
  //screen->setTextWrap(false);
  m_screen->setCursor(5, 6);
  m_screen->print("DW");
  m_screen->setCursor(90, 6);
  m_screen->print("UP");
  m_screen->display();
}

void ClearConnection()
{
  m_screen->fillRect(57, 7, 14, 17, SSD1306_BLACK);
  m_screen->display();
}

void setBLEConnected()
{
  if(bluetoothConnected) return;
  bluetoothConnected = true;
  bluetoothDisconnected = false;
  m_screen->drawBitmap(57, 8, image_bluetooth_connected_bits, 14, 16, SSD1306_WHITE);
  m_screen->display();
}

void setBLEDisconnected()
{
  if(bluetoothDisconnected) return;
  bluetoothDisconnected = true;
  bluetoothConnected = false;
  ClearConnection();
  m_screen->drawBitmap(57, 8, image_bluetooth_bits, 14, 16, SSD1306_WHITE);
  m_screen->display();
}


};