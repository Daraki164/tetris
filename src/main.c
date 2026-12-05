#include <unistd.h>

#include <terminal_utils.h>
#include <tetris.h>


int main(){
  STRUCT_TERMIOS stOriginal;
  STRUCT_PIECE st_T;
  STRUCT_PIECE stNext_T;
  vShowCursor(0);
  vClearScreen();

  if(iCreateInterface()){
    vFreeRectList();
    vShowCursor(1);
    return -1;
  }

  if(iInitPiece(&st_T, PIECE_T, 3, 4)){
    vFreeRectList();
    vShowCursor(1);
    return -1;
  }
 
  if(iInitNext(&stNext_T, PIECE_S, 2, 4)){
    vFreeRectList();
    vShowCursor(1);
    return -1;
  }

  if(iInitKeyboard(&stOriginal)){ 
    
    vRestoreCursor();
    vFreeRectList();
    vShowCursor(1);
    return -1;
  }
 
  vDrawInterface();
  vSaveCursor();
  vDrawPiece(&st_T);

  vDrawNext(&stNext_T);
  while(1){
    if(iHandleInput(&st_T) < 0) break;
    usleep(10000);
  }


  vRestoreCursor();
  vFreeRectList();
  vShowCursor(1);
  vPrintLine("", 1);
  iRestoreKeyboard(&stOriginal);
  return 0;
}