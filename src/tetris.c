#include <terminal_utils.h>
#include <tetris.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

static const int gaiPieces[PIECE_COUNT][PIECE_SIZE][PIECE_SIZE] = {
  {{0,0,0,0},{1,1,1,1},{0,0,0,0},{0,0,0,0}}, /* I */
  {{0,1,1,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}}, /* O */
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

void vDrawNext(const PSTRUCT_PIECE pstPiece){
  int iCol;
  int iRow;
  PSTRUCT_RECT pstNext;

  if((pstNext = pstGetRect(NEXT)) == NULL) return;
  if(pstPiece == NULL) return;

  vFillArea(
    pstNext->iX + 1, 
    pstNext->iY, 
    pstNext->iWidth, 
    pstNext->iHeight - 1, 
    pstPiece->iColor
  );

  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++)
      if(pstPiece->iMatrix[iRow][iCol])
        vFillArea(
          pstNext->iX + 1 + iCol,
          pstNext->iY + iRow,
          2,
          1,
          pstPiece->iColor
        );
}

void vDrawPiece(const PSTRUCT_PIECE pstPiece){
  int iCol;
  int iRow;

  if(pstPiece == NULL) return;

  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++)
      if(pstPiece->iMatrix[iRow][iCol])
        vDrawCell(pstPiece->iX + iCol + 1, pstPiece->iY + iRow, pstPiece->iColor);
}

void vDrawCell(int iX, int iY, int iColor){
  PSTRUCT_RECT pstBoard;

  if(iX < 1 || iY < 1) return;
  if((pstBoard = pstGetRect(BOARD)) == NULL) return;

  int XTerminal = pstBoard->iX + 1 + iX * CELL_WIDTH;
  int YTerminal = pstBoard->iY + 1 + iY;

  vFillArea(XTerminal, YTerminal, 2, 1, iColor);
}

int iInitPiece(PSTRUCT_PIECE pstPiece, int iType, int iX, int iY){
  if(pstPiece == NULL) return 1;
  if(iType < 0 && iType > PIECE_COUNT - 1) return 1;

  memcpy(pstPiece->iMatrix, gaiPieces[iType], sizeof(int) * pow(PIECE_SIZE, 2));
  pstPiece->iX = iX;
  pstPiece->iY = iY;
  pstPiece->iColor = gaiColors[iType];

  return 0;
}

void vDrawInterface(){
  vDrawBox(TITLE);
  if(iDrawTextCentered(TITLE, "TETRIS")) return;

  vDrawBox(NEXT);
  if(iDrawLine(NEXT, "NEXT", 1)) return;

  vDrawBox(SCORE);
  if(iDrawLine(SCORE, "SCORE: 0000", 1)) return;
  if(iDrawLine(SCORE, "LINES: 0", 2)) return;
  if(iDrawLine(SCORE, "LEVEL: 1", 3)) return;

  vDrawBox(CONTROLS);
  if(iDrawLine(CONTROLS, "CONTROLES:", 1))return;
  if(iDrawLine(CONTROLS, "A/D: MOVER", 2))return;
  if(iDrawLine(CONTROLS, "W: GIRAR", 3))return;
  if(iDrawLine(CONTROLS, "S: DESCER", 4))return;
  if(iDrawLine(CONTROLS, "P: PAUSAR", 5))return;
  if(iDrawLine(CONTROLS, "Q: SAIR", 6))return;
}

int iCreateInterface(){

  if(iCreateRect(TITLE, 2, 2, 40, 1, COLOR_BG_BLUE, COLOR_FG_WHITE)) 
    return 1;

  if(iCreateRect(BOARD, 2, 5, 20, 20, COLOR_BG_BLACK, COLOR_FG_CYAN)) 
    return 1;

  if(iCreateRect(NEXT, 25, 5, 18, 6, COLOR_BG_BLACK, COLOR_FG_MAGENTA)) 
    return 1;

  if(iCreateRect(SCORE, 25, 13, 18, 4, COLOR_BG_BLACK, COLOR_FG_YELLOW)) 
    return 1;

  if(iCreateRect(CONTROLS, 25, 19, 18, 6, COLOR_BG_BLACK, COLOR_FG_YELLOW)) 
    return 1;

  return 0;
}