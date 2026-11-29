#include "registrar.h"

#include <new>
#include <raylib.h>
#include <string>

namespace asc_raylib
{
static int IntArg(asIScriptGeneric* generic)
{
    return static_cast<int>(generic->GetArgDWord(0));
}

static void IsKeyDownGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnByte(IsKeyDown(IntArg(generic)) ? 1 : 0);
}

static void IsKeyPressedGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnByte(IsKeyPressed(IntArg(generic)) ? 1 : 0);
}

static void IsKeyReleasedGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnByte(IsKeyReleased(IntArg(generic)) ? 1 : 0);
}

static void IsMouseButtonDownGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnByte(IsMouseButtonDown(IntArg(generic)) ? 1 : 0);
}

static void IsMouseButtonPressedGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnByte(IsMouseButtonPressed(IntArg(generic)) ? 1 : 0);
}

static void IsMouseButtonReleasedGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnByte(IsMouseButtonReleased(IntArg(generic)) ? 1 : 0);
}

static void GetMousePositionGeneric(asIScriptGeneric* generic)
{
    new (generic->GetAddressOfReturnLocation()) Vector2(GetMousePosition());
}

static void GetMouseWheelMoveGeneric(asIScriptGeneric* generic)
{
    generic->SetReturnFloat(GetMouseWheelMove());
}

void RegisterInput(Registrar& registrar)
{
    registrar.Enum("Key");
    registrar.EnumValue("Key", "KEY_SPACE", KEY_SPACE);
    registrar.EnumValue("Key", "KEY_ESCAPE", KEY_ESCAPE);
    registrar.EnumValue("Key", "KEY_ENTER", KEY_ENTER);
    registrar.EnumValue("Key", "KEY_TAB", KEY_TAB);
    registrar.EnumValue("Key", "KEY_BACKSPACE", KEY_BACKSPACE);
    registrar.EnumValue("Key", "KEY_RIGHT", KEY_RIGHT);
    registrar.EnumValue("Key", "KEY_LEFT", KEY_LEFT);
    registrar.EnumValue("Key", "KEY_DOWN", KEY_DOWN);
    registrar.EnumValue("Key", "KEY_UP", KEY_UP);
    registrar.EnumValue("Key", "KEY_LEFT_SHIFT", KEY_LEFT_SHIFT);
    registrar.EnumValue("Key", "KEY_LEFT_CONTROL", KEY_LEFT_CONTROL);
    registrar.EnumValue("Key", "KEY_LEFT_ALT", KEY_LEFT_ALT);
    registrar.EnumValue("Key", "KEY_RIGHT_SHIFT", KEY_RIGHT_SHIFT);
    registrar.EnumValue("Key", "KEY_RIGHT_CONTROL", KEY_RIGHT_CONTROL);
    registrar.EnumValue("Key", "KEY_RIGHT_ALT", KEY_RIGHT_ALT);
    registrar.EnumValue("Key", "KEY_DELETE", KEY_DELETE);
    registrar.EnumValue("Key", "KEY_INSERT", KEY_INSERT);
    registrar.EnumValue("Key", "KEY_HOME", KEY_HOME);
    registrar.EnumValue("Key", "KEY_END", KEY_END);
    registrar.EnumValue("Key", "KEY_PAGE_UP", KEY_PAGE_UP);
    registrar.EnumValue("Key", "KEY_PAGE_DOWN", KEY_PAGE_DOWN);
    registrar.EnumValue("Key", "KEY_COMMA", KEY_COMMA);
    registrar.EnumValue("Key", "KEY_PERIOD", KEY_PERIOD);
    registrar.EnumValue("Key", "KEY_MINUS", KEY_MINUS);
    registrar.EnumValue("Key", "KEY_EQUAL", KEY_EQUAL);
    registrar.EnumValue("Key", "KEY_SLASH", KEY_SLASH);
    registrar.EnumValue("Key", "KEY_SEMICOLON", KEY_SEMICOLON);
    for (int number = 1; number <= 12; ++number)
        registrar.EnumValue("Key", ("KEY_F" + std::to_string(number)).c_str(), KEY_F1 + number - 1);
    for (int offset = 0; offset < 26; ++offset)
        registrar.EnumValue("Key", ("KEY_" + std::string(1, static_cast<char>('A' + offset))).c_str(), KEY_A + offset);
    for (int digit = 0; digit < 10; ++digit)
        registrar.EnumValue("Key", ("KEY_" + std::to_string(digit)).c_str(), KEY_ZERO + digit);

    registrar.Enum("MouseButton");
    registrar.EnumValue("MouseButton", "MOUSE_BUTTON_LEFT", MOUSE_BUTTON_LEFT);
    registrar.EnumValue("MouseButton", "MOUSE_BUTTON_RIGHT", MOUSE_BUTTON_RIGHT);
    registrar.EnumValue("MouseButton", "MOUSE_BUTTON_MIDDLE", MOUSE_BUTTON_MIDDLE);

    registrar.Function("bool IsKeyDown(Key key)", IsKeyDownGeneric);
    registrar.Function("bool IsKeyPressed(Key key)", IsKeyPressedGeneric);
    registrar.Function("bool IsKeyReleased(Key key)", IsKeyReleasedGeneric);
    registrar.Function("bool IsMouseButtonDown(MouseButton button)", IsMouseButtonDownGeneric);
    registrar.Function("bool IsMouseButtonPressed(MouseButton button)", IsMouseButtonPressedGeneric);
    registrar.Function("bool IsMouseButtonReleased(MouseButton button)", IsMouseButtonReleasedGeneric);
    registrar.Function("Vector2 GetMousePosition()", GetMousePositionGeneric);
    registrar.Function("float GetMouseWheelMove()", GetMouseWheelMoveGeneric);
}
} // namespace asc_raylib
