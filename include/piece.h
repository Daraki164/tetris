#ifndef PIECE_H
  #define PIECE_H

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

  int iGetPieceMaxX(const STRUCT_PIECE *pstPiece);
  int iGetPieceMaxY(const STRUCT_PIECE *pstPiece);
  int iGetPieceMinX(const STRUCT_PIECE *pstPiece);
  int iGetPieceMinY(const STRUCT_PIECE *pstPiece);

#endif