#include "header.hpp"

namespace {

void Handle_Fullscreen_Toggle() {
    const bool fullscreen_shortcut =
        IsKeyPressed(KEY_F11) ||
        ((IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT)) && IsKeyPressed(KEY_ENTER));

    if (!fullscreen_shortcut) {
        return;
    }

    if (!IsWindowFullscreen()) {
        App.Saved_Width = GetScreenWidth();
        App.Saved_Height = GetScreenHeight();
        const Vector2 pos = GetWindowPosition();
        App.Saved_Pos_X = static_cast<int>(pos.x);
        App.Saved_Pos_Y = static_cast<int>(pos.y);

        const int monitor = GetCurrentMonitor();
        SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
        ToggleFullscreen();
    } else {
        ToggleFullscreen();
        SetWindowSize(App.Saved_Width, App.Saved_Height);
        SetWindowPosition(App.Saved_Pos_X, App.Saved_Pos_Y);
    }
}

void Handle_Cube_Movement(float dt) {
    Vector3 move = { 0.0f, 0.0f, 0.0f };

    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) move.x += 1.0f;
    if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) move.x -= 1.0f;
    if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W) || IsKeyDown(KEY_Z)) move.z -= 1.0f;
    if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) move.z += 1.0f;

    // Normalize diagonal movement so speed stays consistent
    if (move.x != 0.0f && move.z != 0.0f) {
        constexpr float inv_sqrt2 = 0.70710678f;
        move.x *= inv_sqrt2;
        move.z *= inv_sqrt2;
    }

    App.User_Position.x += move.x * App.Move_Speed * dt;
    App.User_Position.z += move.z * App.Move_Speed * dt;
}

void Handle_Camera_Controls() {
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        App.Is_Camera_Look_Active = true;
        DisableCursor();
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
        App.Is_Camera_Look_Active = false;
        EnableCursor();
    }

    if (App.Is_Camera_Look_Active) {
        UpdateCamera(&App.Camera, CAMERA_FREE);
    }
}

void Draw_Hud(int screen_w, int screen_h) {
    DrawText("3D Cube Sandbox", 12, 10, 22, DARKGRAY);
    DrawText(
        TextFormat("Size: %d x %d (F11 / Alt+Enter fullscreen)", screen_w, screen_h),
        12, 36, 18, DARKGRAY
    );
    DrawText("Move: WASD/ZQSD/Arrows | Camera: Hold Right-Click", 12, 58, 18, GRAY);
    DrawFPS(12, 84);
}

} // namespace

void Loop_Project() {
    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();

        Handle_Fullscreen_Toggle();
        Handle_Cube_Movement(dt);
        Handle_Camera_Controls();

        const int current_w = GetScreenWidth();
        const int current_h = GetScreenHeight();

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(App.Camera);
            DrawPlane({ 0.0f, 0.0f, 0.0f }, { 32.0f, 32.0f }, LIGHTGRAY);
            DrawCube(App.User_Position, App.Cube_Size, App.Cube_Size, App.Cube_Size, RED);
            DrawCubeWires(App.User_Position, App.Cube_Size, App.Cube_Size, App.Cube_Size, MAROON);
            DrawGrid(20, 1.0f);
        EndMode3D();

        Draw_Hud(current_w, current_h);
        EndDrawing();
    }

    if (App.Is_Camera_Look_Active) {
        EnableCursor();
    }
}