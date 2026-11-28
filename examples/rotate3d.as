// Three local rotations above an XZ grid. Esc closes the window.
// Run with: asc --addon raylib examples/rotate3d.as

void drawLabel(const string &in label, int centerX)
{
    DrawText(label, centerX - MeasureText(label, 20) / 2, 396, 20, DARKGRAY);
}

void main()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(800, 450, "rotate3d");
    SetTargetFPS(60);

    // At a distance of 14.2 units and a 45-degree vertical FOV, centers at
    // x = -4, 0, 4 project to about 246, 400, 554 px. Each shape stays within
    // 1.5 units of its center and above the grid, which ends near y = 381 px.
    Camera3D camera(Vector3(0, 7, 13), Vector3(0, 1.35f, 0), 45);
    Vector3 origin(0, 0, 0);
    Vector3 top(0, 1.2f, 0);
    Vector3 left(-1.05f, -0.85f, 0);
    Vector3 right(1.05f, -0.85f, 0);

    while (!WindowShouldClose())
    {
        float time = float(GetTime());

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camera);
        DrawGrid(10, 0.9f);

        PushMatrix();
        Translate(-4, 1.5f, 0);
        Rotate(45.0f * time, 1, 1, 0);
        DrawCube(origin, 1.7f, 1.7f, 1.7f, SKYBLUE);
        DrawCubeWires(origin, 1.72f, 1.72f, 1.72f, DARKBLUE);
        PopMatrix();

        PushMatrix();
        Translate(0, 1.5f, 0);
        Rotate(-55.0f * time, 1, 1, 0.5f);
        DrawSphere(origin, 1.0f, LIME);
        DrawSphereWires(origin, 1.03f, 12, 16, DARKGREEN);
        PopMatrix();

        PushMatrix();
        Translate(4, 1.5f, 0);
        Rotate(65.0f * time, 0.3f, 1, 0.2f);
        // Draw both windings so the triangle stays visible as it turns over.
        DrawTriangle3D(top, left, right, ORANGE);
        DrawTriangle3D(top, right, left, MAROON);
        PopMatrix();
        EndMode3D();

        DrawText("rotate3d", 20, 16, 24, DARKGRAY);
        drawLabel("Cube", 246);
        drawLabel("Sphere", 400);
        drawLabel("Triangle", 554);
        EndDrawing();
    }

    CloseWindow();
}
