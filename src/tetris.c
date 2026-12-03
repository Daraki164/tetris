#include <terminal_utils.h>
#include <tetris.h>
#include <stdio.h>
#include <string.h>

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

void vRotatePiece(PSTRUCT_PIECE pstPiece){
  int iRow;
  int iCol;
  int aiDest[PIECE_SIZE][PIECE_SIZE] = {{0,0,0,0},
                                        {0,0,0,0},
                                        {0,0,0,0},
                                        {0,0,0,0}};
  
  if(pstPiece == NULL) return;


  for(iCol = 0; iCol < PIECE_SIZE; iCol++)
    for(iRow = 0; iRow < PIECE_SIZE; iRow++)
      aiDest[iCol][PIECE_SIZE - 1 - iRow] = pstPiece->iMatrix[iRow][iCol];

  memcpy(pstPiece->iMatrix, &aiDest, sizeof(pstPiece->iMatrix));

}

void vMovePiece(PSTRUCT_PIECE pstPiece, int iDX, int iDY){
  if(pstPiece == NULL) return;

  pstPiece->iX += iDX;
  pstPiece->iY += iDY;

  vDrawPiece(pstPiece);
}

void vDrawNext(const PSTRUCT_PIECE pstPiece){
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
  iY = pstNext->iY + 2;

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

void vDrawPiece(const STRUCT_PIECE *pstPiece){
  int iCol;
  int iRow;

  if(pstPiece == NULL) return;

  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++)
      if(pstPiece->iMatrix[iRow][iCol])
        vDrawCell(pstPiece->iX + iCol, pstPiece->iY + iRow, pstPiece->iColor);

    
}

void vDrawCell(int iX, int iY, int iColor){
  PSTRUCT_RECT pstBoard;
  int iTerminalX, iTerminalY;

  if(iX < 0 || iX >= BOARD_WIDTH ||
     iY < 0 || iY >= BOARD_HEIGHT) return;
  
  if((pstBoard = pstGetRect(PANEL_BOARD)) == NULL) return;

  iTerminalX = pstBoard->iX + 1 + iX * CELL_WIDTH;
  iTerminalY = pstBoard->iY + 1 + iY;

  vFillArea(iTerminalX, iTerminalY, CELL_WIDTH, 1, iColor);
}

int iInitPiece(PSTRUCT_PIECE pstPiece, int iType, int iX, int iY){
  if(pstPiece == NULL) return 1;
  if(iType < 0 || iType > PIECE_COUNT - 1) return 1;

  memcpy(pstPiece->iMatrix, gaiPieces[iType], sizeof(pstPiece->iMatrix));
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

  vDrawBox(BOARD);
}

int iCreateInterface(){

  if(iCreateRect(TITLE, 2, 2, 42, 3, COLOR_BG_BLUE, COLOR_FG_WHITE)) 
    return 1;

  if(iCreateRect(BOARD, 2, 5, 22, 22, COLOR_BG_BLACK, COLOR_FG_CYAN)) 
    return 1;

  if(iCreateRect(NEXT, 25, 5, 20, 8, COLOR_BG_BLACK, COLOR_FG_MAGENTA)) 
    return 1;

  if(iCreateRect(SCORE, 25, 13, 20, 6, COLOR_BG_BLACK, COLOR_FG_YELLOW)) 
    return 1;

  if(iCreateRect(CONTROLS, 25, 19, 20, 8, COLOR_BG_BLACK, COLOR_FG_YELLOW)) 
    return 1;

  return 0;
}