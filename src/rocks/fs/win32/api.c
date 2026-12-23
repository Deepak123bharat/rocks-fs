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

static DWORD file_info(const char *path, BY_HANDLE_FILE_INFORMATION *info)
{
    DWORD error = ERROR_SUCCESS;
    HANDLE file = CreateFileA(path, 0,
                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return GetLastError();
    if (!GetFileInformationByHandle(file, info))
        error = GetLastError();
    CloseHandle(file);
    return error;
}

static int same_file(lua_State *L)
{
    const char *source = luaL_checkstring(L, 1);
    const char *target = luaL_checkstring(L, 2);
    BY_HANDLE_FILE_INFORMATION src, dst;
    DWORD error = file_info(target, &dst);

    if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) {
        lua_pushboolean(L, 0);
        return 1;
    }
    if (error == ERROR_SUCCESS)
        error = file_info(source, &src);
    if (error != ERROR_SUCCESS)
        return windows_error(L, "Cannot compare files", error);

    lua_pushboolean(L, src.dwVolumeSerialNumber == dst.dwVolumeSerialNumber &&
                       src.nFileIndexHigh == dst.nFileIndexHigh &&
                       src.nFileIndexLow == dst.nFileIndexLow);
    return 1;
}

__declspec(dllexport) int luaopen_rocks_fs_win32_api(lua_State *L)
{
    lua_newtable(L);
    lua_pushcfunction(L, replace_file);
    lua_setfield(L, -2, "replace_file");
    lua_pushcfunction(L, same_file);
    lua_setfield(L, -2, "same_file");
    return 1;
}
