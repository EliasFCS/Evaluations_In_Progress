#include "header.hpp"

void Initialize_Project() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(App.Window_Width, App.Window_Height, App.Project_Title);
    SetWindowPosition(App.Window_Pos_X, App.Window_Pos_Y);
    SetTargetFPS(App.Max_FPS);
}