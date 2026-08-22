#include "raylib.h"
#include "rlgl.h"
#include "rlImGui.h"
#include "imgui.h"

struct Shape
{
    Vector3 position;
    Color color;
    float size;
};

Color OppositeColor(Color color)
{
    return {
        (unsigned char)(255 - color.r),
        (unsigned char)(255 - color.g),
        (unsigned char)(255 - color.b),
        255
    };
}

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "Playground");
    SetTargetFPS(60);

    rlImGuiSetup(true);

    Camera3D camera = {
        .position = { 5.0f, 5.0f, 5.0f },
        .target = { 0.0f, 0.0f, 0.0f },
        .up = { 0.0f, 1.0f, 0.0f },
        .fovy = 45.0f,
        .projection = CAMERA_PERSPECTIVE
    };

    Shape shapes[] =
    {
        { { -3.0f, 1.0f, 0.0f }, RED,   2.0f },
        { {  0.0f, 1.0f, 0.0f }, BLUE,  2.0f },
        { {  3.0f, 1.0f, 0.0f }, GREEN, 2.0f }
    };

    constexpr int shapeCount = sizeof(shapes) / sizeof(shapes[0]);

    int selectedShape = -1;

    while (!WindowShouldClose())
    {
        // -------------------------------------------------
        // Input / selection
        // -------------------------------------------------

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Ray ray = GetMouseRay(GetMousePosition(), camera);

            int clickedShape = -1;

            for (int i = 0; i < shapeCount; i++)
            {
                BoundingBox box = {
                    {
                        shapes[i].position.x - shapes[i].size / 2.0f,
                        shapes[i].position.y - shapes[i].size / 2.0f,
                        shapes[i].position.z - shapes[i].size / 2.0f
                    },
                    {
                        shapes[i].position.x + shapes[i].size / 2.0f,
                        shapes[i].position.y + shapes[i].size / 2.0f,
                        shapes[i].position.z + shapes[i].size / 2.0f
                    }
                };

                RayCollision collision = GetRayCollisionBox(ray, box);

                if (collision.hit)
                {
                    clickedShape = i;
                    break;
                }
            }

            if (clickedShape == -1)
            {
                // Clicked empty space.
                selectedShape = -1;
            }
            else if (clickedShape == selectedShape)
            {
                // Clicked the currently selected shape again.
                selectedShape = -1;
            }
            else
            {
                // Select the new shape.
                selectedShape = clickedShape;
            }
        }

        // -------------------------------------------------
        // Drawing
        // -------------------------------------------------

        BeginDrawing();

        ClearBackground(RAYWHITE);

        BeginMode3D(camera);

        for (int i = 0; i < shapeCount; i++)
        {
            Shape& shape = shapes[i];

            // Solid cube
            DrawCube(
                shape.position,
                shape.size,
                shape.size,
                shape.size,
                shape.color
            );

            // Only selected shape gets the opposite-colored edges.
            if (i == selectedShape)
            {
                Color outlineColor = OppositeColor(shape.color);

                DrawCubeWires(
                    shape.position,
                    shape.size,
                    shape.size,
                    shape.size,
                    outlineColor
                );
            }
        }

        DrawGrid(20, 1.0f);

        EndMode3D();


        rlImGuiBegin();

        ImGui::Begin("Instructions");

        ImGui::Text("Click a cube to select it");
        ImGui::Text("FPS: %d", GetFPS());

        ImGui::End();

        rlImGuiEnd();

        EndDrawing();

    }

    rlImGuiShutdown();

    CloseWindow();

    return 0;
}