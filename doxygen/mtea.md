# Overview

The **Moving Teapot** title (mtea) shows a teapot that spins on the 3D set of an Inventor stage. It is mastered from a Digital Workprint and run by the [runtime](https://magic-lantern-studio.github.io/mle-core-mlert/runtime/index.html) flavor of the Runtime Engine. Its actor, SpinnerActor, is also built for the Rehearsal Player. [Choose another title](../index.html).

These pages describe the sources of its Linux build, in `Titles/mtea` of [mle-titles](https://github.com/magic-lantern-studio/mle-titles). Sources that the build generates from the workprint are not included.

## Files

| File | Description |
|------|-------------|
| callback.cpp | This file implements the events and their callbacks which are specific to this title. |
| callback.h | This file contains declarations for events and their callbacks which are specific to this title. |
| main.cpp | This file implements the main entry points into the mtea title. |
| title.cpp | This file implements the main entry points into the mtea title. |
| SpinnerActor.h | Header included by spinnera.h. |
| spinnera.cxx | This file implements the SpinnerActor class for the mtea title. |
| spinnera.h | This file declares the SpinnerActor class for the mtea title. |

## Building and running

The project wiki describes how:

- [Moving Teapot for the Linux platform](https://github.com/magic-lantern-studio/mle-titles/wiki/Moving-Teapot-Title-for-Linux-Platform)
- [Moving Teapot for the Rehearsal Player](https://github.com/magic-lantern-studio/mle-titles/wiki/Moving-Teapot-Title-for-Rehearsal-Player)

## Unix manual pages

The same reference is available as section 3 manual pages: [download titles-mtea-man-pages.tar.gz](titles-mtea-man-pages.tar.gz). To read them:

~~~~{.sh}
mkdir -p titles-mtea-man && tar -xzf titles-mtea-man-pages.tar.gz -C titles-mtea-man
man -M "$PWD/titles-mtea-man" SpinnerActor
~~~~
