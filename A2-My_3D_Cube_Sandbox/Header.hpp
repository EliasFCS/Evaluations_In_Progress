#ifndef HEADER_HPP
#define HEADER_HPP

#pragma once

#include <cmath>
#include <vector>
#include <algorithm>
#include "raylib.h"

struct App_State {
    int Window_Width = 1280;
    int Window_Height = 720;
    int Window_Pos_X = 100;
    int Window_Pos_Y = 100;
    int Saved_Width = 1280;
    int Saved_Height = 720;
    int Saved_Pos_X = 100;
    int Saved_Pos_Y = 100;
    const char *Project_Title = "3D Cube Sandbox";
    int Max_FPS = 60;

    // 3D sharpness / adaptive supersampling
    float Render_Scale = 1.5f;
    float Min_Render_Scale = 0.75f;
    float Max_Render_Scale = 2.0f;
    bool Auto_Quality = true;
    float Quality_Adjust_Cooldown = 0.0f;
    float Smoothed_FPS = 60.0f;
    bool Use_Mipmaps = true;

    // Character cube state
    float Cube_Size = 2.0f;
    Vector3 User_Position = { 0.0f, 1.0f, 0.0f };
    float Velocity_Y = 0.0f;
    bool Is_Grounded = true;
    float Move_Speed = 8.0f;
    float Jump_Force = 9.5f;
    float Gravity = 24.0f;
    float Arena_Half_Size = 15.0f;

    // Third-person orbit camera state
    bool Is_Camera_Look_Active = false;
    float Camera_Yaw = 0.785398f;
    float Camera_Pitch = 0.45f;
    float Camera_Distance = 14.0f;
    float Mouse_Sensitivity = 0.0035f;

    Camera3D Camera = {
        .position = { 10.0f, 10.0f, 10.0f },
        .target = { 0.0f, 1.0f, 0.0f },
        .up = { 0.0f, 1.0f, 0.0f },
        .fovy = 45.0f,
        .projection = CAMERA_PERSPECTIVE
    };
};

struct Obstacle_Cube {
    Vector3 position;
    float size;
    Color fill_color;
    Color edge_color;
};

using Draw_Cube_Edges_Fn = void (*)(Vector3 pos, float size, float thickness, Color color);

const std::vector<Obstacle_Cube> &Zone_Obstacles();
void Zone(Draw_Cube_Edges_Fn draw_edges);

inline App_State App;

void Initialize_Project();
void Loop_Project();

#endif
