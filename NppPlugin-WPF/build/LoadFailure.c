// Compiled into the native DLL. DNNE calls dnne_abort when it can't load .NET or the managed DLL.
// Without this file Notepad++ would just crash, and nobody would know why.
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <wchar.h>
#include <dnne.h>

#pragma comment(lib, "User32.lib")

DNNE_EXTERN_C DNNE_API void dnne_abort(enum failure_type type, int error_code)
{
    static const wchar_t* reason;
    static wchar_t path[1024];
    static wchar_t text[2560];
    HMODULE module = NULL;

    // Error codes: https://github.com/dotnet/runtime/blob/main/docs/design/features/host-error-codes.md
    switch ((unsigned int)error_code)
    {
    case 0x80008083: // CoreHostLibMissingFailure
    case 0x80008096: // FrameworkMissingFailure
        reason = L"The .NET Desktop Runtime this plugin needs is not installed. It has to have the same architecture (x64 or x86) as Notepad++.";
        break;
    case 0x80008093: // InvalidConfigFile
        reason = L"The .runtimeconfig.json file of the plugin is missing or invalid. Copy all files of the plugin into its folder.";
        break;
    case 0x8000809c: // FrameworkCompatFailure
    case 0x800080a5: // CoreHostIncompatibleConfig
        reason = L"Another plugin has already loaded a .NET version that doesn't fit this plugin.";
        break;
    default:
        reason = type == failure_load_runtime ? L".NET could not be started." : L"A DLL of the plugin is missing or damaged. Copy all files of the plugin into its folder.";
        break;
    }

    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)&reason, &module);
    GetModuleFileNameW(module, path, 1024);
    path[1023] = L'\0';
    _snwprintf(text, 2559, L"This plugin could not be loaded:\n%ls\n\n%ls\n\nError code: 0x%08X\n\nNotepad++ has to close now. Fix the problem or remove the plugin's folder before you start it again.", path, reason, (unsigned int)error_code);
    MessageBoxW(NULL, text, L"Notepad++ plugin error", MB_OK | MB_ICONERROR | MB_TASKMODAL | MB_SETFOREGROUND);
    // DNNE ends the process when this function returns
}
