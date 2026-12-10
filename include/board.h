#ifndef BOARD_H
  #define BOARD_H
  #include <piece.h>
  #include <terminal_utils.h>

  #define BOARD_WIDTH 10
  #define BOARD_HEIGHT 20
  #define CELL_WIDTH 2

  typedef struct STRUCT_BOARD {
    int aiMatrix[BOARD_HEIGHT][BOARD_WIDTH];
    int aiColor[BOARD_HEIGHT][BOARD_WIDTH];
    PSTRUCT_RECT pstRect;
  } STRUCT_BOARD, *PSTRUCT_BOARD;

  void vDrawCell(const STRUCT_BOARD *pstBoard, int iX, int iY, int iColor);
  void vLockPiece(PSTRUCT_BOARD pstBoard, const STRUCT_PIECE *pstPiece);
  void vDrawBoard(const STRUCT_BOARD *pstBoard);

  int iInitBoard(PSTRUCT_BOARD pstBoard);
  int bCanPlacePiece(const STRUCT_BOARD *pstBoard, const STRUCT_PIECE *pstPiece);
  int bIsPieceOnBoard(const STRUCT_PIECE *pstPiece);

  int bIsLineFull(const STRUCT_BOARD *pstBoard, int iRow);
  int iClearFullLines(PSTRUCT_BOARD pstBoard);

#endif