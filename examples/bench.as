// Update and draw 2,000 shapes per frame for a fixed 600-frame run, with no frame cap.
// Run with: asc --addon raylib examples/bench.as

const int OBJECT_COUNT = 2000;
const int FRAME_COUNT = 600;
const int COLUMNS = 50;

// Called once per frame, so the JIT compiles it after a few calls.
float PairSum(float time)
{
    float sink = 0.0f;
    for (int i = 0; i < 120; i++)
    {
        float ax = cos(time + float(i));
        float ay = sin(time * 0.5f + float(i));
        for (int j = 0; j < 120; j++)
        {
            float dx = ax - cos(float(j));
            float dy = ay - sin(float(j));
            sink += 1.0f / (0.1f + dx * dx + dy * dy);
        }
    }
    return sink;
}

void main()
{
    InitWindow(800, 450, "bench");

    Vector2 squareOrigin(2, 2);
    double start = GetTime();
    double mathSeconds = 0.0;

    for (int frame = 0; frame < FRAME_COUNT; frame++)
    {
        float time = float(GetTime());

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("bench", 20, 16, 24, DARKGRAY);

        // Script-side math alone, timed apart from drawing: 120 x 120 pair interactions.
        double mathStart = GetTime();
        float sink = PairSum(time);
        mathSeconds += GetTime() - mathStart;
        if (sink < 0.0f)
            println("unreachable");

        // This 50 by 40 grid spans x = 32..767 and y = 54..405.
        // A 3 px orbit plus at most 3 px of shape radius leaves room on every side.
        for (int i = 0; i < OBJECT_COUNT; i++)
        {
            float angle = time * (1.5f + float(i % 7) * 0.11f) + float(i) * 0.27f;
            float x = 32.0f + 15.0f * float(i % COLUMNS) + 3.0f * cos(angle);
            float y = 54.0f + 9.0f * float(i / COLUMNS) + 3.0f * sin(angle);
            if (i % 2 == 0)
                DrawRectanglePro(x, y, 4, 4, squareOrigin, angle * RAD2DEG, BLUE);
            else
                DrawCircleV(Vector2(x, y), 3, ORANGE);
        }

        EndDrawing();
    }

    double total = GetTime() - start;
    CloseWindow();
    println("Frame (draw + update): " + formatFloat(1000.0 * total / double(FRAME_COUNT), "", 0, 3) + " ms");
    println("Script math (14,400 pairs): " + formatFloat(1000.0 * mathSeconds / double(FRAME_COUNT), "", 0, 3) + " ms, objects: " + formatInt(OBJECT_COUNT));
}
