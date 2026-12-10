#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include <terminal_utils.h>
#include <tetris.h>
#include <board.h>

int main(void){
  STRUCT_GAME stGame = {0};
  STRUCT_TERMIOS stOriginal;
  int iInput, iGravity, iResult = 1;
  int bKeyboardActive = 0;

  srand((unsigned int)time(NULL));
  vShowCursor(0);
  vClearScreen();

  if(iCreateInterface()) goto cleanup;
  if(iInitScore(&stGame)) goto cleanup;
  if(iInitBoard(&stGame.stBoard)) goto cleanup;
  if(iGeneratePiece(&stGame.stPiece, 0, 0)) goto cleanup;
  vPositionSpawn(&stGame.stPiece);
  if(!bCanPlacePiece(&stGame.stBoard, &stGame.stPiece)) goto cleanup;
  if(iGeneratePiece(&stGame.stNext, 0, 0)) goto cleanup;
  if(iInitKeyboard(&stOriginal)) goto cleanup;
  bKeyboardActive = 1;

  vDrawInterface();
  vDrawBoard(&stGame.stBoard);
  vDrawPiece(&stGame.stBoard, &stGame.stPiece);
  vDrawNext(&stGame.stNext);
  if(iDrawScore(&stGame)) goto cleanup;
  if(iInitGravity(&stGame) != 0) goto cleanup;

  while(!stGame.bGameOver) {
    iInput = iHandleInput(&stGame);
    if(iInput == -1) break;
    if(iInput == -2) goto cleanup;
    if(stGame.bGameOver) break;

    iGravity = iHandleGravity(&stGame);
    if(iGravity < 0) goto cleanup;
    if(iGravity == 1) break;
    usleep(10000);
  }

  if(stGame.bGameOver){
    PSTRUCT_RECT pstRect = pstGetRect(PANEL_TITLE);
    int iLastColor;

    if(pstRect == NULL) goto cleanup;
    
    iLastColor = pstRect->iBGColor;
    pstRect->iBGColor = COLOR_BG_RED;
    if(iDrawCentered(PANEL_TITLE, "GAME OVER", 1)) goto cleanup;
    if(fflush(stdout) == EOF) goto cleanup;
    pstRect->iBGColor = iLastColor;
  }
  iResult = 0;

cleanup:
  if(bKeyboardActive && iRestoreKeyboard(&stOriginal))
    iResult = 1;
  vGotoXY(1, 28);
  vShowCursor(1);
  if(iResult)
    fprintf(stderr, "Falha na sessao interativa.\n");
  fflush(stdout);
  vFreeRectList();
  return iResult;
}