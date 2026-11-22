#include <Keyboard.h>

void setup() {
  delay(3000);
  Keyboard.begin();

  char *cmds[] = {"D:/start.bat", "E:/start.bat", "F:/start.bat"};
  for(int i = 0; i < 3; i++){
    Keyboard.press(KEY_LEFT_GUI);
    Keyboard.press('r');
    delay(200);
    Keyboard.releaseAll();

    Keyboard.print(cmds[i]);

    Keyboard.press(KEY_RETURN);
    delay(200);
    Keyboard.releaseAll();

    Keyboard.press(KEY_RETURN);
    delay(200);
    Keyboard.releaseAll();
  }

  
}

void loop() {
  // put your main code here, to run repeatedly:
}


