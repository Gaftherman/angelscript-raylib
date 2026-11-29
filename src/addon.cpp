#include "registrar.h"

#include <raylib.h>

ASC_ADDON_INFO("raylib", ASC_RAYLIB_VERSION)

namespace asc_raylib
{
/** Closes the window when the CLI unloads the library, for a script that ended without calling CloseWindow. */
static struct WindowGuard
{
    ~WindowGuard()
    {
        if (IsWindowReady())
            CloseWindow();
    }
} windowGuard;
} // namespace asc_raylib

ASC_ADDON_EXPORT int asc_addon_register(asIScriptEngine* engine, const asc_host_api* host)
{
    if (!host || host->abi != ASC_ADDON_ABI || host->angelscript_version != ANGELSCRIPT_VERSION)
        return asERROR;

    asc_raylib::Registrar registrar(engine, host);
    asc_raylib::RegisterMath(registrar);
    asc_raylib::RegisterWindow(registrar);
    asc_raylib::RegisterDraw(registrar);
    asc_raylib::Register3D(registrar);
    asc_raylib::RegisterInput(registrar);
    return registrar.Result();
}
