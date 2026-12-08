#include <stdio.h>

#include <tetris.h>
#include <board.h>

int bIsLineFull(const STRUCT_BOARD *pstBoard, int iRow){
  int iCol;

  if(pstBoard == NULL) return 0;
  if(iRow < 0 || iRow > BOARD_HEIGHT) return 0;

  for(iCol = 0; iCol < BOARD_WIDTH; iCol++)
    if(!pstBoard->aiMatrix[iRow][iCol]) return 0;

  return 1;
}

int iClearFullLines(PSTRUCT_BOARD pstBoard){
  int iCol, iRow;
  int iLines = 0;

  if(pstBoard == NULL) return -1;

  for(iRow = BOARD_HEIGHT; iRow > 0; iRow--){
    if(!bIsLineFull(pstBoard, iRow)) continue;

    for(iCol = 0; iCol < BOARD_WIDTH; iCol++){
      pstBoard->aiMatrix[iRow][iCol] = 0;
      pstBoard->aiColor[iRow][iCol] = 0;
    }

    for(int iiRow = iRow - 1; iiRow > 0; iiRow--)
      for(iCol = 0; iCol < BOARD_WIDTH; iCol++){
        pstBoard->aiMatrix[iiRow + 1][iCol] = pstBoard->aiMatrix[iiRow][iCol];
        pstBoard->aiColor[iiRow + 1][iCol] = pstBoard->aiColor[iiRow][iCol];
      }
    iLines++;
    iRow++;
  }

  return iLines;
}

void vLockPiece(PSTRUCT_BOARD pstBoard, const STRUCT_PIECE *pstPiece){
  int iCol, iRow;
  int iX, iY;

  if(pstBoard == NULL) return;
  if(pstPiece == NULL) return;
  if(!bCanPlacePiece(pstBoard, pstPiece)) return;

  for(iRow = 0; iRow < PIECE_SIZE; iRow++)
    for(iCol = 0; iCol < PIECE_SIZE; iCol++){
      if(pstPiece->iMatrix[iRow][iCol]){
        iX = pstPiece->iX + iCol;
        iY = pstPiece->iY + iRow;
        pstBoard->aiMatrix[iY][iX] = 1;
        pstBoard->aiColor[iY][iX] = pstPiece->iColor;
      }
    }
  return;
}

int bIsPieceOnBoard(const STRUCT_PIECE *pstPiece){
  int iMinX, iMaxX, iMinY, iMaxY;

  if(pstPiece == NULL) return 0;

  iMinX = pstPiece->iX + iGetPieceMinX(pstPiece);
  iMaxX = pstPiece->iX + iGetPieceMaxX(pstPiece);
  iMinY = pstPiece->iY + iGetPieceMinY(pstPiece);
  iMaxY = pstPiece->iY + iGetPieceMaxY(pstPiece);

  if(iMinX < 0 || iMaxX >= BOARD_WIDTH) return 0;
  if(iMinY < 0 || iMaxY >= BOARD_HEIGHT) return 0;
  return 1;
}

void vDrawBoard(const STRUCT_BOARD *pstBoard){
  int iRow, iCol, iColor;

  if(pstBoard == NULL || pstBoard->pstRect == NULL) return;

  for(iRow = 0; iRow < BOARD_HEIGHT; iRow++)
    for(iCol = 0; iCol < BOARD_WIDTH; iCol++){
      iColor = pstBoard->aiMatrix[iRow][iCol] ?
               pstBoard->aiColor [iRow][iCol] : pstBoard->pstRect->iBGColor;
      vDrawCell(pstBoard, iCol, iRow, iColor);
    }
}

void vDrawCell(const STRUCT_BOARD *pstBoard, int iX, int iY, int iColor){
  int iTerminalX, iTerminalY;
  if(pstBoard == NULL || pstBoard->pstRect == NULL) return;

  if(iX < 0 || iX >= BOARD_WIDTH ||
     iY < 0 || iY >= BOARD_HEIGHT) return;
  

  iTerminalX = pstBoard->pstRect->iX + 1 + iX * CELL_WIDTH;
  iTerminalY = pstBoard->pstRect->iY + 1 + iY;

  vFillArea(iTerminalX, iTerminalY, CELL_WIDTH, 1, iColor);
}

int bInitBoard(PSTRUCT_BOARD pstBoard){
  int iRow, iCol;

  if(pstBoard == NULL) return 1;
  
  pstBoard->pstRect = pstGetRect(BOARD);
  if(pstBoard->pstRect == NULL) return 1;
  
  for(iRow = 0; iRow < BOARD_HEIGHT; iRow++)
    for(iCol = 0; iCol < BOARD_WIDTH; iCol++)
      pstBoard->aiMatrix[iRow][iCol] = pstBoard->aiColor[iRow][iCol] = 0;
  return 0;
}