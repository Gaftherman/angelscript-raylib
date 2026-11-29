#include "registrar.h"

#include <raylib.h>
#include <string>

namespace asc_raylib
{
static const char* TextArg(asIScriptGeneric* generic, asUINT index)
{
    return static_cast<const std::string*>(generic->GetArgObject(index))->c_str();
}

static void InitWindowGeneric(asIScriptGeneric* generic)
{
    InitWindow(static_cast<int>(generic->GetArgDWord(0)), static_cast<int>(generic->GetArgDWord(1)),
               TextArg(generic, 2));
}

static void TakeScreenshotGeneric(asIScriptGeneric* generic)
{
    TakeScreenshot(TextArg(generic, 0));
}

static void CloseWindowGeneric(asIScriptGeneric*)
{
    CloseWindow();
}

static void WindowShouldCloseGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnByte(WindowShouldClose() ? 1 : 0);
}

static void IsWindowReadyGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnByte(IsWindowReady() ? 1 : 0);
}

static void SetWindowTitleGeneric(asIScriptGeneric* generic)
{
    SetWindowTitle(TextArg(generic, 0));
}

static void SetConfigFlagsGeneric(asIScriptGeneric* generic)
{
    SetConfigFlags(generic->GetArgDWord(0));
}

static void SetTargetFPSGeneric(asIScriptGeneric* generic)
{
    SetTargetFPS(static_cast<int>(generic->GetArgDWord(0)));
}

static void GetFrameTimeGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnFloat(GetFrameTime());
}

static void GetTimeGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnDouble(GetTime());
}

static void GetFPSGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnDWord(static_cast<asDWORD>(GetFPS()));
}

static void GetScreenWidthGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnDWord(static_cast<asDWORD>(GetScreenWidth()));
}

static void GetScreenHeightGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnDWord(static_cast<asDWORD>(GetScreenHeight()));
}

static void GetRandomValueGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnDWord(static_cast<asDWORD>(
        GetRandomValue(static_cast<int>(generic->GetArgDWord(0)), static_cast<int>(generic->GetArgDWord(1)))));
}

static void SetRandomSeedGeneric(asIScriptGeneric* generic)
{
    SetRandomSeed(generic->GetArgDWord(0));
}

void RegisterWindow(Registrar& registrar)
{
    registrar.Enum("ConfigFlags");
    registrar.EnumValue("ConfigFlags", "FLAG_VSYNC_HINT", FLAG_VSYNC_HINT);
    registrar.EnumValue("ConfigFlags", "FLAG_MSAA_4X_HINT", FLAG_MSAA_4X_HINT);
    registrar.EnumValue("ConfigFlags", "FLAG_WINDOW_RESIZABLE", FLAG_WINDOW_RESIZABLE);

    registrar.Function("void SetConfigFlags(uint flags)", SetConfigFlagsGeneric);
    registrar.Function("void InitWindow(int width, int height, const string &in title)", InitWindowGeneric);
    registrar.Function("void CloseWindow()", CloseWindowGeneric);
    registrar.Function("bool WindowShouldClose()", WindowShouldCloseGeneric);
    registrar.Function("bool IsWindowReady()", IsWindowReadyGeneric);
    registrar.Function("void SetWindowTitle(const string &in title)", SetWindowTitleGeneric);
    registrar.Function("void TakeScreenshot(const string &in fileName)", TakeScreenshotGeneric);
    registrar.Function("void SetTargetFPS(int fps)", SetTargetFPSGeneric);
    registrar.Function("float GetFrameTime()", GetFrameTimeGeneric);
    registrar.Function("double GetTime()", GetTimeGeneric);
    registrar.Function("int GetFPS()", GetFPSGeneric);
    registrar.Function("int GetScreenWidth()", GetScreenWidthGeneric);
    registrar.Function("int GetScreenHeight()", GetScreenHeightGeneric);
    registrar.Function("int GetRandomValue(int min, int max)", GetRandomValueGeneric);
    registrar.Function("void SetRandomSeed(uint seed)", SetRandomSeedGeneric);
}
} // namespace asc_raylib
