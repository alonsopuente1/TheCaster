# Description

This game was made using the CastEngine. Right now there is no end goal or victory, however this will be made in the future

User-made maps can be stored in `res/maps`. Map files support the existing directives shown in the sample maps, plus explicit 3D cubes:

```text
cube x y z sizeX sizeY sizeZ textureIndex
```

The position is the cube center, sizes must be positive, and texture indices are 1-based. The `mapdim`/`mapstart` grid remains available for pathfinding and creates unit cubes at ground level; explicit cubes can be placed at any height or size.

# Build Instructions

## Windows

Simply run the following commands

```
git clone --recurse-submodules https://github.com/alonsopuente1/TheCaster.git
cd TheCaster
make -j
```

If you have already cloned the repo, you can run this in the repo

```
git submodule update --init --recursive
```

The resulting executable will be stored in the root directory of the repo

## Linux

Have the following packages installed

```
SDL2
SDL2_ttf
SDL2_mixer
SDL2_image
```

Then run the following

```
git clone https://github.com/alonsopuente1/TheCaster.git
cd TheCaster
make -j
```

The resulting executable will be stored in the root directory of the repo

# Screenshots

![screenshot of title screen](res/screenshots/titlescreen.png)
![screenshot of map select screen](res/screenshots/mapselectscreen.png)
![screenshot of gameplay](res/screenshots/gameplay1.png)
![another screenshot of gameplay](res/screenshots/gameplay2.png)
