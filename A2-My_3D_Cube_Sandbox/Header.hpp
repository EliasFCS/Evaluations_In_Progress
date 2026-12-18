#ifndef HEADER_HPP
#define HEADER_HPP

#pragma once

#include "raylib.h"

struct App_State {
    int Window_Width = 960;
    int Window_Height = 600;
    int Window_Pos_X = 100;
    int Window_Pos_Y = 100;
    int Saved_Width = 960;
    int Saved_Height = 600;
    int Saved_Pos_X = 100;
    int Saved_Pos_Y = 100;
    const char *Project_Title = "3D Cube Sandbox";
    int Max_FPS = 60;

    Vector3 User_Position = { 0.0f, 1.0f, 0.0f };
    float Cube_Size = 2.0f;
    float Move_Speed = 8.0f;
    bool Is_Camera_Look_Active = false;

    Camera3D Camera = {
        .position = { 10.0f, 10.0f, 10.0f },
        .target = { 0.0f, 0.0f, 0.0f },
        .up = { 0.0f, 1.0f, 0.0f },
        .fovy = 45.0f,
        .projection = CAMERA_PERSPECTIVE
    };
};

inline App_State App;

void Initialize_Project();
void Loop_Project();

#endif