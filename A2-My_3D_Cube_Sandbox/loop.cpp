#include "header.hpp"

namespace {

constexpr float Min_Pitch = 0.10f;
constexpr float Max_Pitch = 1.35f;
constexpr float Min_Distance = 4.0f;
constexpr float Max_Distance = 32.0f;

float Clamp_Float(float value, float min_val, float max_val) {
    if (value < min_val) return min_val;
    if (value > max_val) return max_val;
    return value;
}

RenderTexture2D Create_Scaled_Target(int width, int height, float scale) {
    const int target_w = (width  * scale < 1.0f) ? 1 : static_cast<int>(width  * scale);
    const int target_h = (height * scale < 1.0f) ? 1 : static_cast<int>(height * scale);

    RenderTexture2D target = LoadRenderTexture(target_w, target_h);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);
    return target;
}

Texture2D Create_Crisp_Floor_Texture() {
    constexpr int cell_px = 64;
    Image img = GenImageColor(cell_px * 2, cell_px * 2, RAYWHITE);

    // Subtle checker + crisp border lines to prevent 3D aliasing
    ImageDrawRectangle(&img, 0, 0, cell_px, cell_px, Color{ 232, 235, 240, 255 });
    ImageDrawRectangle(&img, cell_px, cell_px, cell_px, cell_px, Color{ 232, 235, 240, 255 });

    const Color border_color = { 180, 186, 196, 255 };
    ImageDrawRectangleLines(&img, 0, 0, cell_px * 2, cell_px * 2, border_color);
    ImageDrawRectangleLines(&img, 1, 1, cell_px * 2 - 2, cell_px * 2 - 2, border_color);

    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);

    if (App.Use_Mipmaps) {
        GenTextureMipmaps(&tex);
        SetTextureFilter(tex, TEXTURE_FILTER_TRILINEAR);
    } else {
        SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
    }
    SetTextureWrap(tex, TEXTURE_WRAP_REPEAT);
    return tex;
}

void Apply_Floor_Filter(Texture2D &tex) {
    if (App.Use_Mipmaps) {
        if (tex.mipmaps <= 1) {
            GenTextureMipmaps(&tex);
        }
        SetTextureFilter(tex, TEXTURE_FILTER_TRILINEAR);
    } else {
        SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
    }
}

void Draw_Thick_Cube_Edges(Vector3 pos, float size, float thickness, Color color) {
    const float h = size * 0.5f;
    const float t = thickness;

    // 4 vertical edges
    const float sx[2] = { -h, h };
    const float sz[2] = { -h, h };
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            DrawCube({ pos.x + sx[i], pos.y, pos.z + sz[j] }, t, size + t, t, color);
        }
    }
    // 4 horizontal X edges
    const float sy[2] = { -h, h };
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            DrawCube({ pos.x, pos.y + sy[i], pos.z + sz[j] }, size + t, t, t, color);
        }
    }
    // 4 horizontal Z edges
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            DrawCube({ pos.x + sx[i], pos.y + sy[j], pos.z }, t, t, size + t, color);
        }
    }
}

void Resolve_Horizontal_Collisions(const std::vector<Obstacle_Cube> &obstacles) {
    const float half_player = App.Cube_Size * 0.5f;

    for (const Obstacle_Cube &obs : obstacles) {
        const float half_obs = obs.size * 0.5f;

        // Ignorer un obstacle si le joueur est clairement au-dessus ou en dessous
        const float overlap_y =
            std::min(App.User_Position.y + half_player, obs.position.y + half_obs) -
            std::max(App.User_Position.y - half_player, obs.position.y - half_obs);
        if (overlap_y <= 0.05f) {
            continue;
        }

        const float overlap_x =
            std::min(App.User_Position.x + half_player, obs.position.x + half_obs) -
            std::max(App.User_Position.x - half_player, obs.position.x - half_obs);
        const float overlap_z =
            std::min(App.User_Position.z + half_player, obs.position.z + half_obs) -
            std::max(App.User_Position.z - half_player, obs.position.z - half_obs);

        if (overlap_x <= 0.0f || overlap_z <= 0.0f) {
            continue;
        }

        // Pousser uniquement sur l'axe de pénétration la plus faible
        if (overlap_x < overlap_z) {
            const float sign = (App.User_Position.x < obs.position.x) ? -1.0f : 1.0f;
            App.User_Position.x += sign * overlap_x;
        } else {
            const float sign = (App.User_Position.z < obs.position.z) ? -1.0f : 1.0f;
            App.User_Position.z += sign * overlap_z;
        }
    }
}

void Resolve_Vertical_Collisions(const std::vector<Obstacle_Cube> &obstacles) {
    const float half_player = App.Cube_Size * 0.5f;
    const float player_bottom = App.User_Position.y - half_player;
    const float player_top = App.User_Position.y + half_player;

    for (const Obstacle_Cube &obs : obstacles) {
        const float half_obs = obs.size * 0.5f;

        const float overlap_x =
            std::min(App.User_Position.x + half_player, obs.position.x + half_obs) -
            std::max(App.User_Position.x - half_player, obs.position.x - half_obs);
        const float overlap_z =
            std::min(App.User_Position.z + half_player, obs.position.z + half_obs) -
            std::max(App.User_Position.z - half_player, obs.position.z - half_obs);

        if (overlap_x <= 0.0f || overlap_z <= 0.0f) {
            continue;
        }

        const float obs_bottom = obs.position.y - half_obs;
        const float obs_top = obs.position.y + half_obs;

        if (player_bottom < obs_top && player_top > obs_bottom) {
            if (App.Velocity_Y <= 0.0f && (obs_top - player_bottom) <= (player_top - obs_bottom)) {
                App.User_Position.y = obs_top + half_player;
                App.Velocity_Y = 0.0f;
                App.Is_Grounded = true;
            } else if (App.Velocity_Y > 0.0f) {
                App.User_Position.y = obs_bottom - half_player;
                App.Velocity_Y = 0.0f;
            }
        }
    }
}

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

void Handle_Quality_Controls(Texture2D &floor_tex) {
    if (IsKeyPressed(KEY_G)) {
        App.Auto_Quality = !App.Auto_Quality;
        App.Quality_Adjust_Cooldown = 0.0f;
    }

    if (IsKeyPressed(KEY_KP_ADD) || IsKeyPressed(KEY_EQUAL)) {
        App.Auto_Quality = false;
        App.Render_Scale = Clamp_Float(App.Render_Scale + 0.25f, App.Min_Render_Scale, App.Max_Render_Scale);
    }

    if (IsKeyPressed(KEY_KP_SUBTRACT) || IsKeyPressed(KEY_MINUS)) {
        App.Auto_Quality = false;
        App.Render_Scale = Clamp_Float(App.Render_Scale - 0.25f, App.Min_Render_Scale, App.Max_Render_Scale);
    }

    if (IsKeyPressed(KEY_M)) {
        App.Use_Mipmaps = !App.Use_Mipmaps;
        Apply_Floor_Filter(floor_tex);
    }
}

void Handle_Adaptive_Quality(float dt) {
    const int fps = GetFPS();
    if (fps > 0) {
        const float alpha = Clamp_Float(dt * 4.0f, 0.0f, 1.0f);
        App.Smoothed_FPS += (static_cast<float>(fps) - App.Smoothed_FPS) * alpha;
    }

    if (!App.Auto_Quality) {
        return;
    }

    if (App.Quality_Adjust_Cooldown > 0.0f) {
        App.Quality_Adjust_Cooldown -= dt;
        return;
    }

    const float target = (App.Max_FPS > 0) ? static_cast<float>(App.Max_FPS) : 60.0f;

    if (App.Smoothed_FPS < target * 0.85f && App.Render_Scale > App.Min_Render_Scale) {
        App.Render_Scale = Clamp_Float(App.Render_Scale - 0.10f, App.Min_Render_Scale, App.Max_Render_Scale);
        App.Quality_Adjust_Cooldown = 1.5f;
    } else if (App.Smoothed_FPS >= target * 0.98f && App.Render_Scale < App.Max_Render_Scale) {
        App.Render_Scale = Clamp_Float(App.Render_Scale + 0.10f, App.Min_Render_Scale, App.Max_Render_Scale);
        App.Quality_Adjust_Cooldown = 2.5f;
    }
}

void Handle_Camera_Orbit() {
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        App.Is_Camera_Look_Active = true;
        DisableCursor();
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
        App.Is_Camera_Look_Active = false;
        EnableCursor();
    }

    if (App.Is_Camera_Look_Active) {
        const Vector2 delta = GetMouseDelta();
        App.Camera_Yaw -= delta.x * App.Mouse_Sensitivity;
        App.Camera_Pitch = Clamp_Float(
            App.Camera_Pitch + delta.y * App.Mouse_Sensitivity,
            Min_Pitch,
            Max_Pitch
        );
    }

    const float wheel = GetMouseWheelMove();
    if (wheel != 0.0f) {
        App.Camera_Distance = Clamp_Float(
            App.Camera_Distance - wheel * 1.5f,
            Min_Distance,
            Max_Distance
        );
    }
}

void Handle_Character_Movement(float dt, const std::vector<Obstacle_Cube> &obstacles) {
    float forward_input = 0.0f;
    float right_input = 0.0f;

    if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W) || IsKeyDown(KEY_Z)) forward_input += 1.0f;
    if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S))                      forward_input -= 1.0f;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))                      right_input   += 1.0f;
    if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A))                      right_input   -= 1.0f;

    const float forward_x = -std::cos(App.Camera_Pitch) * std::sin(App.Camera_Yaw);
    const float forward_z = -std::cos(App.Camera_Pitch) * std::cos(App.Camera_Yaw);
    const float right_x   =  std::cos(App.Camera_Yaw);
    const float right_z   = -std::sin(App.Camera_Yaw);

    float move_x = forward_x * forward_input + right_x * right_input;
    float move_z = forward_z * forward_input + right_z * right_input;

    const float len_sq = move_x * move_x + move_z * move_z;
    if (len_sq > 1.0f) {
        const float inv_len = 1.0f / std::sqrt(len_sq);
        move_x *= inv_len;
        move_z *= inv_len;
    }

    const float half_cube = App.Cube_Size * 0.5f;
    const float max_bound = App.Arena_Half_Size - half_cube;

    // 1. Déplacement horizontal + collisions latérales
    App.User_Position.x = Clamp_Float(App.User_Position.x + move_x * App.Move_Speed * dt, -max_bound, max_bound);
    App.User_Position.z = Clamp_Float(App.User_Position.z + move_z * App.Move_Speed * dt, -max_bound, max_bound);
    Resolve_Horizontal_Collisions(obstacles);

    // 2. Saut
    if (IsKeyPressed(KEY_SPACE) && App.Is_Grounded) {
        App.Velocity_Y = App.Jump_Force;
        App.Is_Grounded = false;
    }

    // 3. Gravité + collisions verticales
    App.Is_Grounded = false;
    App.Velocity_Y -= App.Gravity * dt;
    App.User_Position.y += App.Velocity_Y * dt;

    Resolve_Vertical_Collisions(obstacles);

    if (App.User_Position.y <= half_cube) {
        App.User_Position.y = half_cube;
        App.Velocity_Y = 0.0f;
        App.Is_Grounded = true;
    }
}

void Update_Third_Person_Camera() {
    const float half_cube = App.Cube_Size * 0.5f;
    const Vector3 target = {
        App.User_Position.x,
        App.User_Position.y + half_cube,
        App.User_Position.z
    };

    const float horiz_dist = App.Camera_Distance * std::cos(App.Camera_Pitch);
    App.Camera.target = target;
    App.Camera.position = {
        target.x + horiz_dist * std::sin(App.Camera_Yaw),
        target.y + App.Camera_Distance * std::sin(App.Camera_Pitch),
        target.z + horiz_dist * std::cos(App.Camera_Yaw)
    };
}

void Draw_Hud(int screen_w, int screen_h, int rt_w, int rt_h) {
    const char *mode = App.Auto_Quality ? "AUTO" : "MANUAL";
    DrawText("3D Cube Sandbox", 12, 10, 22, DARKGRAY);
    DrawText(
        TextFormat(
            "Window: %d x %d | 3D: %d x %d (%.2fx, %s, cap %d FPS)",
            screen_w, screen_h, rt_w, rt_h, App.Render_Scale, mode, App.Max_FPS
        ),
        12, 36, 18, DARKGRAY
    );
    DrawText("Move: WASD/ZQSD/Arrows | Jump: Space | Orbit: Hold Right-Click | Zoom: Wheel", 12, 58, 18, GRAY);
    DrawText("Quality: G auto/manual | +/- scale | M mipmaps | F11 fullscreen", 12, 80, 18, GRAY);
    DrawFPS(12, 106);
}

} // namespace

void Loop_Project() {
    int last_w = GetScreenWidth();
    int last_h = GetScreenHeight();
    float last_scale = App.Render_Scale;

    RenderTexture2D scene_target = Create_Scaled_Target(last_w, last_h, last_scale);
    Texture2D floor_tex = Create_Crisp_Floor_Texture();

    const std::vector<Obstacle_Cube> &obstacles = Zone_Obstacles();

    // Tile texture across the arena floor
    Mesh floor_mesh = GenMeshPlane(App.Arena_Half_Size * 2.0f, App.Arena_Half_Size * 2.0f, 1, 1);
    for (int i = 0; i < floor_mesh.vertexCount * 2; i += 2) {
        floor_mesh.texcoords[i]     *= 16.0f;
        floor_mesh.texcoords[i + 1] *= 16.0f;
    }
    UpdateMeshBuffer(floor_mesh, 1, floor_mesh.texcoords, floor_mesh.vertexCount * 2 * sizeof(float), 0);

    Model floor_model = LoadModelFromMesh(floor_mesh);
    floor_model.materials[0].maps[MATERIAL_MAP_ALBEDO].texture = floor_tex;

    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();

        Handle_Fullscreen_Toggle();
        Handle_Quality_Controls(floor_tex);
        Handle_Adaptive_Quality(dt);
        Handle_Camera_Orbit();
        Handle_Character_Movement(dt, obstacles);
        Update_Third_Person_Camera();

        const int current_w = GetScreenWidth();
        const int current_h = GetScreenHeight();

        if (current_w != last_w || current_h != last_h || App.Render_Scale != last_scale) {
            UnloadRenderTexture(scene_target);
            last_w = current_w;
            last_h = current_h;
            last_scale = App.Render_Scale;
            scene_target = Create_Scaled_Target(last_w, last_h, last_scale);
        }

        BeginTextureMode(scene_target);
            ClearBackground(RAYWHITE);
            BeginMode3D(App.Camera);
                DrawModel(floor_model, { 0.0f, 0.0f, 0.0f }, 1.0f, WHITE);
                Zone(Draw_Thick_Cube_Edges);
                DrawCube(App.User_Position, App.Cube_Size, App.Cube_Size, App.Cube_Size, RED);
                Draw_Thick_Cube_Edges(App.User_Position, App.Cube_Size, 0.045f, MAROON);
            EndMode3D();
        EndTextureMode();

        BeginDrawing();
            ClearBackground(RAYWHITE);

            const Rectangle src = {
                0.0f, 0.0f,
                static_cast<float>(scene_target.texture.width),
                -static_cast<float>(scene_target.texture.height)
            };
            const Rectangle dst = {
                0.0f, 0.0f,
                static_cast<float>(current_w),
                static_cast<float>(current_h)
            };
            DrawTexturePro(scene_target.texture, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);

            Draw_Hud(current_w, current_h, scene_target.texture.width, scene_target.texture.height);
        EndDrawing();
    }

    UnloadModel(floor_model);
    UnloadTexture(floor_tex);
    UnloadRenderTexture(scene_target);

    if (App.Is_Camera_Look_Active) {
        EnableCursor();
    }
}