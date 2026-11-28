// The smallest window: a circle that follows the mouse. Run with: asc --addon raylib examples/hello.as
void main()
{
    InitWindow(800, 450, "angelscript-raylib");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawCircleV(GetMousePosition(), 40, RED);
        DrawText("Move the mouse. Press Esc to close.", 24, 24, 24, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
}
