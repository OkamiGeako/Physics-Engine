#include "raylib.h"
#include <iostream>
#include "physics.h"
int main() {
    World mainWorld;
    const int screenWidth = 800;
    const int screenHeight = 450;
    Camera3D cam={0};
    cam.position={10.0f, 15.0f, 10.0f};
    cam.target={0.0f, 0.0f, 0.0f};
    cam.up={0.0f, 1.0f, 0.0f};
    cam.fovy={45.0f};
    cam.projection=CAMERA_PERSPECTIVE;
    InitWindow(screenWidth, screenHeight, "Thing");
    SetTargetFPS(60);
    SetExitKey(KEY_END);
    DisableCursor();
    bool cam_locked=false;
    mainWorld.groundLevel=0.0f;
    mainWorld.addBody(0, 1.0f, 30.0f, 0.0f, 0.1f, 1.0f, 10.0f);
    mainWorld.addBody(1, 0.0f, 50.0f, 0.0f, 0.8f, 1.0f, 10.0f);
    while (!WindowShouldClose()) {
        mainWorld.running(1, 10.0f, GetFrameTime());
        if (IsKeyPressed(KEY_ESCAPE)){
            EnableCursor();
            cam_locked=true;
            std::cout<<"Cam Locked"<<std::endl;
        }
        if (IsKeyPressed(KEY_ENTER)){
            DisableCursor();
            cam_locked=false;
        }
        if (IsKeyPressed(KEY_L)){
            if (cam_locked){
                cam_locked=false;
                DisableCursor();
            }
            else{
                cam_locked=true;
                EnableCursor();
            }
            std::cout<<"Locked: "<<cam_locked<<std::endl;
        }
        if (!cam_locked){
            UpdateCamera(&cam, CAMERA_FIRST_PERSON);
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(cam);
        DrawPlane({0,0,0},{20,20}, LIGHTGRAY);
        for (const PhysicsBody& body: mainWorld.bodies){
            DrawSphere({body.position.x, body.position.y, body.position.z}, body.radius, RED);
        }
        DrawGrid(20,1.0f);
        EndMode3D();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
