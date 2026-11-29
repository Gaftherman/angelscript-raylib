#pragma once

#include <angelscript-cli/addon.h>
#include <string>

namespace asc_raylib
{
/** @brief Registers declarations on the engine through the generic calling convention and keeps the first failure. */
class Registrar
{
  public:
    Registrar(asIScriptEngine* engine, const asc_host_api* host) : engine(engine), host(host)
    {
    }

    /** @brief asSUCCESS, or asERROR if any registration was refused. */
    int Result() const
    {
        return failed ? asERROR : asSUCCESS;
    }

    void ObjectType(const char* name, int size, asDWORD flags)
    {
        Check(engine->RegisterObjectType(name, size, flags), name);
    }
    void ObjectProperty(const char* type, const char* declaration, int offset)
    {
        Check(engine->RegisterObjectProperty(type, declaration, offset), declaration);
    }
    void Behaviour(const char* type, asEBehaviours behaviour, const char* declaration, asGENFUNC_t function)
    {
        Check(engine->RegisterObjectBehaviour(type, behaviour, declaration, asFUNCTION(function), asCALL_GENERIC),
              declaration);
    }
    void Method(const char* type, const char* declaration, asGENFUNC_t function)
    {
        Check(engine->RegisterObjectMethod(type, declaration, asFUNCTION(function), asCALL_GENERIC), declaration);
    }
    void Function(const char* declaration, asGENFUNC_t function)
    {
        Check(engine->RegisterGlobalFunction(declaration, asFUNCTION(function), asCALL_GENERIC), declaration);
    }
    void Enum(const char* name)
    {
        Check(engine->RegisterEnum(name), name);
    }
    void EnumValue(const char* type, const char* name, int value)
    {
        Check(engine->RegisterEnumValue(type, name, value), name);
    }
    void Property(const std::string& declaration, void* address)
    {
        Check(engine->RegisterGlobalProperty(declaration.c_str(), address), declaration.c_str());
    }

  private:
    void Check(int code, const char* what)
    {
        if (code >= 0 || failed)
            return;
        failed = true;
        const std::string message =
            "could not register '" + std::string(what) + "' (code " + std::to_string(code) + ")";
        host->log(0, message.c_str());
    }

    asIScriptEngine* engine;
    const asc_host_api* host;
    bool failed = false;
};

void RegisterMath(Registrar& registrar);
void RegisterWindow(Registrar& registrar);
void RegisterDraw(Registrar& registrar);
void Register3D(Registrar& registrar);
void RegisterInput(Registrar& registrar);
} // namespace asc_raylib
