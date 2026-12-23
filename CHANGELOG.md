# Changelog

## Unreleased

## [0.1.0](https://github.com/Deepak123bharat/rocks-fs/releases/tag/v0.1.0) - 2026-12-23

First numbered release of `rocks.fs` for Lua 5.1 through 5.4 and LuaJIT 2.1.

### Fixed

- `fs.copy` reports read, write and close failures, including buffered write errors. [#2](https://github.com/Deepak123bharat/rocks-fs/pull/2)
- `fs.move` preserves the source on copy failure, checks the final filename when moving into a directory, and reports source removal errors. [#8](https://github.com/Deepak123bharat/rocks-fs/pull/8)
- On Windows, `fs.replace_file` attempts the replacement without deleting the original first. [#4](https://github.com/Deepak123bharat/rocks-fs/pull/4)
- `fs.copy` rejects two paths to the same file, including hard links and case variants on case-insensitive filesystems. [#9](https://github.com/Deepak123bharat/rocks-fs/pull/9)
- `fs.is_writable` uses an exclusive temporary directory probe so existing files survive name collisions. [#6](https://github.com/Deepak123bharat/rocks-fs/pull/6)
- Unix initialization works without LuaRocks internals on the application's Lua path. Initialization no longer prints unsolicited diagnostics. [#10](https://github.com/Deepak123bharat/rocks-fs/pull/10)

### Changed

- Recursive operations stop at symbolic links and Windows junctions. `fs.find` lists child links. `fs.copy_dir` and `fs.copy_contents` report an error on links. `fs.remove_dir` rejects a link as its root and unlinks child links. `fs.delete` removes a link itself and returns the result. [#7](https://github.com/Deepak123bharat/rocks-fs/pull/7)

### Upgrading from the development build

- On Windows, rebuild through LuaRocks to install the native helper. Source builds need a C compiler, Lua and Windows API headers, and LuaFileSystem 1.9.0 or newer.
- Check the return values of copy and move operations. A failed copy can leave a partial destination. If you previously followed directory links, decide explicitly how to handle them.
