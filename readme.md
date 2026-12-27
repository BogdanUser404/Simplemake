# Simplemake

A simple build tool for C.  
Allows linking system libraries and downloading single-header dependencies from the web.

## Installation

```bash
./setup.sh # Global installation (requires sudo/root + toml-c.h in includes)
./build.sh && ./install.sh # Local installation (requires in includes)
```

## Usage 
```bash
simplemake --init my_project
cd my_project
simplemake --build
```

## Documentation
* [Docs](doc/build.md)
* [Example](build)