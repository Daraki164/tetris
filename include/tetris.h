#ifndef TETRIS_H
  #define TETRIS_H

  #define BOARD_WIDTH 10
  #define BOARD_HEIGHT 20
  #define CELL_WIDTH 2
  #define PIECE_SIZE 4

typedef enum ENUM_PIECE {
  PIECE_I = 0, 
  PIECE_O, 
  PIECE_T, 
  PIECE_S,
  PIECE_Z, 
  PIECE_J, 
  PIECE_L, 
  PIECE_COUNT
}ENUM_PIECE;

typedef struct STRUCT_PIECE {
  int iMatrix[PIECE_SIZE][PIECE_SIZE];
  int iX;
  int iY;
  int iColor;
  int iRotationSize;
  ENUM_PIECE eType;
}STRUCT_PIECE, *PSTRUCT_PIECE;


typedef enum ENUM_PANEL {
  PANEL_TITLE = 1,
  PANEL_BOARD,
  PANEL_NEXT,
  PANEL_SCORE,
  PANEL_CONTROLS
}ENUM_PANEL;


  #define TITLE    1
  #define BOARD    2
  #define NEXT     3
  #define SCORE    4
  #define CONTROLS 5

  #define KEY_LEFT   'A'
  #define KEY_RIGHT  'D'
  #define KEY_ROTATE 'W'
  #define KEY_DOWN   'S'
  #define KEY_QUIT   'Q'

  int iCreateInterface ();
  int iDrawTextCentered(int iType, const char *pszText);
  int iInitPiece       (PSTRUCT_PIECE pstPiece, int iType, int iX, int iY);
  int iInitNext        (PSTRUCT_PIECE pstPiece, int iType, int iX, int iY);
  int iHandleInput     (PSTRUCT_PIECE pstPiece);

  void vDrawInterface ();
  void vDrawCell(int iX, int iY, int iColor);
  void vDrawPiece(const STRUCT_PIECE *pstPiece);
  void vDrawNext(const PSTRUCT_PIECE pstPiece);

  void vMovePiece  (PSTRUCT_PIECE pstPiece, int iDX, int iDY);
  void vErasePiece (const STRUCT_PIECE *pstPiece);
  void vRotatePiece(PSTRUCT_PIECE pstPiece);

  int iGetPieceMaxX(PSTRUCT_PIECE pstPiece);
  int iGetPieceMaxY(PSTRUCT_PIECE pstPiece);
  int iGetPieceMinX(PSTRUCT_PIECE pstPiece);
  int iGetPieceMinY(PSTRUCT_PIECE pstPiece);
  
#endif