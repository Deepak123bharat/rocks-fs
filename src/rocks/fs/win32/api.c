/* Windows filesystem operations unavailable through the Lua C runtime. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <lua.h>
#include <lauxlib.h>

static int windows_error(lua_State *L, const char *operation, DWORD code)
{
    char message[512];
    lua_pushnil(L);
    if (!FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                        NULL, code, 0, message, sizeof(message), NULL)) {
        lua_pushfstring(L, "%s failed (Windows error %d)", operation, (int)code);
    } else {
        lua_pushfstring(L, "%s: %s", operation, message);
    }
    lua_pushinteger(L, code);
    return 3;
}

static int replace_file(lua_State *L)
{
    const char *target = luaL_checkstring(L, 1);
    const char *source = luaL_checkstring(L, 2);

    /* Never unlink the destination or fall back to a cross-volume copy. */
    if (!MoveFileExA(source, target, MOVEFILE_REPLACE_EXISTING))
        return windows_error(L, "MoveFileEx", GetLastError());

    lua_pushboolean(L, 1);
    return 1;
}

__declspec(dllexport) int luaopen_rocks_fs_win32_api(lua_State *L)
{
    lua_newtable(L);
    lua_pushcfunction(L, replace_file);
    lua_setfield(L, -2, "replace_file");
    return 1;
}
