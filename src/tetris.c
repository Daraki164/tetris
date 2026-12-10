#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#include <terminal_utils.h>
#include <tetris.h>
#include <piece.h>
#include <board.h>

static int iGetTimeMs(unsigned long *pulTime){
  struct timespec stTime;

  if(pulTime == NULL) return 1;
  if(clock_gettime(CLOCK_MONOTONIC, &stTime) == -1)
    return 1;

  *pulTime = (unsigned long)stTime.tv_sec * 1000UL +
             (unsigned long)stTime.tv_nsec / 1000000UL;
  return 0;
}

static int iCalcRotationSize(const STRUCT_PIECE *pstPiece){
  int iRow, iCol;
  int iMinRow = PIECE_SIZE, iMinCol = PIECE_SIZE;
  int iMaxRow = -1, iMaxCol = -1;
  int iWidth, iHeight;

  if(pstPiece == NULL) return 0;

  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++)
      if(pstPiece->iMatrix[iRow][iCol]) {
        if(iRow < iMinRow) iMinRow = iRow;
        if(iRow > iMaxRow) iMaxRow = iRow;
        if(iCol < iMinCol) iMinCol = iCol;
        if(iCol > iMaxCol) iMaxCol = iCol;
      }

  if(iMaxRow < 0) return 0;

  iWidth = iMaxCol - iMinCol + 1;
  iHeight = iMaxRow - iMinRow + 1;

  return (iWidth > iHeight) ? iWidth : iHeight;
}

static const int gaiPieces[PIECE_COUNT][PIECE_SIZE][PIECE_SIZE] = {
  {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}}, /* I */
  {{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}}, /* O */
  {{0,1,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, /* T */
  {{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}}, /* S */
  {{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}}, /* Z */
  {{1,0,0,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}, /* J */
  {{0,0,1,0},{1,1,1,0},{0,0,0,0},{0,0,0,0}}  /* L */
};

static const int gaiColors[PIECE_COUNT] = {
  COLOR_BG_CYAN, COLOR_BG_YELLOW, COLOR_BG_MAGENTA,
  COLOR_BG_GREEN, COLOR_BG_RED, COLOR_BG_BLUE, COLOR_BG_WHITE
};

int iHardDrop(PSTRUCT_GAME pstGame){
  STRUCT_PIECE stWorkPiece;

  if(pstGame == NULL) return -1;
  if(pstGame->bGameOver) return 1;

  stWorkPiece = pstGame->stPiece;
  vErasePiece(&pstGame->stBoard ,&pstGame->stPiece);
  while(bMovePiece(&pstGame->stBoard, &stWorkPiece, 0, 1));

  pstGame->stPiece = stWorkPiece;
  
  return iStepDown(pstGame);
}

int iDrawScore(const STRUCT_GAME *pstGame){
  char szText[128];

  if(pstGame == NULL) return -1;

  vDrawBox(SCORE);
  snprintf(szText, sizeof(szText), "SCORE: %07lu", pstGame->ulScore);
  if(iDrawLine(SCORE, szText, 1)) return -1;

  snprintf(szText, sizeof(szText), "LINES: %07lu", pstGame->ulLines);
  if(iDrawLine(SCORE, szText, 2)) return -1;

  snprintf(szText, sizeof(szText), "LEVEL: %07lu", pstGame->ulLevel);
  if(iDrawLine(SCORE, szText, 3)) return -1;
  
  snprintf(szText, sizeof(szText), "SPEED: %07lu", pstGame->ulGravityInterval);
  if(iDrawLine(SCORE, szText, 4)) return -1;

  return 0;
}

int iApplyClearedLines(PSTRUCT_GAME pstGame, int iLines){
  unsigned long ulLevel;

  if(pstGame == NULL) return -1;
  if(iLines == 0) return 0;

  pstGame->ulLines += iLines;

  if     (iLines == 1) pstGame->ulScore += 100;
  else if(iLines == 2) pstGame->ulScore += 300;
  else if(iLines == 3) pstGame->ulScore += 500;
  else pstGame->ulScore += 800;
  
  ulLevel = pstGame->ulLevel;
  pstGame->ulLevel = 1 + pstGame->ulLines / 10;
  
  if(ulLevel < pstGame->ulLevel &&  pstGame->ulLevel > 1)
    pstGame->ulGravityInterval -= 50;

  iDrawScore(pstGame);

  return 0;
}

int bInitScore(PSTRUCT_GAME pstGame){
  if(pstGame == NULL) return 1;

  pstGame->ulScore = 0;
  pstGame->ulLines = 0;
  pstGame->ulLevel = 1;

  iInitGravity(pstGame);
  return 0;
}

void vPositionSpawn(PSTRUCT_PIECE pstPiece){
  if(pstPiece == NULL) return;
  pstPiece->iX = (BOARD_WIDTH - pstPiece->iRotationSize) / 2;
  pstPiece->iY = 0;
}

int iHandleGravity(PSTRUCT_GAME pstGame){
  unsigned long ulNow;
  if(pstGame == NULL) return -1;
  if(pstGame->bGameOver) return 1;

  if(iGetTimeMs(&ulNow) != 0) return -1;

  if(ulNow - pstGame->ulLastGravity < pstGame->ulGravityInterval)return 0;
  pstGame->ulLastGravity = ulNow;

  if(pstGame->bPaused) return 0;
  
  return iStepDown(pstGame);
}

int iInitGravity(PSTRUCT_GAME pstGame){
  unsigned long ulNow;
  if(pstGame == NULL) return -1;

  if(iGetTimeMs(&ulNow) != 0) return -1;

  pstGame->ulGravityInterval = 500UL;
  pstGame->ulLastGravity = ulNow;
  return 0;
}

int iStepDown(PSTRUCT_GAME pstGame){
  STRUCT_PIECE stWorkPiece;
  int iLines;
  
  if(pstGame == NULL) return -1;
  if(pstGame->bGameOver) return 1;
  stWorkPiece = pstGame->stPiece;
  
  if(bMovePiece(&pstGame->stBoard, &pstGame->stPiece, 0, 1)){
    vErasePiece(&pstGame->stBoard, &stWorkPiece);
    vDrawPiece(&pstGame->stBoard, &pstGame->stPiece);
    return 0;
  }
 
  vLockPiece(&pstGame->stBoard, &pstGame->stPiece);

  if((iLines = iClearFullLines(&pstGame->stBoard)) > 0) vDrawBoard(&pstGame->stBoard);
  iApplyClearedLines(pstGame, iLines);

  return iPromoteNext(pstGame);
}


int iPromoteNext(PSTRUCT_GAME pstGame){
  unsigned long ulNow;

  if(pstGame == NULL) return -1;

  pstGame->stPiece = pstGame->stNext;
  vPositionSpawn(&pstGame->stPiece);

  if(!bCanPlacePiece(&pstGame->stBoard, &pstGame->stPiece)){
    pstGame->bGameOver = 1;
    return 1;
  }

  if(iGeneratePiece(&pstGame->stNext, 0, 0) != 0)
    return -1;

  vDrawNext(&pstGame->stNext);
  vDrawPiece(&pstGame->stBoard, &pstGame->stPiece);

  if(iGetTimeMs(&ulNow) != 0) return -1;
  pstGame->ulLastGravity = ulNow;
  return 0;
}

int iGeneratePiece(PSTRUCT_PIECE pstPiece, int iX, int iY){
  if(pstPiece == NULL) return -1;
  
  return iInitPiece(pstPiece, rand() % PIECE_COUNT, iX, iY);
}

int bCanPlacePiece (const STRUCT_BOARD *pstBoard, const STRUCT_PIECE *pstPiece){
  int iCol, iRow;
  int iX, iY;
  
  if(pstPiece == NULL) return 0;
  if(pstBoard == NULL) return 0;
  if(!bIsPieceOnBoard(pstPiece)) return 0;

  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++){
      if(pstPiece->iMatrix[iRow][iCol]){
        iX = pstPiece->iX + iCol;
        iY = pstPiece->iY + iRow;
        if(pstBoard->aiMatrix[iY][iX]) return 0;
      }
    }

  return 1;
}

int iGetPieceMaxX(const STRUCT_PIECE *pstPiece){
  int iCol;
  int iRow;
  int iMaxX = 0;

  if(pstPiece == NULL) return 0;
  
  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++)
      if(pstPiece->iMatrix[iRow][iCol] && iCol > iMaxX) 
        iMaxX = iCol;
        
  return iMaxX;
}

int iGetPieceMaxY(const STRUCT_PIECE *pstPiece){
  int iCol;
  int iRow;
  int iMaxY = 0;

  if(pstPiece == NULL) return 0;
  
  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++)
      if(pstPiece->iMatrix[iRow][iCol] && iRow > iMaxY) 
        iMaxY = iRow;
        
  return iMaxY;
}

int iGetPieceMinX(const STRUCT_PIECE *pstPiece){
  int iCol;
  int iRow;
  int iMinX = PIECE_SIZE - 1;

  if(pstPiece == NULL) return 0;
  
  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++)
      if(pstPiece->iMatrix[iRow][iCol] && iCol < iMinX) 
        iMinX = iCol;
        
  return iMinX;
}

int iGetPieceMinY(const STRUCT_PIECE *pstPiece){
  int iCol;
  int iRow;
  int iMinY = PIECE_SIZE - 1;

  if(pstPiece == NULL) return 0;
  
  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++)
      if(pstPiece->iMatrix[iRow][iCol] && iRow < iMinY) 
        iMinY = iRow;
        
  return iMinY;
}


int iHandleInput(PSTRUCT_GAME pstGame){
  STRUCT_PIECE stPrevious;
  PSTRUCT_BOARD pstBoard;
  PSTRUCT_PIECE pstPiece;
  int iKey, iStep, bChanged = 0;

  if(pstGame == NULL) return -2;
  pstBoard = &pstGame->stBoard;
  pstPiece = &pstGame->stPiece;

  if(pstPiece == NULL) return -2;
  if(pstBoard == NULL) return -2;
  iKey = iReadKey();
  if(iKey == -1) return 0;
  if(iKey == -2) return -2;

  stPrevious = *pstPiece;

  switch(toupper(iKey)) {
    case KEY_LEFT:
      if(!pstGame->bPaused)
        bChanged = bMovePiece(pstBoard, pstPiece, -1, 0);
      break;

    case KEY_RIGHT:
      if(!pstGame->bPaused)
        bChanged = bMovePiece(pstBoard, pstPiece, 1, 0);
      break;

    case KEY_DOWN:
      if(!pstGame->bPaused){
        iStep = iStepDown(pstGame);
        if(iStep < 0) return -2;
        return 0;
      }
      break;

    case KEY_ROTATE:
      if(!pstGame->bPaused)
        bChanged = bRotatePiece(pstBoard, pstPiece);
      break;

    case KEY_PAUSE:
      if(pstGame->bPaused){ 
        pstGame->bPaused = 0;
        if(iDrawTextCentered(TITLE, "TETRIS")) return -2;
      }
      else{
        pstGame->bPaused = 1;
        if(iDrawTextCentered(TITLE, "TETRIS-PAUSADO")) return -2;
      }
      break;

    case KEY_DROP:
      iStep = 0;
      if(!pstGame->bPaused)
       if(!(iStep = iHardDrop(pstGame)))
        vDrawBoard(&pstGame->stBoard);

      return iStep;
      break;
      
    case KEY_QUIT:
      return -1;
    default:
      break;
  }

  if(bChanged) {
    vErasePiece(pstBoard, &stPrevious);
    vDrawPiece(pstBoard ,pstPiece);
  }
  return 0;
}

int iInitNext(PSTRUCT_PIECE pstPiece, int iType, int iX, int iY){
  if(pstPiece == NULL) return 1;
  if(iType < 0 || iType > PIECE_COUNT - 1) return 1;

  memcpy(pstPiece->iMatrix, gaiPieces[iType], sizeof(pstPiece->iMatrix));
  pstPiece->iX = iX;
  pstPiece->iY = iY;
  pstPiece->iColor = gaiColors[iType];
  pstPiece->eType = iType;

  return 0;
}

void vErasePiece(const STRUCT_BOARD *pstBoard, const STRUCT_PIECE *pstPiece){
  int iX, iY;
  int iCol, iRow;
  int iColor;

  if(pstBoard == NULL || pstBoard->pstRect == NULL) return;
  if(pstPiece == NULL) return;

  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++){
      if(!pstPiece->iMatrix[iRow][iCol]) continue;
      iX = pstPiece->iX + iCol;
      iY = pstPiece->iY + iRow;

      if(iX < 0 || iX >= BOARD_WIDTH ||
         iY < 0 || iY >= BOARD_HEIGHT) continue;

      iColor = pstBoard->aiMatrix[iY][iX] ?
               pstBoard->aiColor[iY][iX] : pstBoard->pstRect->iBGColor;

      vDrawCell(pstBoard, iX, iY, iColor);
    }
}

int bRotatePiece(const STRUCT_BOARD *pstBoard, PSTRUCT_PIECE pstPiece){
  STRUCT_PIECE stWorkPiece;
  int iRow, iCol, iSize;
  int aiDest[PIECE_SIZE][PIECE_SIZE] = {{0}};

  if(pstPiece == NULL) return 0;
  if(pstBoard == NULL) return 0;
  iSize = pstPiece->iRotationSize;
  if(iSize < 2 || iSize > PIECE_SIZE) return 0;

  stWorkPiece = *pstPiece;
  for(iRow = 0; iRow < iSize; iRow++)
    for(iCol = 0; iCol < iSize; iCol++)
      aiDest[iCol][iSize - 1 - iRow] =
        pstPiece->iMatrix[iRow][iCol];

  memcpy(stWorkPiece.iMatrix, aiDest, sizeof(stWorkPiece.iMatrix));

  if(!bCanPlacePiece(pstBoard, &stWorkPiece)) return 0;

  *pstPiece = stWorkPiece;
  return 1;
}

int bMovePiece(const STRUCT_BOARD *pstBoard, PSTRUCT_PIECE pstPiece, int iDX, int iDY){
  STRUCT_PIECE stWorkPiece;

  if(pstPiece == NULL) return 0;
  if(pstBoard == NULL) return 0;

  stWorkPiece = *pstPiece;
  stWorkPiece.iX += iDX;
  stWorkPiece.iY += iDY;
  if(!bCanPlacePiece(pstBoard, &stWorkPiece)) return 0;
  *pstPiece = stWorkPiece;
  return 1;
}

void vDrawNext(const STRUCT_PIECE *pstPiece){
  PSTRUCT_RECT pstNext;
  int iCol;
  int iRow;
  int iX;
  int iY;

  if(pstPiece == NULL) return;
  
  if((pstNext = pstGetRect(NEXT)) == NULL) return;

  if(pstNext->iWidth - 2 < PIECE_SIZE * CELL_WIDTH ||
     pstNext->iHeight - 2 < PIECE_SIZE + 1) return;

  vFillRect(PANEL_NEXT);
  if(iDrawLine(PANEL_NEXT, "NEXT", 1)) return;

  iX = pstNext->iX + 1 +
       (pstNext->iWidth - 2 - PIECE_SIZE * CELL_WIDTH) / 2;
  iY = pstNext->iY + 3;

  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++)
      if(pstPiece->iMatrix[iRow][iCol])
        vFillArea(
          iX + iCol * CELL_WIDTH,
          iY + iRow,
          CELL_WIDTH,
          1,
          pstPiece->iColor
        );
}

void vDrawPiece(const STRUCT_BOARD *pstBoard, const STRUCT_PIECE *pstPiece){
  int iCol;
  int iRow;

  if(pstBoard == NULL || pstPiece == NULL) return;

  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++)
      if(pstPiece->iMatrix[iRow][iCol])
        vDrawCell(pstBoard, pstPiece->iX + iCol, pstPiece->iY + iRow, pstPiece->iColor);

  fflush(stdout);
}

int iInitPiece(PSTRUCT_PIECE pstPiece, int iType, int iX, int iY){
  if(pstPiece == NULL) return 1;
  if(iType < 0 || iType > PIECE_COUNT - 1) return 1;

  memcpy(pstPiece->iMatrix, gaiPieces[iType], sizeof(pstPiece->iMatrix));
  pstPiece->iRotationSize = iCalcRotationSize(pstPiece);
  
  if(pstPiece->iRotationSize < 2 ||
    pstPiece->iRotationSize > PIECE_SIZE)
    return 1;

  pstPiece->iX = iX;
  pstPiece->iY = iY;
  pstPiece->iColor = gaiColors[iType];
  pstPiece->eType = iType;

  return 0;
}

void vDrawInterface(){
  vDrawBox(TITLE);
  if(iDrawTextCentered(TITLE, "TETRIS")) return;

  vDrawBox(NEXT);
  if(iDrawLine(NEXT, "NEXT", 1)) return;

  vDrawBox(CONTROLS);
  if(iDrawLine(CONTROLS, "CONTROLES:", 1))return;
  if(iDrawLine(CONTROLS, "A/D: MOVER", 2))return;
  if(iDrawLine(CONTROLS, "W: GIRAR", 3))return;
  if(iDrawLine(CONTROLS, "S: DESCER", 4))return;
  if(iDrawLine(CONTROLS, "P: PAUSAR", 5))return;
  if(iDrawLine(CONTROLS, "Q: SAIR", 6))return;
  if(iDrawLine(CONTROLS, "ESPACO: QUEDA", 7))return;

  vDrawBox(BOARD);
}

int iCreateInterface(){

  if(iCreateRect(TITLE, 2, 2, 42, 3, COLOR_BG_BLUE, COLOR_FG_WHITE)) 
    return 1;

  if(iCreateRect(
    BOARD, 2, 5, 
    BOARD_WIDTH * CELL_WIDTH + 2,
    BOARD_HEIGHT + 2,
    COLOR_BG_BLACK, 
    COLOR_FG_CYAN
  ))  return 1;

  if(iCreateRect(NEXT, 25, 5, 20, 8, COLOR_BG_BLACK, COLOR_FG_MAGENTA)) 
    return 1;

  if(iCreateRect(SCORE, 25, 13, 20, 6, COLOR_BG_BLACK, COLOR_FG_YELLOW)) 
    return 1;

  if(iCreateRect(CONTROLS, 25, 19, 20, 9, COLOR_BG_BLACK, COLOR_FG_YELLOW)) 
    return 1;

  return 0;
}