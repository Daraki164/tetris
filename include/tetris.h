#ifndef TETRIS_H
  #define TETRIS_H

  #include <piece.h>
  #include <board.h>

  typedef enum ENUM_PANEL {
    PANEL_TITLE = 1,
    PANEL_BOARD,
    PANEL_NEXT,
    PANEL_SCORE,
    PANEL_CONTROLS
  }ENUM_PANEL;

  typedef struct STRUCT_GAME {
    STRUCT_BOARD stBoard;
    STRUCT_PIECE stPiece;
    STRUCT_PIECE stNext;
    unsigned long ulLastGravity;
    unsigned long ulGravityInterval;
    int bGameOver;
    unsigned long ulScore;
    unsigned long ulLines;
    unsigned long ulLevel;
    int bPaused;
  } STRUCT_GAME, *PSTRUCT_GAME;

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
  #define KEY_PAUSE  'P'
  #define KEY_DROP   ' '

  int iCreateInterface ();
  int iDrawTextCentered(int iType, const char *pszText);
  int iInitPiece       (PSTRUCT_PIECE pstPiece, int iType, int iX, int iY);
  int iInitNext        (PSTRUCT_PIECE pstPiece, int iType, int iX, int iY);
  int iHandleInput     (PSTRUCT_GAME pstGame);

  void vDrawInterface ();
 
  void vDrawPiece(const STRUCT_BOARD *pstBoard, const STRUCT_PIECE *pstPiece);
  void vDrawNext(const STRUCT_PIECE *pstPiece);
  void vPositionSpawn(PSTRUCT_PIECE pstPiece);

  int bMovePiece(const STRUCT_BOARD *pstBoard, PSTRUCT_PIECE pstPiece, int iDX, int iDY);
  int bRotatePiece(const STRUCT_BOARD *pstBoard, PSTRUCT_PIECE pstPiece);
  void vErasePiece(const STRUCT_BOARD *pstBoard, const STRUCT_PIECE *pstPiece);

  int iInitGravity(PSTRUCT_GAME pstGame);
  int iHandleGravity(PSTRUCT_GAME pstGame);
  int iStepDown(PSTRUCT_GAME pstGame);
  int iPromoteNext(PSTRUCT_GAME pstGame);
  int iGeneratePiece(PSTRUCT_PIECE pstPiece, int iX, int iY);
  int bInitScore(PSTRUCT_GAME pstGame);

  int iApplyClearedLines(PSTRUCT_GAME pstGame, int iLines);
  int iDrawScore(const STRUCT_GAME *pstGame);
  int iHardDrop(PSTRUCT_GAME pstGame);
#endif