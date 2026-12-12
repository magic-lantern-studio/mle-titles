# Overview

The **HelloCube** title is an application that displays a green cube. It does not use the default stage and set of the SDK (MleIvStage, Mle3dSet): it has its own, and its role is built on the Mle3dRole of the SDK. It is an example of how to write an application from scratch for an Open Inventor platform, reading the title from a Digital Workprint with the [rehearsal](https://magic-lantern-studio.github.io/mle-core-mlert/rehearsal/index.html) flavor of the Runtime Engine. [Choose another title](../index.html).

These pages describe the sources of its Linux build, in `Titles/helloCube/rehearsal` of [mle-titles](https://github.com/magic-lantern-studio/mle-titles). Sources that the build generates from the workprint are not included.

## Files

| File | Description |
|------|-------------|
| callback.cpp | This file implements the events for the HelloCube title. |
| callback.h | This file defines the event callbacks for the HelloCube title. |
| helloCube.cpp | This file implements the HelloCube title. |
| title.cpp | This file implements the HelloCube title. |
| CubeActor.h | This file defines the CubeActor for the HelloCube title. |
| CubeRole.h | This file defines the CubeRole for the HelloCube title. |
| CubeSet.h | This file defines the CubeSet for the HelloCube title. |
| CubeStage.h | This file defines the Inventor Stage for the HelloCube title. |
| ShapeActor.h | The export macro of the library of the part. |
| ShapeRole.h | The export macro of the library of the part. |
| ShapeSet.h | The export macro of the library of the part. |
| CubeActor.cpp | This file implements the CubeActor for the HelloCube title. |
| CubeRole.cpp | This file defines the CubeRole for the HelloCube title. |
| CubeSet.cpp | This file implements the CubeSet for the HelloCube title. |
| CubeStage.cpp | This file implements the Inventor Stage for the HelloCube title. |

## Building and running

The project wiki describes how:

- [Hello Cube for the Linux platform](https://github.com/magic-lantern-studio/mle-titles/wiki/Hello-Cube-for-Linux-Platform)

## Unix manual pages

The same reference is available as section 3 manual pages: [download titles-helloCube-man-pages.tar.gz](titles-helloCube-man-pages.tar.gz). To read them:

~~~~{.sh}
mkdir -p titles-helloCube-man && tar -xzf titles-helloCube-man-pages.tar.gz -C titles-helloCube-man
man -M "$PWD/titles-helloCube-man" CubeActor
~~~~
