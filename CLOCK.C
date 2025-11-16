#include <conio.h>
#include <dos.h>
#include <graphics.h>
#include <math.h>

const float DEGREES_PER_RADIAN = 180 / M_PI;
const int FALSE = 0;
const int TRUE = -1;

struct TimeStr {
  int Hours;
  int Minutes;
  int Seconds;
};

void AdvanceTime(struct TimeStr *CurrentTime) {
  if (CurrentTime->Seconds < 59) {
    CurrentTime->Seconds++;
  }
  else {
    CurrentTime->Seconds = 0;
    if (CurrentTime->Minutes < 59) {
      CurrentTime->Minutes++;
    }
    else {
      CurrentTime->Minutes = 0;
      if (CurrentTime->Hours < 12) {
        CurrentTime->Hours++;
      }
      else {
        CurrentTime->Hours = 0;
      }
    }
  }
}

void DisplayInformation() {
  setcolor(CYAN);
  outtextxy(8, 8, "Analog Clock v1.00 - by: Peter Swinkels, ***2025***");
  outtextxy(8, 16, "ESC = Quit   A/a = Adjust hours/minutes.");
}

void DrawHand(int Degrees, int Length, int HandColor) {
  float Radian = Degrees / DEGREES_PER_RADIAN;
  int x = (sin(Radian) * Length) + 320;
  int y = (cos(Radian) * Length) + 240;

  setcolor(HandColor);
  line(320, 240, x, y);
}

void DrawClock(struct TimeStr *CurrentTime) {
  int Degrees = 0;
  int MarkStart = 0;
  float Radian = 0;
  int x1 = 0;
  int y1 = 0;
  int x2 = 0;
  int y2 = 0;

  setcolor(YELLOW);

  while(Degrees < 360) {
    Degrees += 30;
    Radian = Degrees / DEGREES_PER_RADIAN;
    if (Degrees % 90 == 0) MarkStart = 100; else MarkStart = 125;
    x1 = (sin(Radian) * MarkStart) + 320;
    y1 = (cos(Radian) * MarkStart) + 240;
    x2 = (sin(Radian) * 150) + 320;
    y2 = (cos(Radian) * 150) + 240;
    line(x1, y1, x2, y2);
  };

  Degrees = (180 - (CurrentTime->Hours * 30)) - (CurrentTime->Minutes / 2);
  DrawHand(Degrees, 70, GREEN);

  Degrees = (180 - (CurrentTime->Minutes * 6));
  DrawHand(Degrees, 140, GREEN);

  Degrees = (180 - (CurrentTime->Seconds * 6));
  DrawHand(Degrees, 140, RED);

  setcolor(BLUE);
  circle(320, 240, 150);
  setcolor(WHITE);
  circle(320, 240, 4);
}

void EraseHands(struct TimeStr CurrentTime) {
  int Degrees = (180 - (CurrentTime.Hours * 30)) - (CurrentTime.Minutes / 2);
  DrawHand(Degrees, 70, BLACK);

  Degrees = (180 - (CurrentTime.Minutes * 6));
  DrawHand(Degrees, 140, BLACK);

  Degrees = (180 - (CurrentTime.Seconds * 6));
  DrawHand(Degrees, 140, BLACK);
}

int Initialize(struct TimeStr *CurrentTime) {
  struct time DOSTime = {0, 0, 0, 0};
  int GraphicsDriver = VGA;
  int GraphicsMode = VGAHI;
  int GraphicsResult = grOk;
  int Success = FALSE;

  initgraph(&GraphicsDriver, &GraphicsMode, "");
  GraphicsResult = graphresult();

  if (GraphicsResult == grOk) {
    gettime(&DOSTime);
    CurrentTime->Hours = (DOSTime.ti_hour > 12 ? DOSTime.ti_hour - 12 : DOSTime.ti_hour);
    CurrentTime->Minutes = DOSTime.ti_min;
    CurrentTime->Seconds = DOSTime.ti_sec;
    Success = TRUE;
  }
  else {
    printf("%s\n", grapherrormsg(GraphicsResult));
  }

  return Success;
}

int main () {
  struct TimeStr CurrentTime = {0, 0, 0};
  struct time DOSTime = {0, 0, 0, 0};
  int Done = FALSE;
  int KeyStroke = 0;
  unsigned char PreviousSeconds = 0;

  if (Initialize(&CurrentTime)) {
    DisplayInformation();
    DrawClock(&CurrentTime);
    while(!Done) {
      PreviousSeconds = DOSTime.ti_sec;
      gettime(&DOSTime);
      if (DOSTime.ti_sec != PreviousSeconds) {
        EraseHands(CurrentTime);
	AdvanceTime(&CurrentTime);
	DrawClock(&CurrentTime);
      }
      KeyStroke = 0;
      if (kbhit()) KeyStroke = getch();
      switch(KeyStroke) {
	case 27:
	  Done = TRUE;
          break;
        case 'A':
          EraseHands(CurrentTime);
          if (CurrentTime.Hours < 12) {
            CurrentTime.Hours++;
          }
          else {
            CurrentTime.Hours = 0;
          }
	  DrawClock(&CurrentTime);
          break;
        case 'a':
          EraseHands(CurrentTime);
          if (CurrentTime.Minutes < 59) {
            CurrentTime.Minutes++;
          }
          else {
            CurrentTime.Minutes = 0;
          }
	  DrawClock(&CurrentTime);
          break;
      }
    }
    closegraph();
  }
  return 0;
}