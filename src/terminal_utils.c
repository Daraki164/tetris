#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <limits.h>
#include <unistd.h>
#include <errno.h>

#include <terminal_utils.h>

static int iDrawText(int iType, const char *pszText, int iLine, int bCentered);
static int bTextFits(const char *pszText, int iWidth);
static int bValidFG(int iColor);
static int bValidBG(int iColor);
static void vApplyAttr(const char *pszAttr);

static STRUCT_RECT_LIST gstRectList = {NULL, NULL};

int iReadKey(){
  unsigned char ucByte;
  ssize_t iRead;

  do{
    iRead = read(STDIN_FILENO, &ucByte, 1);
  } while(iRead == -1 && errno == EINTR);

  if(iRead == 1) return (int)ucByte;
  if(iRead == 0) return -1;
  return -2;
}

int iRestoreKeyboard(PSTRUCT_TERMIOS pstOriginal){
  if(pstOriginal == NULL) return 1;

  if(tcsetattr(STDIN_FILENO, TCSANOW, pstOriginal) == -1) return 1;
  return 0;
}

int iInitKeyboard(PSTRUCT_TERMIOS pstOriginal){
  STRUCT_TERMIOS stConfig;

  if(pstOriginal == NULL) return 1;

  if(tcgetattr(STDIN_FILENO, pstOriginal) == -1) return 1;

  stConfig = *pstOriginal;
  stConfig.c_lflag &= ~(ICANON | ECHO);
  stConfig.c_cc[VMIN] = 0;
  stConfig.c_cc[VTIME] = 0;

  if(tcsetattr(STDIN_FILENO, TCSANOW, &stConfig) == -1) return 1;

  return 0;
}

static int iDrawText(
  int iType, 
  const char *pszText,
  int iLine,
  int bCentered
){
  PSTRUCT_RECT pstRect = pstGetRect(iType);

  int iWidth, iLen, iLeft, ii;

  if(pstRect == NULL) return 1;
  iWidth = pstRect->iWidth - 2;

  if(iLine < 1 || iLine > pstRect->iHeight - 2 ||
     !bTextFits(pszText, iWidth)) return 1;

  iLen = (int)strlen(pszText);
  iLeft = bCentered ? (iWidth - iLen) / 2 : 0;
  vGotoXY(pstRect->iX + 1, pstRect->iY + iLine);

  printf("%s", ANSI_RESET);
  vSetColor(pstRect->iBGColor);
  vSetColor(pstRect->iTColor);

  for(ii = 0; ii < iLeft; ii++) putchar(' ');

  printf("%s", pszText);

  for(ii = 0; ii < iWidth - iLeft - iLen; ii++) putchar(' ');

  printf("%s", ANSI_RESET);
  return 0;
}

static int bTextFits(const char *pszText, int iWidth){
  const unsigned char *p;

  if(pszText == NULL || iWidth <= 0) return 0;
  if(strlen(pszText) > (size_t)iWidth) return 0;
  
  for(p = (const unsigned char *)pszText; *p; p++)
    if(*p < 32 || *p > 126) return 0;
  
  return 1;
}

static int bValidFG(int iColor){
  return iColor >= COLOR_FG_BLACK && iColor <= COLOR_FG_WHITE;
}

static int bValidBG(int iColor){
  return iColor >= COLOR_BG_BLACK && iColor <= COLOR_BG_WHITE;
}

int iDrawTextCentered(int iType, const char *pszText){
  PSTRUCT_RECT pstRect = pstGetRect(iType);
  int iWidth, iLen, iLeft, ii;
  int iLine;
  if(pstRect == NULL) return 1;
  
  iLine = pstRect->iHeight / 2;

  iWidth = pstRect->iWidth - 2;
  if(iLine < 1 || iLine > pstRect->iHeight - 2 ||
     !bTextFits(pszText, iWidth)) return 1;

  iLen = (int)strlen(pszText);
  iLeft = (iWidth - iLen) / 2;

  vGotoXY(pstRect->iX + 1, pstRect->iY + iLine);
  printf("%s", ANSI_RESET);
  vSetColor(pstRect->iBGColor);
  vSetColor(pstRect->iTColor);

  for(ii = 0; ii < iLeft; ii++) putchar(' ');

  printf("%s", pszText);

  for(ii = 0; ii < iWidth - iLeft - iLen; ii++) putchar(' ');

  printf("%s", ANSI_RESET);
  fflush(stdout);
  return 0;
}


static void vApplyAttr(const char *pszAttr){
  if(bIsTColor(pszAttr) || bIsBGColor(pszAttr))
    vPrintColor(pszAttr);

  else if(
    strcmp(pszAttr, BOLD_TEXT)      == 0 ||
    strcmp(pszAttr, DIM_TEXT)       == 0 ||
    strcmp(pszAttr, ITALIC_TEXT)    == 0 ||
    strcmp(pszAttr, UNDERLINE_TEXT) == 0 ||
    strcmp(pszAttr, INVERTION_TEXT) == 0 ||
    strcmp(pszAttr, TAXED_TEXT)     == 0
  )
    printf("%s", pszAttr);
}

void vFillArea(int iX, int iY, int iWidth, int iHeight, int iBGColor){
  int iRow, iCol;

  if(iX < 1 || iY < 1 || iWidth <= 0 || iHeight <= 0 ||
     !bValidBG(iBGColor)) return;

  if(iWidth - 1 > INT_MAX - iX || iHeight - 1 > INT_MAX - iY)
    return;

  printf("%s", ANSI_RESET);

  vSetColor(iBGColor);

  for(iRow = 0; iRow < iHeight; iRow++){
    vGotoXY(iX, iY + iRow);
    for(iCol = 0; iCol < iWidth; iCol++) putchar(' ');
  }

  printf("%s", ANSI_RESET);
  fflush(stdout);
}

void vSetColor(int iColor){
  if(bValidFG(iColor) || bValidBG(iColor))
    printf("\033[%dm", iColor);
}

int iDrawCentered(int iType, const char *pszText, int iLine){
  return iDrawText(iType, pszText, iLine, 1);
}

int iDrawLine(int iType, const char *pszText, int iLine){
  return iDrawText(iType, pszText, iLine, 0);
}

void vFreeRectList(){
  PSTRUCT_RECT pstWork = gstRectList.pstFirst;
  PSTRUCT_RECT pstNext;
  while(pstWork != NULL){
    pstNext = pstWork->pstNext;
    free(pstWork);
    pstWork = pstNext;
  }
  gstRectList.pstFirst = gstRectList.pstLast = NULL;
}

void vInitRectList(){
  vFreeRectList();
}


int iCreateRect(
  int iType,
  int iX,
  int iY,
  int iWidth,
  int iHeight,
  int iBGColor,
  int iTColor
){
  PSTRUCT_RECT pstNew;

  if(iType <= 0 || iX < 1 || iY < 1 ||
    iWidth < 3 || iHeight < 3 ||
    !bValidBG(iBGColor) || !bValidFG(iTColor)) return 1;

  if(iWidth - 1 > INT_MAX - iX || iHeight - 1 > INT_MAX - iY)
    return 1;

  if(pstGetRect(iType) != NULL) return 1;
  pstNew = malloc(sizeof(STRUCT_RECT));
  if(pstNew == NULL) return -1;

  pstNew-> iType    = iType;
  pstNew-> iX       = iX;
  pstNew-> iY       = iY;
  pstNew-> iWidth   = iWidth;
  pstNew-> iHeight  = iHeight;
  pstNew-> iBGColor = iBGColor;
  pstNew-> iTColor  = iTColor;
  pstNew-> pstNext  = NULL;
  
  if(gstRectList.pstFirst == NULL) 
    gstRectList.pstFirst = gstRectList.pstLast = pstNew;
  else{
    gstRectList.pstLast->pstNext = pstNew;
    gstRectList.pstLast = pstNew;
  }

  return 0;
}

PSTRUCT_RECT pstGetRect(int iType){
  PSTRUCT_RECT pstWork = gstRectList.pstFirst;
  if(pstWork == NULL) return NULL;

  for(; pstWork != NULL ; pstWork = pstWork->pstNext){
    if(pstWork->iType == iType) return pstWork;
  }
  return NULL;
}

int iGetBGColor(int iType){
  PSTRUCT_RECT pstRect = pstGetRect(iType);
  return pstRect != NULL ? pstRect->iBGColor : NO_COLOR;
}

int iGetTColor(int iType){
  PSTRUCT_RECT pstRect = pstGetRect(iType);
  return pstRect != NULL ? pstRect->iTColor : NO_COLOR;
}

void vFillRect(int iType){
  PSTRUCT_RECT pstRect = pstGetRect(iType);
  if(pstRect == NULL) return;
  vFillArea(
    pstRect->iX + 1,
    pstRect->iY + 1,
    pstRect->iWidth - 2,
    pstRect->iHeight - 2,
    pstRect->iBGColor
  );
}

void vDrawBox(int iType){
  PSTRUCT_RECT pstRect = pstGetRect(iType);

  int iX, iY, iW, iH;

  if(pstRect == NULL) return;

  iX = pstRect->iX;
  iY = pstRect->iY;
  iW = pstRect->iWidth;
  iH = pstRect->iHeight;

  printf("%s", ANSI_RESET);
  vSetColor(pstRect->iTColor);

  vGotoXY(iX, iY);
  printf("%s", BOX_TOP_LEFT);
  vDrawHLine(iX + 1, iY, iW - 2);

  vGotoXY(iX + (iW - 1), iY);
  printf("%s", BOX_TOP_RIGHT);

  vDrawVLine(iX, iY + 1, iH - 2);
  vDrawVLine(iX + (iW - 1), iY + 1, iH - 2);

  vGotoXY(iX, iY + (iH - 1));
  printf("%s", BOX_BOTTOM_LEFT);
  vDrawHLine(iX + 1, iY + (iH - 1), iW - 2);
  
  vGotoXY(iX + (iW - 1), iY + (iH - 1));
  printf("%s", BOX_BOTTOM_RIGHT);
  printf("%s", ANSI_RESET);
}

void vDrawVLine(int iX, int iY, int iHeight){
  int ii;

  if(iX < 1 || iY < 1 || iHeight <= 0) return;
  if(iHeight - 1 > INT_MAX - iY) return;

  for(ii = 0; ii < iHeight; ii++){
    vGotoXY(iX, iY + ii);
    printf("%s", BOX_VERTICAL);
  }
}

void vDrawHLine(int iX, int iY, int iWidth){
  int ii;
  if(iX < 1 || iY < 1 || iWidth <= 0) return;
  if(iWidth - 1 > INT_MAX - iX) return;
  vGotoXY(iX, iY);
  for(ii = 0; ii < iWidth; ii++)
    printf("%s", BOX_HORIZONTAL);
}

void vShowCursor(int bShow){
  if(bShow)
    printf(CUR_SHOW);
  else
    printf(CUR_HIDE);
}

void vSaveCursor(){
  printf(CUR_SAVE);
}

void vRestoreCursor(){
  printf(CUR_RESTORE);
}

void vClearLine(){
  printf(CLEAR_FULL_LINE);
}

void vClearScreen(){
  printf(ANSI_RESET);
  printf(CLEAR_SCREEN);
  vGotoXY(1,1);
}

void vGotoXY(int iX, int iY){
  if(iX < 1 || iY < 1) return;
  printf("%s%d;%d%s", ANSI_PREFIX_INIT, iY, iX, CUR_LINE_END);
}

void vPrintColor(const char *pszColor){
  if(bIsTColor(pszColor) || bIsBGColor(pszColor))
    printf("\033[%sm", pszColor);
}

int bIsBGColor(const char *pszColor){
  return pszColor != NULL && strlen(pszColor) == 2 &&
         pszColor[0] == '4' && pszColor[1] >= '0' && 
         pszColor[1] <= '7';
}

int bIsTColor (const char *pszColor){
  return pszColor != NULL && strlen(pszColor) == 2 &&
         pszColor[0] == '3' && pszColor[1] >= '0' && 
         pszColor[1] <= '7';

}

void vPrintFormatted(const char *pszText, ...){
  va_list args; 

  const char *pszAttr;

  if(pszText == NULL) return;
  printf("%s", ANSI_RESET);

  va_start(args, pszText);
  while((pszAttr = va_arg(args, const char *)) != ANSI_END)
    vApplyAttr(pszAttr);

  va_end(args);
  printf("%s%s", pszText, ANSI_RESET);
}

void vPrintProgress(int iPercent){
  if(iPercent < 0) iPercent = 0;
  if(iPercent > 100) iPercent = 100;
  printf("Progresso: %3d%%\r", iPercent);
  fflush(stdout);
}

void vPrintCentered(const char *pszText, int iWidth, ...){
  va_list args;

  const char *pszAttr;
  int iLen, iLeft, ii;

  if(!bTextFits(pszText, iWidth)) return;

  iLen = (int)strlen(pszText);
  iLeft = (iWidth - iLen) / 2;
  printf("%s", ANSI_RESET);

  va_start(args, iWidth);
  while((pszAttr = va_arg(args, const char *)) != ANSI_END)
    vApplyAttr(pszAttr);

  va_end(args);

  for(ii = 0; ii < iLeft; ii++) putchar(' ');

  printf("%s", pszText);

  for(ii = 0; ii < iWidth - iLen - iLeft; ii++) putchar(' ');

  printf("%s", ANSI_RESET);
}

void vPrintSeparator(char cChar, int iWidth){
  int ii;
  if(iWidth <= 0 || cChar < 32 || cChar > 126) return;

  for(ii = 0; ii < iWidth; ii++) putchar(cChar);

  putchar('\n');
}

void vPrintLine(const char *pszText, int bNewLine){
  if(pszText == NULL) return;
  printf("%s", pszText);
  if(bNewLine) putchar('\n');
}
void vPrintBar(int iValue, int iMax, int iWidth, const char *pszColor){
  int iFull, ii;

  if(!bIsBGColor(pszColor) || iMax <= 0 || iWidth <= 0) return;
  if(iWidth > 100) iWidth = 100;
  if(iValue < 0) iValue = 0;
  if(iValue > iMax) iValue = iMax;

  iFull = (int)(((double)iValue / iMax) * iWidth);

  printf("%s[", ANSI_RESET);
  vPrintColor(pszColor);

  for(ii = 0; ii < iFull; ii++) putchar(' ');

  printf("%s", ANSI_RESET);

  for(ii = iFull; ii < iWidth; ii++) putchar(' ');

  putchar(']');
}