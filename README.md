[![Build Status](https://travis-ci.com/Deepak123bharat/rocks-fs.svg?branch=master)](https://travis-ci.com/github/Deepak123bharat/rocks-fs)
[![Build status](https://ci.appveyor.com/api/projects/status/lc19rwfe8g4n0rri/branch/master?svg=true)](https://ci.appveyor.com/project/Deepak123bharat/rocks-fs/branch/master)

# rocks-fs - File System Library for Lua

# Description

Rocks-fs is a Lua implementation of filesystem and platform abstractions.

# LuaRocks Installation

```
luarocks install rocks-fs
```

On Windows, LuaRocks builds a small native module using the Windows SDK.
When running from a source checkout, run `luarocks make --dev` first so
`fs.replace_file` can replace existing files without deleting them first.

