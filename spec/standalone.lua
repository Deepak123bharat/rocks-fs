-- Run with plain Lua after installing the rock, outside the Busted runner.
-- An application may have LuaRocks on PATH without its modules on LUA_PATH.
for _, name in ipairs({ "luarocks.path", "luarocks.util" }) do
   package.loaded[name] = nil
   package.preload[name] = function()
      error("LuaRocks internals unavailable")
   end
end

local fs = require("rocks.fs")
local windows = package.config:sub(1, 1) == "\\"
local original_print = print
local printed = false
print = function() printed = true end
fs.init(windows and { "win32" } or { "unix" })
print = original_print

assert(type(fs.absolute_name) == "function", "filesystem backend did not load")
assert(fs.is_dir(fs.absolute_name(".")))
assert(not printed, "fs.init printed diagnostics without verbose mode")
if windows then
   assert(require("rocks.fs.win32.api").same_file)
end
