#include "header.hpp"

void Initialize_Project() {
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(Window_Width, Window_Height, Project_Title);
  SetWindowPosition(Window_Pos_x, Window_Pos_y);
  SetTargetFPS(Max_FPS); 
}