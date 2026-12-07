#include <stdio.h>
#include <unistd.h>

#include <terminal_utils.h>
#include <tetris.h>
#include <board.h>
#include <piece.h>


int main(void){
  STRUCT_GAME stGame;

  PSTRUCT_BOARD pstBoard;
  STRUCT_TERMIOS stOriginal;
  PSTRUCT_PIECE pstPiece, pstNext;
  int iInput, iResult = 1;
  int bKeyboardActive = 0;


  pstPiece = &stGame.stPiece;
  pstNext  = &stGame.stNext;
  pstBoard = &stGame.stBoard;


  vShowCursor(0);
  vClearScreen();
  if(iCreateInterface()) goto cleanup;
  if(bInitBoard(pstBoard)) goto cleanup;
  if(iGeneratePiece(pstPiece, 3, 4)) goto cleanup;
  if(iGeneratePiece(pstNext, 2, 4)) goto cleanup;
  if(iInitKeyboard(&stOriginal)) goto cleanup;
  if(iInitGravity(&stGame) < 0) goto cleanup;
  bKeyboardActive = 1;

  vDrawInterface();
  vFillRect(PANEL_BOARD);
  vDrawPiece(pstBoard ,pstPiece);
  vDrawNext(pstNext);
  fflush(stdout);

  while(!stGame.bGameOver) {
    iInput = iHandleInput(&stGame);
    if(iInput == -1) {
      iResult = 0;
      break;
    }
    if(iInput == -2) break;
    iHandleGravity(&stGame);
    usleep(10000);
  }

cleanup:
  if(bKeyboardActive && iRestoreKeyboard(&stOriginal))
    iResult = 1;
  vGotoXY(1, 28);
  vShowCursor(1);
  fflush(stdout);
  vFreeRectList();
  if(iResult)
    fprintf(stderr, "Falha na sessao interativa.\n");
  return iResult;
}