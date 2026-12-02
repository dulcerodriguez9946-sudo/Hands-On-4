
#include "raylib.h"
#include "rlgl.h"
#include <math.h>

int main()
{
    const int screenWidth = 1000;
    const int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "Hands On 4 - Transformaciones 3D");
    SetTargetFPS(60);

    // CAMARA
    Camera3D camera = { 0 };

    camera.position = (Vector3){ 8.0f, 6.0f, 12.0f };
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.type = CAMERA_PERSPECTIVE;

    // ORIENTACION DE LA CAMARA
    float yaw = atan2f(
        camera.target.z - camera.position.z,
        camera.target.x - camera.position.x
    );

    float pitch = atan2f(
        camera.target.y - camera.position.y,
        sqrtf(
            powf(camera.target.x - camera.position.x, 2) +
            powf(camera.target.z - camera.position.z, 2)
        )
    );

    Vector2 previousMousePosition = GetMousePosition();

    float cameraSpeed = 0.15f;
    float mouseSensitivity = 0.005f;

    // TRANSFORMACIONES
    bool rotationEnabled = true;
    bool translationEnabled = true;
    bool scalingEnabled = true;

    float rotation = 0.0f;
    float time = 0.0f;

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        time += deltaTime;

        // CONTROL DE CAMARA CON TOUCHPAD
        Vector2 currentMousePosition = GetMousePosition();

        float mouseDeltaX = currentMousePosition.x - previousMousePosition.x;
        float mouseDeltaY = currentMousePosition.y - previousMousePosition.y;

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
        {
            yaw += mouseDeltaX * mouseSensitivity;
            pitch -= mouseDeltaY * mouseSensitivity;

            if (pitch > 1.5f) pitch = 1.5f;
            if (pitch < -1.5f) pitch = -1.5f;
        }

        previousMousePosition = currentMousePosition;

        // DIRECCION DE LA CAMARA
        Vector3 forward = {
            cosf(pitch) * cosf(yaw),
            sinf(pitch),
            cosf(pitch) * sinf(yaw)
        };

        Vector3 right = {
            -sinf(yaw),
            0.0f,
            cosf(yaw)
        };

        // MOVIMIENTO CON TECLADO
        if (IsKeyDown(KEY_W))
        {
            camera.position.x += forward.x * cameraSpeed;
            camera.position.z += forward.z * cameraSpeed;
        }

        if (IsKeyDown(KEY_S))
        {
            camera.position.x -= forward.x * cameraSpeed;
            camera.position.z -= forward.z * cameraSpeed;
        }

        if (IsKeyDown(KEY_A))
        {
            camera.position.x -= right.x * cameraSpeed;
            camera.position.z -= right.z * cameraSpeed;
        }

        if (IsKeyDown(KEY_D))
        {
            camera.position.x += right.x * cameraSpeed;
            camera.position.z += right.z * cameraSpeed;
        }

        if (IsKeyDown(KEY_Q)) camera.position.y += cameraSpeed;
        if (IsKeyDown(KEY_E)) camera.position.y -= cameraSpeed;

        camera.target.x = camera.position.x + forward.x;
        camera.target.y = camera.position.y + forward.y;
        camera.target.z = camera.position.z + forward.z;

        // CONTROLES DE TRANSFORMACIONES
        if (IsKeyPressed(KEY_ONE))
            rotationEnabled = !rotationEnabled;

        if (IsKeyPressed(KEY_TWO))
            translationEnabled = !translationEnabled;

        if (IsKeyPressed(KEY_THREE))
            scalingEnabled = !scalingEnabled;

        if (IsKeyPressed(KEY_R))
        {
            rotation = 0.0f;
            rotationEnabled = true;
            translationEnabled = true;
            scalingEnabled = true;
        }

        if (rotationEnabled)
            rotation += 45.0f * deltaTime;

        float movement = 0.0f;

        if (translationEnabled)
            movement = sinf(time) * 1.0f;

        float scale = 1.0f;

        if (scalingEnabled)
            scale = 1.0f + sinf(time * 2.0f) * 0.25f;

        // DIBUJAR ESCENA
        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);

        DrawGrid(20, 1.0f);

        // EJES DE COORDENADAS
        DrawLine3D(
            (Vector3){ -5.0f, 0.0f, 0.0f },
            (Vector3){ 5.0f, 0.0f, 0.0f },
            RED
        );

        DrawLine3D(
            (Vector3){ 0.0f, -5.0f, 0.0f },
            (Vector3){ 0.0f, 5.0f, 0.0f },
            GREEN
        );

        DrawLine3D(
            (Vector3){ 0.0f, 0.0f, -5.0f },
            (Vector3){ 0.0f, 0.0f, 5.0f },
            BLUE
        );

        // CUBO
        rlPushMatrix();

        rlTranslatef(-3.0f + movement, 1.0f, 0.0f);
        rlRotatef(rotation, 0.0f, 1.0f, 0.0f);
        rlScalef(scale, scale, scale);

        DrawCube((Vector3){0, 0, 0}, 2.0f, 2.0f, 2.0f, BLUE);
        DrawCubeWires((Vector3){0, 0, 0}, 2.0f, 2.0f, 2.0f, DARKBLUE);

        rlPopMatrix();

        // ESFERA
        rlPushMatrix();

        rlTranslatef(0.0f, 1.0f + movement, 0.0f);
        rlRotatef(rotation, 0.0f, 1.0f, 0.0f);
        rlScalef(scale, scale, scale);

        DrawSphere((Vector3){0, 0, 0}, 1.0f, RED);
        DrawSphereWires((Vector3){0, 0, 0}, 1.0f, 16, 16, MAROON);

        rlPopMatrix();

        // CILINDRO
        rlPushMatrix();

        rlTranslatef(3.0f, 1.0f, movement);
        rlRotatef(rotation, 0.0f, 1.0f, 0.0f);
        rlScalef(scale, scale, scale);

        DrawCylinder((Vector3){0, 0, 0}, 0.8f, 0.8f, 2.0f, 20, GREEN);
        DrawCylinderWires((Vector3){0, 0, 0}, 0.8f, 0.8f, 2.0f, 20, DARKGREEN);

        rlPopMatrix();

        EndMode3D();

        // INTERFAZ
        DrawRectangle(10, 10, 470, 145, Fade(SKYBLUE, 0.85f));

        DrawText("HANDS ON 4 - TRANSFORMACIONES 3D", 20, 20, 20, DARKBLUE);
        DrawText("Touchpad: clic izquierdo y arrastrar", 20, 50, 15, BLACK);
        DrawText("W A S D: mover camara | Q E: subir y bajar", 20, 72, 15, BLACK);
        DrawText("1: Rotacion | 2: Traslacion | 3: Escalamiento", 20, 96, 15, BLACK);
        DrawText("R: Reiniciar transformaciones", 20, 120, 15, BLACK);

        DrawText("CUBO", 380, 600, 20, BLUE);
        DrawText("ESFERA", 475, 600, 20, RED);
        DrawText("CILINDRO", 580, 600, 20, GREEN);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
