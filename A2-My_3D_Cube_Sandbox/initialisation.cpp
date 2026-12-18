#include "header.hpp"

void Initialize_Project() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(App.Window_Width, App.Window_Height, App.Project_Title);
    SetWindowPosition(App.Window_Pos_X, App.Window_Pos_Y);

    const int monitor = GetCurrentMonitor();
    const int refresh_rate = GetMonitorRefreshRate(monitor);
    const int target_fps = (refresh_rate > 0) ? refresh_rate : App.Max_FPS;
    App.Max_FPS = target_fps;
    App.Smoothed_FPS = static_cast<float>(target_fps);
    SetTargetFPS(target_fps);
}