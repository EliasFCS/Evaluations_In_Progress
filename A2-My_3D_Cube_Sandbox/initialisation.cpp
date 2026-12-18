#include "header.hpp"

void Initialize_Project() {
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  void InitWindow(int Window_Width, int Window_Height, const char *Project_Title);
  void SetWindowPosition(int Window_Pos_x, int Window_Pos_y);
  SetTargetFPS(Max_FPS); 
}