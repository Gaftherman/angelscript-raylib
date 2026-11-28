#include "registrar.h"

#include <raylib.h>

#include <array>
#include <new>
#include <string>

namespace asc_raylib
{
static Vector2 VectorArg(asIScriptGeneric* generic, asUINT index)
{
    return *static_cast<const Vector2*>(generic->GetArgObject(index));
}

static Color ColorArg(asIScriptGeneric* generic, asUINT index)
{
    return *static_cast<const Color*>(generic->GetArgObject(index));
}

static void ConstructColor(asIScriptGeneric* generic)
{
    new (generic->GetObject()) Color{0, 0, 0, 255};
}

static void ConstructRgba(asIScriptGeneric* generic)
{
    new (generic->GetObject()) Color{static_cast<unsigned char>(generic->GetArgByte(0)),
                                     static_cast<unsigned char>(generic->GetArgByte(1)),
                                     static_cast<unsigned char>(generic->GetArgByte(2)),
                                     static_cast<unsigned char>(generic->GetArgByte(3))};
}

static void FadeGeneric(asIScriptGeneric* generic)
{
    new (generic->GetAddressOfReturnLocation()) Color(Fade(ColorArg(generic, 0), generic->GetArgFloat(1)));
}

static int IntegerArg(asIScriptGeneric* generic, asUINT index)
{
    return static_cast<int>(generic->GetArgDWord(index));
}

static void DrawCircleGeneric(asIScriptGeneric* generic)
{
    DrawCircle(IntegerArg(generic, 0), IntegerArg(generic, 1), generic->GetArgFloat(2), ColorArg(generic, 3));
}

static void DrawCircleLinesGeneric(asIScriptGeneric* generic)
{
    DrawCircleLines(IntegerArg(generic, 0), IntegerArg(generic, 1), generic->GetArgFloat(2), ColorArg(generic, 3));
}

static void DrawLineGeneric(asIScriptGeneric* generic)
{
    DrawLine(IntegerArg(generic, 0), IntegerArg(generic, 1), IntegerArg(generic, 2), IntegerArg(generic, 3),
             ColorArg(generic, 4));
}

static void DrawRectangleGeneric(asIScriptGeneric* generic)
{
    DrawRectangle(IntegerArg(generic, 0), IntegerArg(generic, 1), IntegerArg(generic, 2), IntegerArg(generic, 3),
                  ColorArg(generic, 4));
}

static void DrawRectangleLinesGeneric(asIScriptGeneric* generic)
{
    DrawRectangleLines(IntegerArg(generic, 0), IntegerArg(generic, 1), IntegerArg(generic, 2), IntegerArg(generic, 3),
                       ColorArg(generic, 4));
}

static void DrawRectangleProGeneric(asIScriptGeneric* generic)
{
    const Rectangle rectangle{generic->GetArgFloat(0), generic->GetArgFloat(1), generic->GetArgFloat(2),
                              generic->GetArgFloat(3)};
    DrawRectanglePro(rectangle, VectorArg(generic, 4), generic->GetArgFloat(5), ColorArg(generic, 6));
}

static void BeginDrawingGeneric(asIScriptGeneric*)
{
    BeginDrawing();
}

static void EndDrawingGeneric(asIScriptGeneric*)
{
    EndDrawing();
}

static void ClearBackgroundGeneric(asIScriptGeneric* generic)
{
    ClearBackground(ColorArg(generic, 0));
}

static void DrawLineVGeneric(asIScriptGeneric* generic)
{
    DrawLineV(VectorArg(generic, 0), VectorArg(generic, 1), ColorArg(generic, 2));
}

static void DrawLineExGeneric(asIScriptGeneric* generic)
{
    DrawLineEx(VectorArg(generic, 0), VectorArg(generic, 1), generic->GetArgFloat(2), ColorArg(generic, 3));
}

static void DrawCircleVGeneric(asIScriptGeneric* generic)
{
    DrawCircleV(VectorArg(generic, 0), generic->GetArgFloat(1), ColorArg(generic, 2));
}

static void DrawCircleLinesVGeneric(asIScriptGeneric* generic)
{
    DrawCircleLinesV(VectorArg(generic, 0), generic->GetArgFloat(1), ColorArg(generic, 2));
}

static void DrawRectangleVGeneric(asIScriptGeneric* generic)
{
    DrawRectangleV(VectorArg(generic, 0), VectorArg(generic, 1), ColorArg(generic, 2));
}

static void DrawTriangleGeneric(asIScriptGeneric* generic)
{
    DrawTriangle(VectorArg(generic, 0), VectorArg(generic, 1), VectorArg(generic, 2), ColorArg(generic, 3));
}

static void DrawTriangleLinesGeneric(asIScriptGeneric* generic)
{
    DrawTriangleLines(VectorArg(generic, 0), VectorArg(generic, 1), VectorArg(generic, 2), ColorArg(generic, 3));
}

static void DrawPolyGeneric(asIScriptGeneric* generic)
{
    DrawPoly(VectorArg(generic, 0), IntegerArg(generic, 1), generic->GetArgFloat(2), generic->GetArgFloat(3),
             ColorArg(generic, 4));
}

static void DrawPolyLinesGeneric(asIScriptGeneric* generic)
{
    DrawPolyLines(VectorArg(generic, 0), IntegerArg(generic, 1), generic->GetArgFloat(2), generic->GetArgFloat(3),
                  ColorArg(generic, 4));
}

static void DrawTextGeneric(asIScriptGeneric* generic)
{
    const auto* text = static_cast<const std::string*>(generic->GetArgObject(0));
    DrawText(text->c_str(), static_cast<int>(generic->GetArgDWord(1)), static_cast<int>(generic->GetArgDWord(2)),
             static_cast<int>(generic->GetArgDWord(3)), ColorArg(generic, 4));
}

static void MeasureTextGeneric(asIScriptGeneric* generic)
{
    const auto* text = static_cast<const std::string*>(generic->GetArgObject(0));
    generic->SetReturnDWord(static_cast<asDWORD>(MeasureText(text->c_str(), static_cast<int>(generic->GetArgDWord(1)))));
}

static void DrawFPSGeneric(asIScriptGeneric* generic)
{
    DrawFPS(static_cast<int>(generic->GetArgDWord(0)), static_cast<int>(generic->GetArgDWord(1)));
}

/** A named color. The registered property points at `value`, so the table must stay alive: it is static. */
struct NamedColor
{
    const char* name;
    Color value;
};

static std::array<NamedColor, 26> colors = {{
    {"LIGHTGRAY", LIGHTGRAY}, {"GRAY", GRAY},       {"DARKGRAY", DARKGRAY},     {"YELLOW", YELLOW},
    {"GOLD", GOLD},           {"ORANGE", ORANGE},   {"PINK", PINK},             {"RED", RED},
    {"MAROON", MAROON},       {"GREEN", GREEN},     {"LIME", LIME},             {"DARKGREEN", DARKGREEN},
    {"SKYBLUE", SKYBLUE},     {"BLUE", BLUE},       {"DARKBLUE", DARKBLUE},     {"PURPLE", PURPLE},
    {"VIOLET", VIOLET},       {"DARKPURPLE", DARKPURPLE}, {"BEIGE", BEIGE},     {"BROWN", BROWN},
    {"DARKBROWN", DARKBROWN}, {"WHITE", WHITE},     {"BLACK", BLACK},           {"BLANK", BLANK},
    {"MAGENTA", MAGENTA},     {"RAYWHITE", RAYWHITE},
}};

void RegisterDraw(Registrar& registrar)
{
    registrar.ObjectType("Color", sizeof(Color), asOBJ_VALUE | asOBJ_POD | asOBJ_APP_CLASS | asOBJ_APP_CLASS_ALLINTS);
    registrar.ObjectProperty("Color", "uint8 r", asOFFSET(Color, r));
    registrar.ObjectProperty("Color", "uint8 g", asOFFSET(Color, g));
    registrar.ObjectProperty("Color", "uint8 b", asOFFSET(Color, b));
    registrar.ObjectProperty("Color", "uint8 a", asOFFSET(Color, a));
    registrar.Behaviour("Color", asBEHAVE_CONSTRUCT, "void f()", ConstructColor);
    registrar.Behaviour("Color", asBEHAVE_CONSTRUCT, "void f(uint8 r, uint8 g, uint8 b, uint8 a = 255)", ConstructRgba);
    for (auto& color : colors)
        registrar.Property("const Color " + std::string(color.name), &color.value);

    registrar.Function("Color Fade(const Color &in color, float alpha)", FadeGeneric);
    registrar.Function("Color ColorAlpha(const Color &in color, float alpha)", FadeGeneric);
    registrar.Function("void DrawCircle(int x, int y, float radius, const Color &in color)", DrawCircleGeneric);
    registrar.Function("void DrawCircleLines(int x, int y, float radius, const Color &in color)", DrawCircleLinesGeneric);
    registrar.Function("void DrawLine(int x1, int y1, int x2, int y2, const Color &in color)", DrawLineGeneric);
    registrar.Function("void DrawRectangle(int x, int y, int width, int height, const Color &in color)",
                       DrawRectangleGeneric);
    registrar.Function("void DrawRectangleLines(int x, int y, int width, int height, const Color &in color)",
                       DrawRectangleLinesGeneric);
    registrar.Function("void DrawRectanglePro(float x, float y, float width, float height, const Vector2 &in origin, "
                       "float rotationDegrees, const Color &in color)",
                       DrawRectangleProGeneric);
    registrar.Function("void BeginDrawing()", BeginDrawingGeneric);
    registrar.Function("void EndDrawing()", EndDrawingGeneric);
    registrar.Function("void ClearBackground(const Color &in color)", ClearBackgroundGeneric);
    registrar.Function("void DrawLineV(const Vector2 &in from, const Vector2 &in to, const Color &in color)",
                       DrawLineVGeneric);
    registrar.Function(
        "void DrawLineEx(const Vector2 &in from, const Vector2 &in to, float thickness, const Color &in color)",
        DrawLineExGeneric);
    registrar.Function("void DrawCircleV(const Vector2 &in center, float radius, const Color &in color)",
                       DrawCircleVGeneric);
    registrar.Function("void DrawCircleLinesV(const Vector2 &in center, float radius, const Color &in color)",
                       DrawCircleLinesVGeneric);
    registrar.Function("void DrawRectangleV(const Vector2 &in position, const Vector2 &in size, const Color &in color)",
                       DrawRectangleVGeneric);
    registrar.Function("void DrawTriangle(const Vector2 &in a, const Vector2 &in b, const Vector2 &in c, "
                       "const Color &in color)",
                       DrawTriangleGeneric);
    registrar.Function("void DrawTriangleLines(const Vector2 &in a, const Vector2 &in b, const Vector2 &in c, "
                       "const Color &in color)",
                       DrawTriangleLinesGeneric);
    registrar.Function("void DrawPoly(const Vector2 &in center, int sides, float radius, float rotationDegrees, "
                       "const Color &in color)",
                       DrawPolyGeneric);
    registrar.Function("void DrawPolyLines(const Vector2 &in center, int sides, float radius, float rotationDegrees, "
                       "const Color &in color)",
                       DrawPolyLinesGeneric);
    registrar.Function("void DrawText(const string &in text, int x, int y, int fontSize, const Color &in color)",
                       DrawTextGeneric);
    registrar.Function("int MeasureText(const string &in text, int fontSize)", MeasureTextGeneric);
    registrar.Function("void DrawFPS(int x, int y)", DrawFPSGeneric);
}
}
