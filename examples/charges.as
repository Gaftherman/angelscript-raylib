// An electron in the field of two point charges and a magnetic field.
//
//   F = q (E + v x B)        E = sum of k Q r / |r|^3        B points out of the screen (z)
//
// Left mouse button drags a charge. Up/Down change B. Space puts the electron back. Esc closes.
// Run with: asc --addon raylib examples/charges.as

const float K = 9000.0f;            // Coulomb constant of the simulation
const float ELECTRON_CHARGE = -1.0f;
const float ELECTRON_MASS = 1.0f;
const float PICK_RADIUS = 28.0f;
const uint TRAIL_LENGTH = 500;

class Charge
{
    Vector2 position;
    float value;
    Charge(const Vector2 &in position, float value) { this.position = position; this.value = value; }
}

float maxOf(float a, float b) { return a > b ? a : b; }
float minOf(float a, float b) { return a < b ? a : b; }

Vector2 fieldAt(const array<Charge@> &in charges, const Vector2 &in point)
{
    Vector2 field(0, 0);
    for (uint i = 0; i < charges.length(); i++)
    {
        Vector2 r = point - charges[i].position;
        float distance = maxOf(r.length(), 12.0f);      // softened: no infinity on top of a charge
        field += r * (K * charges[i].value / (distance * distance * distance));
    }
    return field;
}

void drawArrow(const Vector2 &in from, const Vector2 &in to, const Color &in color)
{
    DrawLineEx(from, to, 2, color);
    Vector2 direction = (to - from).normalized();
    Vector2 side = direction.perpendicular();
    DrawLineEx(to, to - direction * 8 + side * 4, 2, color);
    DrawLineEx(to, to - direction * 8 - side * 4, 2, color);
}

void main()
{
    InitWindow(960, 640, "Electron in electric and magnetic fields");
    SetTargetFPS(60);

    array<Charge@> charges = {
        Charge(Vector2(300, 320), 1.0f),
        Charge(Vector2(660, 320), -1.0f)
    };
    Vector2 start(480, 120);
    Vector2 position = start;
    Vector2 velocity(40, 0);
    array<Vector2> trail;
    float magnetic = 0.6f;                             // Bz
    int dragged = -1;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        if (IsKeyDown(KEY_UP)) magnetic += 0.6f * dt;
        if (IsKeyDown(KEY_DOWN)) magnetic -= 0.6f * dt;
        if (IsKeyPressed(KEY_SPACE)) { position = start; velocity = Vector2(40, 0); trail.resize(0); }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            dragged = -1;
            for (uint i = 0; i < charges.length(); i++)
                if (charges[i].position.distanceTo(GetMousePosition()) < PICK_RADIUS) dragged = int(i);
        }
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dragged = -1;
        if (dragged >= 0) charges[dragged].position = GetMousePosition();

        // Eight small steps per frame keep the orbit stable.
        for (int step = 0; step < 8; step++)
        {
            float h = dt / 8;
            Vector2 vxB(velocity.y * magnetic, -velocity.x * magnetic);   // v x B with B along z
            Vector2 acceleration = (fieldAt(charges, position) + vxB) * (ELECTRON_CHARGE / ELECTRON_MASS);
            velocity += acceleration * h;
            position += velocity * h;
        }
        trail.insertLast(position);
        if (trail.length() > TRAIL_LENGTH) trail.removeAt(0);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // The electric field on a grid; every arrow has the same length, the color says how strong the field is.
        for (int y = 40; y < GetScreenHeight(); y += 40)
        {
            for (int x = 40; x < GetScreenWidth(); x += 40)
            {
                Vector2 point(x, y);
                Vector2 field = fieldAt(charges, point);
                float strength = minOf(field.length() / 3.0f, 1.0f);
                Color color(uint8(200 - 140 * strength), uint8(200 - 140 * strength), uint8(215 - 40 * strength));
                drawArrow(point, point + field.normalized() * 14, color);
            }
        }

        for (uint i = 0; i < trail.length(); i++)
            DrawCircleV(trail[i], 2, Fade(BLUE, float(i) / TRAIL_LENGTH));
        for (uint i = 0; i < charges.length(); i++)
        {
            DrawCircleV(charges[i].position, 16, charges[i].value > 0 ? RED : DARKBLUE);
            DrawText(charges[i].value > 0 ? "+" : "-", int(charges[i].position.x) - 5, int(charges[i].position.y) - 11, 24, WHITE);
        }
        DrawCircleV(position, 6, BLACK);
        drawArrow(position, position + velocity * 0.6f, DARKGREEN);

        DrawText("B = " + formatFloat(magnetic, "", 1, 2) + "   (Up/Down)", 20, 16, 20, DARKGRAY);
        DrawText("Drag the charges. Space: reset the electron.", 20, 40, 18, GRAY);
        EndDrawing();
    }

    CloseWindow();
}
