# Simplemake

A simple build tool for C.  
Allows linking system libraries and downloading single-header dependencies from the web.

## Installation
if simplemake v0.2 installed: 
```bash 
simplemake --install 
``` 
if simplemake v0.1 installed: 
```bash
simplemake --build 
./install.sh 
```
if simplemake not installed: 
```bash 
./setup.sh # Global installation (requires sudo/root + toml-c.h in includes) 
./build.sh && ./install.sh # Local installation (requires in includes) 
```

## Usage 
```bash
simplemake --init my_project
cd my_project
simplemake --run
```

## Documentation
* [Docs](doc/build.md)
* [Example](build)