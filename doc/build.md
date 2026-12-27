# Usage

## Project Structure

| Path | Description |
| :--- | :--- |
| `build` | Build manifest |
| `.build/` | Build output directory |
| `src/` | Default directory for source files |
| `inc/` | Default directory for header files |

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

### `[dependencies]` Section

Optional section.

| Field | Description |
| :--- | :--- |
| `lib_dirs` | Paths to directories containing libraries |
| `libs` | List of libraries to link |
| `web_headers` | URLs to header files downloaded from the web |

#### More about `web_headers`

Files are saved under the same filename they have on the server.  
You must use that exact filename when including them in your code.

### `build.c`

The code in `build.c` is compiled via `gcc` without any external libraries and runs BEFORE the main project build.
