#include <cfloat>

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

    rlImGuiSetup(true); // setup rlimgui
    ImGui::GetIO().FontGlobalScale = 2.0f;  // 2x global font size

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
    bool cameraEnabled = true;

    while (!WindowShouldClose())
    {
        // -------------------------------------------------
        // Input / selection
        // -------------------------------------------------

        // Tab toggles free camera movement on/off.
        if (IsKeyPressed(KEY_TAB))
        {
            cameraEnabled = !cameraEnabled;
        }

        if (cameraEnabled)
        {
            UpdateCamera(&camera, CAMERA_FREE); // Updates position and rotation
        }

        // Skip 3D picking entirely if the click landed on an ImGui widget/
        // window. ImGui sets WantCaptureMouse whenever the mouse is over one
        // of its windows, which is the standard way to stop your game/3D
        // code from also reacting to the same click.
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !ImGui::GetIO().WantCaptureMouse)
        {
            Ray ray = GetMouseRay(GetMousePosition(), camera);

            int clickedShape = -1;
            float closestDistance = FLT_MAX;

            // Test every shape and keep the CLOSEST hit, not just the first
            // one we happen to encounter. Without this, clicking through an
            // overlapping far box could incorrectly select it instead of a
            // nearer box the ray also passes through.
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

                if (collision.hit && collision.distance < closestDistance)
                {
                    closestDistance = collision.distance;
                    clickedShape = i;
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
        ImGui::Text("Camera: %s (Tab to toggle)", cameraEnabled ? "ON" : "OFF");

        // -------------------------------------------------
        // Live editing of the selected shape
        // -------------------------------------------------
        if (selectedShape != -1)
        {
            Shape& shape = shapes[selectedShape];

            ImGui::Separator();
            ImGui::Text("Selected Shape: %d", selectedShape);

            ImGui::DragFloat3("Position", &shape.position.x, 0.05f);
            ImGui::DragFloat("Size", &shape.size, 0.05f, 0.1f, 10.0f);

            // raylib's Color is 0-255 per channel; ImGui's color widgets
            // want 0.0-1.0 floats, so convert both ways.
            float col[4] = {
                shape.color.r / 255.0f,
                shape.color.g / 255.0f,
                shape.color.b / 255.0f,
                shape.color.a / 255.0f
            };

            if (ImGui::ColorEdit4("Color", col))
            {
                shape.color.r = (unsigned char)(col[0] * 255.0f);
                shape.color.g = (unsigned char)(col[1] * 255.0f);
                shape.color.b = (unsigned char)(col[2] * 255.0f);
                shape.color.a = (unsigned char)(col[3] * 255.0f);
            }

            if (ImGui::Button("Deselect"))
            {
                selectedShape = -1;
            }
        }
        else
        {
            ImGui::Separator();
            ImGui::TextDisabled("No shape selected");
        }

        ImGui::End();

        rlImGuiEnd();

        EndDrawing();

    }

    rlImGuiShutdown();

    CloseWindow();

    return 0;
}