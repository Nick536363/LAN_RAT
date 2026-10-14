#include <Keyboard.h>

void setup() {
  delay(3000); 
  Keyboard.begin();

  // WIN+R
  Keyboard.press(KEY_LEFT_GUI);
  Keyboard.press('r');
  delay(200);
  Keyboard.releaseAll();

  Keyboard.print("E:/start.bat");
  
  Keyboard.press(KEY_RETURN);
  delay(200);
  Keyboard.releaseAll();
}

void loop() {
  // put your main code here, to run repeatedly:

}
