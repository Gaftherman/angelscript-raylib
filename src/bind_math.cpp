#include "registrar.h"

#include <cmath>
#include <new>
#include <raylib.h>

namespace asc_raylib
{
static float pi = PI;
static float degreesToRadians = DEG2RAD;
static float radiansToDegrees = RAD2DEG;

static Vector2& Self(asIScriptGeneric* generic)
{
    return *static_cast<Vector2*>(generic->GetObject());
}

static const Vector2& Other(asIScriptGeneric* generic)
{
    return *static_cast<const Vector2*>(generic->GetArgObject(0));
}

static void Return(asIScriptGeneric* generic, Vector2 value)
{
    new (generic->GetAddressOfReturnLocation()) Vector2(value);
}

static void Construct(asIScriptGeneric* generic)
{
    new (generic->GetObject()) Vector2{0.0f, 0.0f};
}

static void ConstructXY(asIScriptGeneric* generic)
{
    new (generic->GetObject()) Vector2{generic->GetArgFloat(0), generic->GetArgFloat(1)};
}

static void Add(asIScriptGeneric* generic)
{
    Return(generic, {Self(generic).x + Other(generic).x, Self(generic).y + Other(generic).y});
}

static void Subtract(asIScriptGeneric* generic)
{
    Return(generic, {Self(generic).x - Other(generic).x, Self(generic).y - Other(generic).y});
}

static void Scale(asIScriptGeneric* generic)
{
    const float factor = generic->GetArgFloat(0);
    Return(generic, {Self(generic).x * factor, Self(generic).y * factor});
}

static void Divide(asIScriptGeneric* generic)
{
    const float divisor = generic->GetArgFloat(0);
    Return(generic, {Self(generic).x / divisor, Self(generic).y / divisor});
}

static void Negate(asIScriptGeneric* generic)
{
    Return(generic, {-Self(generic).x, -Self(generic).y});
}

static void AddAssign(asIScriptGeneric* generic)
{
    Self(generic).x += Other(generic).x;
    Self(generic).y += Other(generic).y;
    generic->SetReturnAddress(&Self(generic));
}

static void SubtractAssign(asIScriptGeneric* generic)
{
    Self(generic).x -= Other(generic).x;
    Self(generic).y -= Other(generic).y;
    generic->SetReturnAddress(&Self(generic));
}

static void ScaleAssign(asIScriptGeneric* generic)
{
    Self(generic).x *= generic->GetArgFloat(0);
    Self(generic).y *= generic->GetArgFloat(0);
    generic->SetReturnAddress(&Self(generic));
}

static void DivideAssign(asIScriptGeneric* generic)
{
    Self(generic).x /= generic->GetArgFloat(0);
    Self(generic).y /= generic->GetArgFloat(0);
    generic->SetReturnAddress(&Self(generic));
}

static void Equals(asIScriptGeneric* generic)
{
    generic->SetReturnByte(Self(generic).x == Other(generic).x && Self(generic).y == Other(generic).y ? 1 : 0);
}

static void LengthSquared(asIScriptGeneric* generic)
{
    generic->SetReturnFloat(Self(generic).x * Self(generic).x + Self(generic).y * Self(generic).y);
}

static void Length(asIScriptGeneric* generic)
{
    generic->SetReturnFloat(std::sqrt(Self(generic).x * Self(generic).x + Self(generic).y * Self(generic).y));
}

static void Normalized(asIScriptGeneric* generic)
{
    const float length = std::sqrt(Self(generic).x * Self(generic).x + Self(generic).y * Self(generic).y);
    Return(generic, length > 0.0f ? Vector2{Self(generic).x / length, Self(generic).y / length} : Vector2{0.0f, 0.0f});
}

static void Dot(asIScriptGeneric* generic)
{
    generic->SetReturnFloat(Self(generic).x * Other(generic).x + Self(generic).y * Other(generic).y);
}

static void Cross(asIScriptGeneric* generic)
{
    generic->SetReturnFloat(Self(generic).x * Other(generic).y - Self(generic).y * Other(generic).x);
}

static void Perpendicular(asIScriptGeneric* generic)
{
    Return(generic, {-Self(generic).y, Self(generic).x});
}

static void DistanceTo(asIScriptGeneric* generic)
{
    const float dx = Self(generic).x - Other(generic).x;
    const float dy = Self(generic).y - Other(generic).y;
    generic->SetReturnFloat(std::sqrt(dx * dx + dy * dy));
}

static void Rotate(asIScriptGeneric* generic)
{
    const float angle = generic->GetArgFloat(0);
    const float c = std::cos(angle);
    const float s = std::sin(angle);
    Return(generic, {Self(generic).x * c - Self(generic).y * s, Self(generic).x * s + Self(generic).y * c});
}

static void LerpVector(asIScriptGeneric* generic)
{
    const float t = generic->GetArgFloat(1);
    Return(generic, {Self(generic).x + (Other(generic).x - Self(generic).x) * t,
                     Self(generic).y + (Other(generic).y - Self(generic).y) * t});
}

static void ClampValue(asIScriptGeneric* generic)
{
    const float low = generic->GetArgFloat(1);
    const float high = generic->GetArgFloat(2);
    const float value = generic->GetArgFloat(0);
    generic->SetReturnFloat(value < low ? low : value > high ? high : value);
}

static void LerpValue(asIScriptGeneric* generic)
{
    const float from = generic->GetArgFloat(0);
    generic->SetReturnFloat(from + (generic->GetArgFloat(1) - from) * generic->GetArgFloat(2));
}

void RegisterMath(Registrar& registrar)
{
    registrar.ObjectType("Vector2", sizeof(Vector2),
                         asOBJ_VALUE | asOBJ_POD | asOBJ_APP_CLASS | asOBJ_APP_CLASS_ALLFLOATS);
    registrar.ObjectProperty("Vector2", "float x", asOFFSET(Vector2, x));
    registrar.ObjectProperty("Vector2", "float y", asOFFSET(Vector2, y));
    registrar.Behaviour("Vector2", asBEHAVE_CONSTRUCT, "void f()", Construct);
    registrar.Behaviour("Vector2", asBEHAVE_CONSTRUCT, "void f(float x, float y)", ConstructXY);

    registrar.Method("Vector2", "Vector2 opAdd(const Vector2 &in) const", Add);
    registrar.Method("Vector2", "Vector2 opSub(const Vector2 &in) const", Subtract);
    registrar.Method("Vector2", "Vector2 opMul(float) const", Scale);
    registrar.Method("Vector2", "Vector2 opMul_r(float) const", Scale);
    registrar.Method("Vector2", "Vector2 opDiv(float) const", Divide);
    registrar.Method("Vector2", "Vector2 opNeg() const", Negate);
    registrar.Method("Vector2", "Vector2& opAddAssign(const Vector2 &in)", AddAssign);
    registrar.Method("Vector2", "Vector2& opSubAssign(const Vector2 &in)", SubtractAssign);
    registrar.Method("Vector2", "Vector2& opMulAssign(float)", ScaleAssign);
    registrar.Method("Vector2", "Vector2& opDivAssign(float)", DivideAssign);
    registrar.Method("Vector2", "bool opEquals(const Vector2 &in) const", Equals);

    registrar.Method("Vector2", "float length() const", Length);
    registrar.Method("Vector2", "float lengthSquared() const", LengthSquared);
    registrar.Method("Vector2", "Vector2 normalized() const", Normalized);
    registrar.Method("Vector2", "float dot(const Vector2 &in) const", Dot);
    registrar.Method("Vector2", "float cross(const Vector2 &in) const", Cross);
    registrar.Method("Vector2", "Vector2 perpendicular() const", Perpendicular);
    registrar.Method("Vector2", "float distanceTo(const Vector2 &in) const", DistanceTo);
    registrar.Method("Vector2", "Vector2 rotate(float radians) const", Rotate);
    registrar.Method("Vector2", "Vector2 lerp(const Vector2 &in to, float t) const", LerpVector);

    registrar.Function("float Clamp(float value, float low, float high)", ClampValue);
    registrar.Function("float Lerp(float from, float to, float t)", LerpValue);
    registrar.Property("const float PI", &pi);
    registrar.Property("const float DEG2RAD", &degreesToRadians);
    registrar.Property("const float RAD2DEG", &radiansToDegrees);
}
} // namespace asc_raylib
