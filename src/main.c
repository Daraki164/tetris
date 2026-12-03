#include <terminal_utils.h>
#include <tetris.h>
#include <unistd.h>

int main(){
  STRUCT_PIECE st_T;
  vShowCursor(0);
  vClearScreen();

  if(iCreateInterface()){
    vFreeRectList();
    vShowCursor(1);
    return -1;
  }

  if(iInitPiece(&st_T, PIECE_T, 0, 4)){
    vFreeRectList();
    vShowCursor(1);
    return -1;
  }
  vDrawInterface();
 
  vSaveCursor();
  
  vRotatePiece(&st_T);
  vClearScreen();
  vDrawPiece(&st_T);
  usleep(500000);
  vRotatePiece(&st_T);
  vClearScreen();
  vDrawPiece(&st_T);
  usleep(500000);
  vRotatePiece(&st_T);
  vClearScreen();
  vDrawPiece(&st_T);
  usleep(500000);
  vRotatePiece(&st_T);
  vClearScreen();
  vDrawPiece(&st_T);
  usleep(500000);
  vDrawPiece(&st_T);
  vRestoreCursor();
  vFreeRectList();
  vShowCursor(1);
  vPrintLine("", 1);
  return 0;
}