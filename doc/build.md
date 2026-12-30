# Usage

## Project Structure

| Path | Description |
| :--- | :--- |
| `build` | Build manifest |
| `.build/` | Build output directory |
| `src/` | Default directory for source files |
| `inc/` | Default directory for header files |
| `hooks/`| Hooks directory |

## `build`

`build` is the build manifest; see an example [here](../build).

### `[project]` Section

Required section in every manifest.

| Field | Description |
| :--- | :--- |
| `name` | Project name |
| `compiler` | Compiler to use |
| `flags` | Compiler flags |
| `sources` | Path(s) to source files (supports Unix path wildcards) |
| `includes` | Path(s) to header directories (supports Unix path wildcards) |
| `type` | Project type bin(default)/share/static |
| `standard` | Project C/C++ standard |

### `[dependencies]` Section

Optional section.

| Field | Description |
| :--- | :--- |
| `lib_dirs` | Paths to directories containing libraries |
| `libs` | List of libraries to link |
| `web_headers` | URLs to header files downloaded from the web |
| `git_dependencies` | URLs to Git repositories with libraries |

### `[profile.debug]` & `[profile.release]` Sections
Optional sections that configure the `debug` and `release` build profiles.

| Field | Description |
| :--- | :--- |
| `flags` | Completely overrides `flags` from `[project]` |
| `defines` | Preprocessor macros defined when building in this mode (supports value assignment, e.g., `KEY=VALUE`) |


#### More about `web_headers`

Files are saved under the same filename they have on the server.  
You must use that exact filename when including them in your code.

### Hooks
Hooks allow you to run custom code before or after specific events in the build system.
Hooks are located in the `hooks/` directory.

Hooks:
| Field | Description |
| :--- | :--- |
| `build.c` | Runs before the build |
| `postbuild.c` | Runs after the build |
| `pretest.c` | Runs before tests |
| `posttest.c` | Runs after tests, if they succeed |
| `install.c` | Runs when the `--install` flag is passed, overriding the default build system logic |
| `installroot.c` | Runs as root, when the `--install --root` flag is passed, overriding the default build system 
logic |
| `run.c` | Runs when the `--run` flag is passed, overriding the default build system logic | 

## Workspace
 
Workspaces allow you to conveniently organize projects consisting of multiple binaries. 
The workspace configuration file, `workspace`, is located in the root directory of the workspace. 
 
Its single `projects` array contains paths to the project roots. 
Projects are built strictly in the order they are listed in `projects`. 
Workspaces have their own hooks in addition to the hooks of the projects within them. 
  
Example 
```
[workspace]
projects=[
	"src/lib",
	"src/core",
	"src/cli"
]
```
