#ifndef TERMINAL_UTILS_H
  #define TERMINAL_UTILS_H

  #include<termios.h>

  typedef struct STRUCT_RECT{
    int iType;
    int iX;
    int iY;
    int iWidth;
    int iHeight;
    int iBGColor;
    int iTColor;
    struct STRUCT_RECT *pstNext;
  }STRUCT_RECT, *PSTRUCT_RECT;

  typedef struct STRUCT_RECT_LIST{
    PSTRUCT_RECT pstFirst;
    PSTRUCT_RECT pstLast;
  }STRUCT_RECT_LIST, *PSTRUCT_RECT_LIST;

  typedef struct termios STRUCT_TERMIOS;
  typedef struct termios *PSTRUCT_TERMIOS;

  #define ANSI_RESET  "\033[0m"
  #define ANSI_END   ((const char *)0)

  #define COLOR_FG_BLACK   30
  #define COLOR_FG_RED     31
  #define COLOR_FG_GREEN   32
  #define COLOR_FG_YELLOW  33
  #define COLOR_FG_BLUE    34
  #define COLOR_FG_MAGENTA 35
  #define COLOR_FG_CYAN    36
  #define COLOR_FG_WHITE   37

  #define COLOR_BG_BLACK   40
  #define COLOR_BG_RED     41
  #define COLOR_BG_GREEN   42
  #define COLOR_BG_YELLOW  43
  #define COLOR_BG_BLUE    44
  #define COLOR_BG_MAGENTA 45
  #define COLOR_BG_CYAN    46
  #define COLOR_BG_WHITE   47
  #define NO_COLOR 0

  #define ANSI_STRINGIFY(x) #x
  #define ANSI_EXPAND(x) ANSI_STRINGIFY(x)

  #define TCOLOR_BLACK    ((const char *)ANSI_EXPAND(COLOR_FG_BLACK))
  #define TCOLOR_RED      ((const char *)ANSI_EXPAND(COLOR_FG_RED))
  #define TCOLOR_GREEN    ((const char *)ANSI_EXPAND(COLOR_FG_GREEN))
  #define TCOLOR_YELLOW   ((const char *)ANSI_EXPAND(COLOR_FG_YELLOW))
  #define TCOLOR_BLUE     ((const char *)ANSI_EXPAND(COLOR_FG_BLUE))
  #define TCOLOR_MAGENTA  ((const char *)ANSI_EXPAND(COLOR_FG_MAGENTA))
  #define TCOLOR_CIAN     ((const char *)ANSI_EXPAND(COLOR_FG_CYAN))
  #define TCOLOR_WHITE    ((const char *)ANSI_EXPAND(COLOR_FG_WHITE))

  #define BGCOLOR_BLACK   ((const char *)ANSI_EXPAND(COLOR_BG_BLACK))
  #define BGCOLOR_RED     ((const char *)ANSI_EXPAND(COLOR_BG_RED))
  #define BGCOLOR_GREEN   ((const char *)ANSI_EXPAND(COLOR_BG_GREEN))
  #define BGCOLOR_YELLOW  ((const char *)ANSI_EXPAND(COLOR_BG_YELLOW))
  #define BGCOLOR_BLUE    ((const char *)ANSI_EXPAND(COLOR_BG_BLUE))
  #define BGCOLOR_MAGENTA ((const char *)ANSI_EXPAND(COLOR_BG_MAGENTA))
  #define BGCOLOR_CIAN    ((const char *)ANSI_EXPAND(COLOR_BG_CYAN))
  #define BGCOLOR_WHITE   ((const char *)ANSI_EXPAND(COLOR_BG_WHITE))

  #define ANSI_PREFIX_INIT ((const char *)"\033[")
  #define ANSI_LINE_END "m"
  #define CUR_LINE_END "H"

  #define CUR_CLEAR_SCREEN_FINAL ((const char *)"\033[0J")
  #define CUR_CLEAR_SCREEN_INIT  ((const char *)"\033[1J")
  #define CLEAR_SCREEN           ((const char *)"\033[2J")
  #define CLEAR_FULL_LINE        ((const char *)"\033[2K")
  #define CUR_CLEAR_LINE_FINAL   ((const char *)"\033[K")
  #define CUR_SAVE               ((const char *)"\033[s")
  #define CUR_RESTORE            ((const char *)"\033[u")
  #define CUR_HIDE               ((const char *)"\033[?25l")
  #define CUR_SHOW               ((const char *)"\033[?25h")

  #define BOLD_TEXT      ((const char *)"\033[1m")
  #define DIM_TEXT       ((const char *)"\033[2m")
  #define ITALIC_TEXT    ((const char *)"\033[3m")
  #define UNDERLINE_TEXT ((const char *)"\033[4m")
  #define INVERTION_TEXT ((const char *)"\033[7m")
  #define TAXED_TEXT     ((const char *)"\033[9m")

  #define BOX_HORIZONTAL   "─"
  #define BOX_VERTICAL     "│"
  #define BOX_TOP_LEFT     "╭"
  #define BOX_TOP_RIGHT    "╮"
  #define BOX_BOTTOM_LEFT  "╰"
  #define BOX_BOTTOM_RIGHT "╯"

  void vGotoXY       (int iX, int iY);
  void vClearScreen  (void);
  void vClearLine    (void);
  void vSaveCursor   (void);
  void vRestoreCursor(void);
  void vShowCursor   (int bShow);

  void vPrintFormatted(const char *pszText, ...);

  void vPrintLine     (const char *pszText, int bNewLine);
  void vPrintSeparator(char cChar, int iWidth);
  void vPrintCentered (const char *pszText, int iWidth, ...);
  void vPrintProgress (int iPercent);
  void vPrintBar      (int iValue, int iMax, int iWidth, const char *pszColor);
  void vPrintColor    (const char *pszColor);

  void vDrawHLine   (int iX, int iY, int iWidth);
  void vDrawVLine   (int iX, int iY, int iHeight); 
  void vDrawBox     (int iType);
  void vFillRect    (int iType);
  void vFillArea    (int iX, int iY, int iWidth, int iHeight, int iBGColor);
  void vInitRectList();
  void vSetColor    (int iColor);
  void vFreeRectList();
  
  int bIsTColor (const char *pszColor);
  int bIsBGColor(const char *pszColor);

  int iGetTColor (int iType);
  int iGetBGColor(int iType);

  PSTRUCT_RECT pstGetRect(int iType);
  int iCreateRect(
    int iType,
    int iX,
    int iY,
    int iWidth,
    int iHeight,
    int iBGColor,
    int iTColor
  );


  int iDrawLine     (int iType, const char *pszText, int iLine);
  int iDrawCentered (int iType, const char *pszText, int iLine);

  int iInitKeyboard   (PSTRUCT_TERMIOS pstOriginal);
  int iRestoreKeyboard(PSTRUCT_TERMIOS pstOriginal); 
  int iReadKey        ();

#endif