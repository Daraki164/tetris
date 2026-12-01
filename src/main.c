#include <terminal_utils.h>
#include <tetris.h>

int main(){
  STRUCT_PIECE st_T;
  vShowCursor(1);

  if(iCreateInterface()){
    vFreeRectList();
    return -1;
  }

  if(iInitPiece(&st_T, PIECE_T, 0, 4)){
    vFreeRectList();
    return -1;
  }
  vDrawInterface();
  vPrintLine("", 1);
  vPrintLine("", 1);
  vSaveCursor();
  vGotoXY(4, 6);
  vDrawPiece(&st_T);
  vRestoreCursor();
  vFreeRectList();
  return 0;
}