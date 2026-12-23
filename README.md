# rocks-fs

[![CI](https://github.com/Deepak123bharat/rocks-fs/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/Deepak123bharat/rocks-fs/actions/workflows/ci.yml)
[![LuaRocks](https://img.shields.io/luarocks/v/deepak123bharat/rocks-fs)](https://luarocks.org/modules/deepak123bharat/rocks-fs)

Use `rocks.fs` to list directories, walk trees, and copy, move or replace files from Lua on Unix and Windows.

## Install

```sh
luarocks install rocks-fs
```

Use Lua 5.1 through 5.4 or LuaJIT 2.1. To install this exact release, run `luarocks install rocks-fs 0.1.0-1`.

LuaRocks installs `rocks-dir`, LuaFileSystem, LuaSocket and md5. Unix also uses luaposix. Building native code requires a compatible C compiler and Lua headers. Windows builds need Windows API headers and LuaFileSystem 1.9.0 or newer. LuaRocks builds the Windows helper as part of installation.

## List the current directory

Save this as `list.lua` and run `lua list.lua` in a directory you can read.

```lua
local fs = require("rocks.fs")
local windows = package.config:sub(1, 1) == "\\"
fs.init(windows and { "win32" } or { "unix" })

local here = fs.absolute_name(".")
for _, name in ipairs(fs.list_dir(here)) do
   print(name)
end
```

Call `fs.init` once before using filesystem operations. To load platform-specific behavior, pass the most specific platform first, for example `{ "linux", "unix" }` or `{ "macosx", "unix" }`.

## Common operations

| Function | Behavior |
| --- | --- |
| `fs.list_dir(path)` | Returns the names directly inside a directory. |
| `fs.find(path)` | Lists relative paths recursively, including child links without descending into them. |
| `fs.copy(src, dst)` | Copies one file. It can overwrite a different destination file. |
| `fs.move(src, dst)` | Moves a file and refuses an existing destination. A failed copy leaves the source in place. |
| `fs.replace_file(old, new)` | Moves `new` over `old`. Pass the existing destination first. |
| `fs.copy_dir(src, dst)` | Copies a tree and reports an error on a link. |
| `fs.is_writable(path)` | Estimates writability. Always check the result of the actual write. |

### Handle errors

After initialization, check each operation before using its result. This example assumes `input.txt` exists and `backup.txt` can be overwritten.

```lua
local ok, err = fs.copy("input.txt", "backup.txt")
if not ok then
   io.stderr:write("Copy failed: ", tostring(err), "\n")
end
```

A failed copy can leave a partial file or directory tree. Recursive operations assume a stable tree. Avoid changing paths or links while walking it.

## Build and test from a checkout

```sh
luarocks make rocks-fs-dev-1.rockspec
lua spec/standalone.lua
luarocks install --dev rocks-sysdetect
luarocks test rocks-fs-dev-1.rockspec
```

The standalone check runs before the test-only platform detector is installed. On Windows, run the build from a shell configured for your compiler.

See the [changelog](CHANGELOG.md) for upgrade notes and the [release guide](RELEASING.md) for publishing steps. When [reporting a problem](https://github.com/Deepak123bharat/rocks-fs/issues), include your operating system, Lua version, package version and a small example.

## License

[MIT](LICENSE). The filesystem implementation is derived from [LuaRocks](https://github.com/luarocks/luarocks).

