#include "raylib.h"
#include "rlgl.h"
#include <math.h>

// -------------------------------------------------
// FUNCION EASING: SUAVIZA LOS CAMBIOS DE ANIMACION
// -------------------------------------------------
float EaseInOutSine(float t)
{
    return -(cosf(PI * t) - 1.0f) / 2.0f;
}

int main()
{
    const int screenWidth = 1000;
    const int screenHeight = 700;

    InitWindow(screenWidth, screenHeight,
               "Hands On 4 - Cinematica 3D");

    SetTargetFPS(60);

    // -------------------------------------------------
    // CONFIGURACION DE LA CAMARA
    // -------------------------------------------------
    Camera3D camera = { 0 };

    camera.position = (Vector3){ 10.0f, 7.0f, 15.0f };
    camera.target = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.type = CAMERA_PERSPECTIVE;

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

    // -------------------------------------------------
    // VARIABLES DE TIEMPO
    // -------------------------------------------------
    float time = 0.0f;

    // Duracion del movimiento lineal
    float linearDuration = 3.0f;

    // -------------------------------------------------
    // BUCLE PRINCIPAL
    // -------------------------------------------------
    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        time += deltaTime;

        // -------------------------------------------------
        // CONTROL DE CAMARA CON TOUCHPAD
        // -------------------------------------------------
        Vector2 currentMousePosition = GetMousePosition();

        float mouseDeltaX =
            currentMousePosition.x - previousMousePosition.x;

        float mouseDeltaY =
            currentMousePosition.y - previousMousePosition.y;

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
        {
            yaw += mouseDeltaX * mouseSensitivity;
            pitch -= mouseDeltaY * mouseSensitivity;

            if (pitch > 1.5f) pitch = 1.5f;
            if (pitch < -1.5f) pitch = -1.5f;
        }

        previousMousePosition = currentMousePosition;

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

        // Movimiento de camara con teclado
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

        if (IsKeyDown(KEY_Q))
            camera.position.y += cameraSpeed;

        if (IsKeyDown(KEY_E))
            camera.position.y -= cameraSpeed;

        camera.target.x = camera.position.x + forward.x;
        camera.target.y = camera.position.y + forward.y;
        camera.target.z = camera.position.z + forward.z;

        // -------------------------------------------------
        // 1. MOVIMIENTO LINEAL
        // -------------------------------------------------

        // fmodf permite repetir el ciclo de movimiento
        float linearTime = fmodf(time, linearDuration * 2.0f);

        float linearProgress;

        // Ida y regreso a velocidad constante
        if (linearTime < linearDuration)
        {
            linearProgress = linearTime / linearDuration;
        }
        else
        {
            linearProgress =
                1.0f - (linearTime - linearDuration) / linearDuration;
        }

        // Interpolacion lineal entre dos posiciones
        float linearX = -5.0f + linearProgress * 10.0f;

        // -------------------------------------------------
        // 2. MOVIMIENTO OSCILATORIO
        // -------------------------------------------------

        // La funcion seno produce un movimiento de ida y vuelta
        float oscillatoryY =
            1.5f + sinf(time * 2.0f) * 1.5f;

        // -------------------------------------------------
        // 3. MOVIMIENTO ORBITAL
        // -------------------------------------------------

        float orbitRadius = 3.5f;
        float angularSpeed = 1.0f;

        float orbitalX =
            cosf(time * angularSpeed) * orbitRadius;

        float orbitalZ =
            sinf(time * angularSpeed) * orbitRadius;

        // -------------------------------------------------
        // EASING: ESCALAMIENTO SUAVE
        // -------------------------------------------------

        float easingTime = fmodf(time, 2.0f);

        if (easingTime > 1.0f)
            easingTime = 2.0f - easingTime;

        float easedValue = EaseInOutSine(easingTime);

        float scale = 0.75f + easedValue * 0.5f;

        // -------------------------------------------------
        // DIBUJAR ESCENA
        // -------------------------------------------------
        BeginDrawing();

        ClearBackground(RAYWHITE);

        BeginMode3D(camera);

        DrawGrid(20, 1.0f);

        // EJES DE COORDENADAS
        DrawLine3D(
            (Vector3){ -7, 0, 0 },
            (Vector3){ 7, 0, 0 },
            RED
        );

        DrawLine3D(
            (Vector3){ 0, -2, 0 },
            (Vector3){ 0, 6, 0 },
            GREEN
        );

        DrawLine3D(
            (Vector3){ 0, 0, -7 },
            (Vector3){ 0, 0, 7 },
            BLUE
        );

        // -------------------------------------------------
        // FIGURA 1: CUBO - MOVIMIENTO LINEAL
        // -------------------------------------------------
        rlPushMatrix();

        rlTranslatef(linearX, 1.0f, -3.0f);
        rlScalef(scale, scale, scale);

        DrawCube(
            (Vector3){ 0, 0, 0 },
            1.5f, 1.5f, 1.5f,
            BLUE
        );

        DrawCubeWires(
            (Vector3){ 0, 0, 0 },
            1.5f, 1.5f, 1.5f,
            DARKBLUE
        );

        rlPopMatrix();

        // -------------------------------------------------
        // FIGURA 2: ESFERA - MOVIMIENTO OSCILATORIO
        // -------------------------------------------------
        rlPushMatrix();

        rlTranslatef(0.0f, oscillatoryY, 0.0f);
        rlScalef(scale, scale, scale);

        DrawSphere(
            (Vector3){ 0, 0, 0 },
            0.9f,
            RED
        );

        DrawSphereWires(
            (Vector3){ 0, 0, 0 },
            0.9f,
            16, 16,
            MAROON
        );

        rlPopMatrix();

        // -------------------------------------------------
        // FIGURA 3: CILINDRO - MOVIMIENTO ORBITAL
        // -------------------------------------------------
        rlPushMatrix();

        rlTranslatef(orbitalX, 1.0f, orbitalZ);
        rlRotatef(time * 45.0f, 0.0f, 1.0f, 0.0f);
        rlScalef(scale, scale, scale);

        DrawCylinder(
            (Vector3){ 0, 0, 0 },
            0.7f, 0.7f,
            1.8f,
            24,
            GREEN
        );

        DrawCylinderWires(
            (Vector3){ 0, 0, 0 },
            0.7f, 0.7f,
            1.8f,
            24,
            DARKGREEN
        );

        rlPopMatrix();

        // PUNTO CENTRAL DE LA ORBITA
        DrawSphere(
            (Vector3){ 0, 1.0f, 0 },
            0.15f,
            DARKGRAY
        );

        EndMode3D();

        // -------------------------------------------------
        // INTERFAZ INFORMATIVA
        // -------------------------------------------------
        DrawRectangle(
            10, 10, 510, 175,
            Fade(SKYBLUE, 0.88f)
        );

        DrawText(
            "HANDS ON 4 - CINEMATICA 3D",
            20, 20, 22,
            DARKBLUE
        );

        DrawText(
            "CUBO AZUL: Movimiento lineal",
            20, 55, 17,
            BLUE
        );

        DrawText(
            "ESFERA ROJA: Movimiento oscilatorio",
            20, 82, 17,
            RED
        );

        DrawText(
            "CILINDRO VERDE: Movimiento orbital",
            20, 109, 17,
            DARKGREEN
        );

        DrawText(
            "Easing: suavizado de escala",
            20, 136, 16,
            BLACK
        );

        DrawText(
            "Touchpad: clic izquierdo y arrastrar",
            20, 160, 15,
            BLACK
        );

        DrawText(
            "WASD: mover camara | Q/E: subir y bajar",
            550, 20, 15,
            DARKGRAY
        );

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
