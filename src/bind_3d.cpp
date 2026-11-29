#include "registrar.h"

#include <cmath>
#include <new>
#include <raylib.h>
#include <rlgl.h>

namespace asc_raylib
{
static Vector3& Self(asIScriptGeneric* generic)
{
    return *static_cast<Vector3*>(generic->GetObject());
}

static const Vector3& VectorArg(asIScriptGeneric* generic, asUINT index)
{
    return *static_cast<const Vector3*>(generic->GetArgObject(index));
}

static Color ColorArg(asIScriptGeneric* generic, asUINT index)
{
    return *static_cast<const Color*>(generic->GetArgObject(index));
}

static int IntegerArg(asIScriptGeneric* generic, asUINT index)
{
    return static_cast<int>(generic->GetArgDWord(index));
}

static void Return(asIScriptGeneric* generic, Vector3 value)
{
    new (generic->GetAddressOfReturnLocation()) Vector3(value);
}

static void Construct(asIScriptGeneric* generic)
{
    new (generic->GetObject()) Vector3{};
}

static void ConstructXYZ(asIScriptGeneric* generic)
{
    new (generic->GetObject()) Vector3{generic->GetArgFloat(0), generic->GetArgFloat(1), generic->GetArgFloat(2)};
}

static void Add(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    const Vector3& other = VectorArg(generic, 0);
    Return(generic, {v.x + other.x, v.y + other.y, v.z + other.z});
}

static void Subtract(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    const Vector3& other = VectorArg(generic, 0);
    Return(generic, {v.x - other.x, v.y - other.y, v.z - other.z});
}

static void Multiply(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    const float factor = generic->GetArgFloat(0);
    Return(generic, {v.x * factor, v.y * factor, v.z * factor});
}

static void Divide(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    const float divisor = generic->GetArgFloat(0);
    Return(generic, {v.x / divisor, v.y / divisor, v.z / divisor});
}

static void Negate(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    Return(generic, {-v.x, -v.y, -v.z});
}

static void AddAssign(asIScriptGeneric* generic)
{
    Vector3& v = Self(generic);
    const Vector3& other = VectorArg(generic, 0);
    v.x += other.x;
    v.y += other.y;
    v.z += other.z;
    generic->SetReturnAddress(&v);
}

static void SubtractAssign(asIScriptGeneric* generic)
{
    Vector3& v = Self(generic);
    const Vector3& other = VectorArg(generic, 0);
    v.x -= other.x;
    v.y -= other.y;
    v.z -= other.z;
    generic->SetReturnAddress(&v);
}

static void MultiplyAssign(asIScriptGeneric* generic)
{
    Vector3& v = Self(generic);
    const float factor = generic->GetArgFloat(0);
    v.x *= factor;
    v.y *= factor;
    v.z *= factor;
    generic->SetReturnAddress(&v);
}

static void DivideAssign(asIScriptGeneric* generic)
{
    Vector3& v = Self(generic);
    const float divisor = generic->GetArgFloat(0);
    v.x /= divisor;
    v.y /= divisor;
    v.z /= divisor;
    generic->SetReturnAddress(&v);
}

static void Equals(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    const Vector3& other = VectorArg(generic, 0);
    generic->SetReturnByte(v.x == other.x && v.y == other.y && v.z == other.z ? 1 : 0);
}

static float DotProduct(const Vector3& a, const Vector3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static void LengthSquared(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    generic->SetReturnFloat(DotProduct(v, v));
}

static void Length(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    generic->SetReturnFloat(std::sqrt(DotProduct(v, v)));
}

static void Normalized(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    const float length = std::sqrt(DotProduct(v, v));
    Return(generic, length > 0.0f ? Vector3{v.x / length, v.y / length, v.z / length} : Vector3{});
}

static void Dot(asIScriptGeneric* generic)
{
    generic->SetReturnFloat(DotProduct(Self(generic), VectorArg(generic, 0)));
}

static void Cross(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    const Vector3& other = VectorArg(generic, 0);
    Return(generic, {v.y * other.z - v.z * other.y, v.z * other.x - v.x * other.z, v.x * other.y - v.y * other.x});
}

static void DistanceTo(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    const Vector3& other = VectorArg(generic, 0);
    const Vector3 delta{v.x - other.x, v.y - other.y, v.z - other.z};
    generic->SetReturnFloat(std::sqrt(DotProduct(delta, delta)));
}

static void RotateY(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    const float angle = generic->GetArgFloat(0);
    const float c = std::cos(angle);
    const float s = std::sin(angle);
    Return(generic, {v.x * c + v.z * s, v.y, v.z * c - v.x * s});
}

static void LerpVector(asIScriptGeneric* generic)
{
    const Vector3& v = Self(generic);
    const Vector3& other = VectorArg(generic, 0);
    const float t = generic->GetArgFloat(1);
    Return(generic, {v.x + (other.x - v.x) * t, v.y + (other.y - v.y) * t, v.z + (other.z - v.z) * t});
}

static void ConstructCamera(asIScriptGeneric* generic)
{
    new (generic->GetObject()) Camera3D{{0.0f, 0.0f, 1.0f}, {}, {0.0f, 1.0f, 0.0f}, 45.0f, CAMERA_PERSPECTIVE};
}

static void ConstructPerspectiveCamera(asIScriptGeneric* generic)
{
    new (generic->GetObject()) Camera3D{
        VectorArg(generic, 0), VectorArg(generic, 1), {0.0f, 1.0f, 0.0f}, generic->GetArgFloat(2), CAMERA_PERSPECTIVE};
}

static void BeginMode3DGeneric(asIScriptGeneric* generic)
{
    BeginMode3D(*static_cast<const Camera3D*>(generic->GetArgObject(0)));
}

static void EndMode3DGeneric(asIScriptGeneric*)
{
    EndMode3D();
}

static void DrawCubeGeneric(asIScriptGeneric* generic)
{
    DrawCube(VectorArg(generic, 0), generic->GetArgFloat(1), generic->GetArgFloat(2), generic->GetArgFloat(3),
             ColorArg(generic, 4));
}

static void DrawCubeWiresGeneric(asIScriptGeneric* generic)
{
    DrawCubeWires(VectorArg(generic, 0), generic->GetArgFloat(1), generic->GetArgFloat(2), generic->GetArgFloat(3),
                  ColorArg(generic, 4));
}

static void DrawSphereGeneric(asIScriptGeneric* generic)
{
    DrawSphere(VectorArg(generic, 0), generic->GetArgFloat(1), ColorArg(generic, 2));
}

static void DrawSphereWiresGeneric(asIScriptGeneric* generic)
{
    DrawSphereWires(VectorArg(generic, 0), generic->GetArgFloat(1), IntegerArg(generic, 2), IntegerArg(generic, 3),
                    ColorArg(generic, 4));
}

static void DrawCylinderGeneric(asIScriptGeneric* generic)
{
    DrawCylinder(VectorArg(generic, 0), generic->GetArgFloat(1), generic->GetArgFloat(2), generic->GetArgFloat(3),
                 IntegerArg(generic, 4), ColorArg(generic, 5));
}

static void DrawCylinderWiresGeneric(asIScriptGeneric* generic)
{
    DrawCylinderWires(VectorArg(generic, 0), generic->GetArgFloat(1), generic->GetArgFloat(2), generic->GetArgFloat(3),
                      IntegerArg(generic, 4), ColorArg(generic, 5));
}

static void DrawLine3DGeneric(asIScriptGeneric* generic)
{
    DrawLine3D(VectorArg(generic, 0), VectorArg(generic, 1), ColorArg(generic, 2));
}

static void DrawGridGeneric(asIScriptGeneric* generic)
{
    DrawGrid(IntegerArg(generic, 0), generic->GetArgFloat(1));
}

static void DrawTriangle3DGeneric(asIScriptGeneric* generic)
{
    DrawTriangle3D(VectorArg(generic, 0), VectorArg(generic, 1), VectorArg(generic, 2), ColorArg(generic, 3));
}

static void DrawPlaneGeneric(asIScriptGeneric* generic)
{
    const auto& size = *static_cast<const Vector2*>(generic->GetArgObject(1));
    DrawPlane(VectorArg(generic, 0), size, ColorArg(generic, 2));
}

static void PushMatrixGeneric(asIScriptGeneric*)
{
    rlPushMatrix();
}

static void PopMatrixGeneric(asIScriptGeneric*)
{
    rlPopMatrix();
}

static void RotateGeneric(asIScriptGeneric* generic)
{
    rlRotatef(generic->GetArgFloat(0), generic->GetArgFloat(1), generic->GetArgFloat(2), generic->GetArgFloat(3));
}

static void TranslateGeneric(asIScriptGeneric* generic)
{
    rlTranslatef(generic->GetArgFloat(0), generic->GetArgFloat(1), generic->GetArgFloat(2));
}

static void ScaleGeneric(asIScriptGeneric* generic)
{
    rlScalef(generic->GetArgFloat(0), generic->GetArgFloat(1), generic->GetArgFloat(2));
}

void Register3D(Registrar& registrar)
{
    registrar.ObjectType("Vector3", sizeof(Vector3),
                         asOBJ_VALUE | asOBJ_POD | asOBJ_APP_CLASS | asOBJ_APP_CLASS_ALLFLOATS);
    registrar.ObjectProperty("Vector3", "float x", asOFFSET(Vector3, x));
    registrar.ObjectProperty("Vector3", "float y", asOFFSET(Vector3, y));
    registrar.ObjectProperty("Vector3", "float z", asOFFSET(Vector3, z));
    registrar.Behaviour("Vector3", asBEHAVE_CONSTRUCT, "void f()", Construct);
    registrar.Behaviour("Vector3", asBEHAVE_CONSTRUCT, "void f(float x, float y, float z)", ConstructXYZ);

    registrar.Method("Vector3", "Vector3 opAdd(const Vector3 &in) const", Add);
    registrar.Method("Vector3", "Vector3 opSub(const Vector3 &in) const", Subtract);
    registrar.Method("Vector3", "Vector3 opMul(float) const", Multiply);
    registrar.Method("Vector3", "Vector3 opMul_r(float) const", Multiply);
    registrar.Method("Vector3", "Vector3 opDiv(float) const", Divide);
    registrar.Method("Vector3", "Vector3 opNeg() const", Negate);
    registrar.Method("Vector3", "Vector3& opAddAssign(const Vector3 &in)", AddAssign);
    registrar.Method("Vector3", "Vector3& opSubAssign(const Vector3 &in)", SubtractAssign);
    registrar.Method("Vector3", "Vector3& opMulAssign(float)", MultiplyAssign);
    registrar.Method("Vector3", "Vector3& opDivAssign(float)", DivideAssign);
    registrar.Method("Vector3", "bool opEquals(const Vector3 &in) const", Equals);
    registrar.Method("Vector3", "float length() const", Length);
    registrar.Method("Vector3", "float lengthSquared() const", LengthSquared);
    registrar.Method("Vector3", "Vector3 normalized() const", Normalized);
    registrar.Method("Vector3", "float dot(const Vector3 &in) const", Dot);
    registrar.Method("Vector3", "Vector3 cross(const Vector3 &in) const", Cross);
    registrar.Method("Vector3", "float distanceTo(const Vector3 &in) const", DistanceTo);
    registrar.Method("Vector3", "Vector3 rotateY(float radians) const", RotateY);
    registrar.Method("Vector3", "Vector3 lerp(const Vector3 &in to, float t) const", LerpVector);

    registrar.ObjectType("Camera3D", sizeof(Camera3D), asOBJ_VALUE | asOBJ_POD | asOBJ_APP_CLASS);
    registrar.ObjectProperty("Camera3D", "Vector3 position", asOFFSET(Camera3D, position));
    registrar.ObjectProperty("Camera3D", "Vector3 target", asOFFSET(Camera3D, target));
    registrar.ObjectProperty("Camera3D", "Vector3 up", asOFFSET(Camera3D, up));
    registrar.ObjectProperty("Camera3D", "float fovy", asOFFSET(Camera3D, fovy));
    registrar.ObjectProperty("Camera3D", "int projection", asOFFSET(Camera3D, projection));
    registrar.Behaviour("Camera3D", asBEHAVE_CONSTRUCT, "void f()", ConstructCamera);
    registrar.Behaviour("Camera3D", asBEHAVE_CONSTRUCT,
                        "void f(const Vector3 &in position, const Vector3 &in target, "
                        "float fovy)",
                        ConstructPerspectiveCamera);

    registrar.Function("void BeginMode3D(const Camera3D &in camera)", BeginMode3DGeneric);
    registrar.Function("void EndMode3D()", EndMode3DGeneric);
    registrar.Function("void DrawCube(const Vector3 &in position, float width, float height, float length, "
                       "const Color &in color)",
                       DrawCubeGeneric);
    registrar.Function("void DrawCubeWires(const Vector3 &in position, float width, float height, float length, "
                       "const Color &in color)",
                       DrawCubeWiresGeneric);
    registrar.Function("void DrawSphere(const Vector3 &in position, float radius, const Color &in color)",
                       DrawSphereGeneric);
    registrar.Function("void DrawSphereWires(const Vector3 &in position, float radius, int rings, int slices, "
                       "const Color &in color)",
                       DrawSphereWiresGeneric);
    registrar.Function(
        "void DrawCylinder(const Vector3 &in position, float radiusTop, float radiusBottom, float height, "
        "int slices, const Color &in color)",
        DrawCylinderGeneric);
    registrar.Function("void DrawCylinderWires(const Vector3 &in position, float radiusTop, float radiusBottom, "
                       "float height, int slices, const Color &in color)",
                       DrawCylinderWiresGeneric);
    registrar.Function("void DrawLine3D(const Vector3 &in start, const Vector3 &in end, const Color &in color)",
                       DrawLine3DGeneric);
    registrar.Function("void DrawGrid(int slices, float spacing)", DrawGridGeneric);
    registrar.Function("void DrawTriangle3D(const Vector3 &in v1, const Vector3 &in v2, const Vector3 &in v3, "
                       "const Color &in color)",
                       DrawTriangle3DGeneric);
    registrar.Function("void DrawPlane(const Vector3 &in center, const Vector2 &in size, const Color &in color)",
                       DrawPlaneGeneric);
    registrar.Function("void PushMatrix()", PushMatrixGeneric);
    registrar.Function("void PopMatrix()", PopMatrixGeneric);
    registrar.Function("void Rotate(float degrees, float x, float y, float z)", RotateGeneric);
    registrar.Function("void Translate(float x, float y, float z)", TranslateGeneric);
    registrar.Function("void Scale(float x, float y, float z)", ScaleGeneric);
}
} // namespace asc_raylib
