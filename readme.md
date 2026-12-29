# Simplemake

A simple build tool for C.  
Allows linking system libraries and downloading single-header dependencies from the web.

## Installation
if simplemake installed: 
```bash 
simplemake --install # or simplemake --install --root
``` 
if simplemake not installed: 
```bash  
./build.sh && ./install.sh
```
For arch based systems: 
```bash
makepkg -si 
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