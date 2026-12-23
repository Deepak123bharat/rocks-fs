# Releasing rocks-fs

Use one short-lived release branch per upstream version. The examples use `0.1.0`. Replace it with the version being prepared.

## 1. Check the release scope

- Verify the intended changes and tests are in `master`. For stacked pull requests, check that the child changes reached `master` even when GitHub marks the PR as merged.
- Check that runtime dependencies, including `rocks-dir`, install from the default LuaRocks index. Only the tests need `rocks-sysdetect` from the development index.
- Check the last release, tags and published revisions before choosing the next number. Use `v0.1.0` for the Git tag and `0.1.0-1` for its first LuaRocks revision.

## 2. Prepare the pull request

Start from a clean, up-to-date checkout.

```sh
git switch master
git pull --ff-only origin master
git switch -c release/v0.1.0
luarocks new_version rocks-fs-dev-1.rockspec 0.1.0 --tag=v0.1.0
```

Keep the development rockspec unpinned. Check the new rockspec's version, HTTPS Git URL, source tag, dependency constraints and Windows module. Review the installed API and examples in the README. Move shipped entries from `Unreleased` to a dated section in `CHANGELOG.md` and leave `Unreleased` available for the next change.

```sh
luarocks lint rocks-fs-0.1.0-1.rockspec
luarocks make rocks-fs-0.1.0-1.rockspec
lua spec/standalone.lua
luarocks install --dev rocks-sysdetect
luarocks test rocks-fs-0.1.0-1.rockspec
```

Commit the release files and push the branch. Check CI, open the release pull request against `master`, and review the diff and tests. Merge when the checks pass. Verify the merge commit contains exactly the reviewed files.

## 3. Tag and test the package

Check out the tested merge commit. Confirm the tag is unused, the tree is clean and the commit ID is correct before pushing.

```sh
git status --short
git log -1 --oneline
git tag -a v0.1.0 -m "rocks-fs 0.1.0"
git push origin v0.1.0
luarocks pack rocks-fs-0.1.0-1.rockspec
```

Tag CI builds and installs a source rock. Verify the local archive contains the matching rockspec, Lua modules and Windows C source. In a fresh environment outside the checkout, install the exact package intended for upload. Use the default registry and normal dependency checks.

```sh
luarocks install ./rocks-fs-0.1.0-1.src.rock
lua list.lua
```

Use the README's first example for `list.lua`. On Windows also check `lua -e "require('rocks.fs.win32.api')"`. Confirm the tag jobs have passed.

## 4. Publish

Use authenticated LuaRocks tooling. Keep credentials out of files under version control and out of logs. Upload the exact tested pair.

```sh
luarocks upload rocks-fs-0.1.0-1.rockspec rocks-fs-0.1.0-1.src.rock
```

When the default index updates, use another clean environment to run `luarocks install rocks-fs`, `luarocks show rocks-fs` and the README example. Verify the installed revision.

Publish a [GitHub Release](https://github.com/Deepak123bharat/rocks-fs/releases) using the existing tag. Lead with user-visible highlights, compatibility changes and install instructions. Link the changelog and [LuaRocks package](https://luarocks.org/modules/deepak123bharat/rocks-fs). Confirm both public links and remove the merged release branch.

## Corrections

If an upload is interrupted, check which artifacts are already present before resuming. For packaging-only changes, publish a new rockspec revision such as `0.1.0-2` against the same tag. For code changes, prepare a new upstream release and reset its revision to `-1`. Leave published tags in place.
