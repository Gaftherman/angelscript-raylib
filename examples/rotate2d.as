// Three ways to show rotation in 2D. Esc closes the window.
// Run with: asc --addon raylib examples/rotate2d.as

void drawLabel(const string &in label, int centerX)
{
    DrawText(label, centerX - MeasureText(label, 20) / 2, 336, 20, DARKGRAY);
}

void main()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(800, 450, "rotate2d");
    SetTargetFPS(60);

    // The centers are 260 px apart and at least 140 px from an edge.
    // The square's half-diagonal is under 74 px, and the other shapes fit within 72 px.
    Vector2 square(140, 220);
    Vector2 triangle(400, 220);
    Vector2 circle(660, 220);
    Vector2 halfSquare(52, 52);
    Vector2 triangleTip(0, -72);
    Vector2 circleMarker(55, 0);
    const float thirdTurn = 2.0f * PI / 3.0f;

    while (!WindowShouldClose())
    {
        float time = float(GetTime());
        float triangleAngle = -1.25f * time;
        Vector2 marker = circle + circleMarker.rotate(1.6f * time);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("rotate2d", 20, 16, 24, DARKGRAY);

        DrawRectanglePro(square.x, square.y, 104, 104, halfSquare, time * RAD2DEG, BLUE);
        DrawTriangle(triangle + triangleTip.rotate(triangleAngle),
                     triangle + triangleTip.rotate(triangleAngle - thirdTurn),
                     triangle + triangleTip.rotate(triangleAngle + thirdTurn), ORANGE);
        DrawCircleLinesV(circle, 65, DARKGREEN);
        DrawLineEx(circle, marker, 3, DARKGREEN);
        DrawCircleV(marker, 6, DARKGREEN);

        drawLabel("Square", int(square.x));
        drawLabel("Triangle", int(triangle.x));
        drawLabel("Circle", int(circle.x));
        EndDrawing();
    }

    CloseWindow();
}
