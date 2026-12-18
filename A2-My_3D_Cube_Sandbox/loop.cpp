#include "header.hpp"

void Loop_Project() {
    while (!WindowShouldClose()) {
        dt = GetFrameTime();

        if (IsKeyPressed(KEY_F11) ||
            ((IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT)) && IsKeyPressed(KEY_ENTER))) {
            int monitor = GetCurrentMonitor();

            if (!IsWindowFullscreen()) {
                
                Window_Width = GetScreenWidth();
                Window_Height = GetScreenHeight();

                
                SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
                ToggleFullscreen();
            } else {
                ToggleFullscreen();
                SetWindowSize(Window_Width, Window_Height);
            }
        }

        int currentW = GetScreenWidth(); //
        int currentH = GetScreenHeight(); //

        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) User_Position.x += speed * dt;
        if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) User_Position.x -= speed * dt;
        if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_Z)) User_Position.z -= speed * dt;
        if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) User_Position.z += speed * dt;

        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            DisableCursor();
            UpdateCamera(&camera, CAMERA_FREE);
        } else {
            EnableCursor();  
        }


        BeginDrawing();
            ClearBackground(RAYWHITE);


            BeginMode3D(camera);
                DrawPlane((Vector3){ 0.0f, 0.0f, 0.0f }, (Vector2){ 32.0f, 32.0f }, LIGHTGRAY);
                DrawCube(User_Position, 2.0f, 2.0f, 2.0f, RED);
                DrawCubeWires(User_Position, 2.0f, 2.0f, 2.0f, MAROON);
                DrawGrid(20, 1.0f);
            EndMode3D();

            DrawText("3D Cube Sandbox", 10, 10, 20, DARKGRAY);
            DrawText(TextFormat("Size: %d x %d (F11 For fullscreen)", currentW, currentH), 20, 20, 20, DARKGRAY);
            DrawFPS(10, 40);
        EndDrawing();
    }
}