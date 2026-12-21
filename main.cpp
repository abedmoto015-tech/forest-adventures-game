
#include "raymob.h"
#include <vector>
#include <cmath>

struct Object {
    Vector3 pos;
    bool active;
};

enum State { MENU, PLAYING, OVER };

bool Holding(Rectangle r) {
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), r))
        return true;

    for (int i = 0; i < GetTouchPointCount(); i++) {
        if (CheckCollisionPointRec(GetTouchPosition(i), r))
            return true;
    }
    return false;
}

bool Pressed(Rectangle r) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), r))
        return true;

    if (IsGestureDetected(GESTURE_TAP) &&
        GetTouchPointCount() > 0 &&
        CheckCollisionPointRec(GetTouchPosition(0), r))
        return true;

    return false;
}

void Button(Rectangle r, const char* label, Color color) {
    DrawRectangleRounded(r, 0.25f, 10, Fade(color, 0.90f));
    DrawRectangleRoundedLines(r, 0.25f, 10, WHITE);

    int size = 34;
    int width = MeasureText(label, size);

    DrawText(label,
        (int)(r.x + (r.width-width)/2),
        (int)(r.y + (r.height-size)/2),
        size, WHITE);
}

void Tree(float x, float z, float s) {
    DrawCylinder({x, s, z}, 0.2f*s, 0.3f*s,
                 2.0f*s, 8, BROWN);

    DrawSphere({x, 2.7f*s, z}, 1.0f*s, DARKGREEN);
    DrawSphere({x-0.4f*s, 3.0f*s, z}, 0.65f*s, GREEN);
    DrawSphere({x+0.4f*s, 3.0f*s, z}, 0.65f*s, GREEN);
}

void Player(Vector3 p, float jump, float anim) {
    float leg = sinf(anim)*0.15f;

    DrawCylinder({p.x, 0.03f, p.z},
                 0.4f, 0.4f, 0.03f, 12,
                 Fade(BLACK, 0.2f));

    DrawCube({p.x-0.18f, 0.4f+jump, p.z+leg},
             0.2f, 0.7f, 0.22f, DARKBLUE);

    DrawCube({p.x+0.18f, 0.4f+jump, p.z-leg},
             0.2f, 0.7f, 0.22f, DARKBLUE);

    DrawCube({p.x, 1.15f+jump, p.z},
             0.65f, 0.85f, 0.4f, BLUE);

    DrawCube({p.x-0.4f, 1.1f+jump, p.z},
             0.18f, 0.7f, 0.2f, BEIGE);

    DrawCube({p.x+0.4f, 1.1f+jump, p.z},
             0.18f, 0.7f, 0.2f, BEIGE);

    DrawSphere({p.x, 1.85f+jump, p.z}, 0.3f, BEIGE);
    DrawSphere({p.x, 2.02f+jump, p.z}, 0.28f, DARKBROWN);
}

int main() {
    InitWindow(0, 0, "FOREST ADVENTURE");
    SetTargetFPS(60);

    State state = MENU;

    Camera3D camera = {0};
    camera.position = {0, 5, 10};
    camera.target = {0, 1, -5};
    camera.up = {0, 1, 0};
    camera.fovy = 55;
    camera.projection = CAMERA_PERSPECTIVE;

    Vector3 player = {0, 0, 0};

    std::vector<Object> obstacles;
    std::vector<Object> coins;

    for (int i=0; i<8; i++) {
        obstacles.push_back({
            {(float)GetRandomValue(-3,3), 0.6f, -20.0f-i*14.0f},
            true
        });

        coins.push_back({
            {(float)GetRandomValue(-3,3), 1.0f, -25.0f-i*15.0f},
            true
        });
    }

    int score = 0;
    float jump = 0;
    float jumpSpeed = 0;
    float animation = 0;
    bool jumpLock = false;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        float sw = (float)GetScreenWidth();
        float sh = (float)GetScreenHeight();

        // START BUTTON
        Rectangle start = {
            sw/2-145, sh/2-35, 290, 85
        };

        // LARGE MOVEMENT BUTTONS
        Rectangle forward = {
            125, sh-340, 105, 105
        };

        Rectangle left = {
            15, sh-220, 105, 105
        };

        Rectangle right = {
            245, sh-220, 105, 105
        };

        Rectangle back = {
            125, sh-100, 105, 90
        };

        // LARGE JUMP BUTTON
        Rectangle jumpBtn = {
            sw-155, sh-175, 135, 135
        };

        // MENU
        if (state == MENU) {
            if (Pressed(start)) {
                score = 0;
                player = {0,0,0};
                jump = 0;
                jumpSpeed = 0;

                for (int i=0; i<8; i++) {
                    obstacles[i].pos = {
                        (float)GetRandomValue(-3,3),
                        0.6f, -20.0f-i*14.0f
                    };

                    coins[i].pos = {
                        (float)GetRandomValue(-3,3),
                        1.0f, -25.0f-i*15.0f
                    };

                    coins[i].active = true;
                }

                state = PLAYING;
            }

            BeginDrawing();
            ClearBackground(SKYBLUE);

            DrawRectangleGradientV(
                0, 0, (int)sw, (int)sh,
                SKYBLUE, DARKGREEN
            );

            DrawText("FOREST ADVENTURE",
                     (int)(sw/2-220), (int)(sh*0.25f),
                     40, WHITE);

            DrawText("3D EXPLORATION",
                     (int)(sw/2-115), (int)(sh*0.39f),
                     23, GOLD);

            Button(start, "START GAME", DARKGREEN);

            EndDrawing();
        }

        // PLAYING
        else if (state == PLAYING) {
            float speed = 5.0f*dt;

            if (Holding(left) || IsKeyDown(KEY_LEFT))
                player.x -= speed;

            if (Holding(right) || IsKeyDown(KEY_RIGHT))
                player.x += speed;

            if (Holding(forward) || IsKeyDown(KEY_UP))
                player.z -= speed;

            if (Holding(back) || IsKeyDown(KEY_DOWN))
                player.z += speed;

            if (player.x < -3.5f) player.x = -3.5f;
            if (player.x > 3.5f) player.x = 3.5f;
            if (player.z < -5) player.z = -5;
            if (player.z > 5) player.z = 5;

            bool jumping = Holding(jumpBtn) ||
                           IsKeyDown(KEY_SPACE);

            if (jumping && !jumpLock && jump == 0)
                jumpSpeed = 6.0f;

            if (jumping && jumpSpeed > 0)
                jumpLock = true;

            if (!jumping)
                jumpLock = false;

            jump += jumpSpeed*dt;
            jumpSpeed -= 16.0f*dt;

            if (jump < 0) {
                jump = 0;
                jumpSpeed = 0;
            }

            animation += dt*10;

            camera.position = {
                player.x, 5+jump*0.3f, player.z+10
            };

            camera.target = {
                player.x, 1+jump, player.z-5
            };

            for (auto &o : obstacles) {
                o.pos.z += 8.0f*dt;

                if (o.pos.z > player.z+5) {
                    o.pos.z = player.z-90;
                    o.pos.x = GetRandomValue(-3,3);
                }

                if (fabsf(player.x-o.pos.x)<0.85f &&
                    fabsf(player.z-o.pos.z)<0.9f &&
                    jump<0.9f)
                    state = OVER;
            }

            for (auto &c : coins) {
                c.pos.z += 8.0f*dt;

                if (c.pos.z > player.z+5) {
                    c.pos.z = player.z-100;
                    c.pos.x = GetRandomValue(-3,3);
                    c.active = true;
                }

                if (c.active &&
                    fabsf(player.x-c.pos.x)<0.9f &&
                    fabsf(player.z-c.pos.z)<1.0f) {
                    c.active = false;
                    score += 10;
                }
            }

            BeginDrawing();
            ClearBackground({135,195,225,255});

            BeginMode3D(camera);

            DrawPlane({0,0,-40}, {60,140},
                      {55,110,55,255});

            DrawPlane({0,0.02f,-40}, {9,140},
                      {105,90,65,255});

            for (int i=0; i<24; i++) {
                float z = 10-i*6.0f;
                Tree(-7,z,1.0f);
                Tree(7,z-2,1.0f);
            }

            for (int i=0; i<10; i++) {
                float z = 5-i*13.0f;
                DrawSphere({-5.3f,0.4f,z},0.5f,GRAY);
                DrawSphere({5.3f,0.4f,z-5},0.5f,DARKGRAY);
            }

            for (auto &o : obstacles) {
                DrawCube(o.pos,1.2f,1.2f,1.2f,RED);
                DrawCubeWires(o.pos,1.2f,1.2f,1.2f,WHITE);
            }

            for (auto &c : coins) {
                if (c.active)
                    DrawCylinder(c.pos,0.3f,0.3f,
                                 0.12f,16,GOLD);
            }

            Player(player,jump,animation);

            EndMode3D();

            DrawRectangleRounded(
                {10,10,190,48},0.2f,8,
                Fade(BLACK,0.65f)
            );

            DrawText(TextFormat("SCORE: %d",score),
                     20,20,25,GOLD);

            // LARGE, SEPARATED CONTROLS
            Button(forward,"UP",DARKBLUE);
            Button(left,"LEFT",DARKBLUE);
            Button(right,"RIGHT",DARKBLUE);
            Button(back,"DOWN",DARKBLUE);
            Button(jumpBtn,"JUMP",DARKGREEN);

            EndDrawing();
        }

        // GAME OVER
        else if (state == OVER) {
            if (Pressed(start)) {
                state = MENU;
            }

            BeginDrawing();
            ClearBackground(BLACK);

            DrawText("GAME OVER",
                     (int)(sw/2-145),(int)(sh*0.28f),
                     50,RED);

            DrawText(TextFormat("SCORE: %d",score),
                     (int)(sw/2-90),(int)(sh*0.42f),
                     28,GOLD);

            Button(start,"BACK TO MENU",DARKGREEN);

            EndDrawing();
        }
    }

    CloseWindow();
    return 0;
}