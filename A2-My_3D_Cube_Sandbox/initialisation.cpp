#include "header.hpp"

int Screen_Width = 450, Screen_Height = 800, Windows_Pos_x = 0, Windows_Pos_y = 0;
char *Project_Title = "My 3D Cube Sandbox";
int Max_FPS = 60;


void Initialize_Project() {
  void InitWindow(int Screen_Width, int Screen_Height, const char *Project_Title);
  void SetWindowPosition(int Windows_Pos_x, int Windows_Pos_y);

  Camera3D camera = { 0 };
    camera.position = (Vector3){ 10.0f, 10.0f, 10.0f }; 
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          
    camera.fovy = 45.0f;                                
    camera.projection = CAMERA_PERSPECTIVE;             

    Vector3 cubePosition = { 0.0f, 1.0f, 0.0f };

    SetTargetFPS(Max_FPS); 
}