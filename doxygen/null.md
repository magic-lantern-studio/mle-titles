# Overview

The **Null Title** is a smoke test for Magic Lantern. It exercises a minimal Digital Playprint containing a stage, a 2D set and an empty scene. It is a mastered title, run by the [runtime](https://magic-lantern-studio.github.io/mle-core-mlert/runtime/index.html) flavor of the Runtime Engine. [Choose another title](../index.html).

These pages describe the sources of its Linux build, in `Titles/null/linux/null` of [mle-titles](https://github.com/magic-lantern-studio/mle-titles). Sources that the build generates from the workprint are not included.

## Files

| File | Description |
|------|-------------|
| callback.cpp | This file implements the events and their callbacks which are specific to this title. |
| callback.h | This file contains declarations for events and their callbacks which are specific to this title. |
| main.cpp | This file implements the main entry points into the null title. |
| mlPlatformData.h | The data of the platform. |
| title.cpp | This file implements the main entry points into the null title. |

## Building and running

The project wiki describes how:

- [Null Title for the Linux platform](https://github.com/magic-lantern-studio/mle-titles/wiki/Null-Title-for-Linux-Platform)
- [Null Title for the Rehearsal Player](https://github.com/magic-lantern-studio/mle-titles/wiki/Null-Title-for-Rehearsal-Player)

## Unix manual pages

The same reference is available as section 3 manual pages: [download titles-null-man-pages.tar.gz](titles-null-man-pages.tar.gz). To read them:

~~~~{.sh}
mkdir -p titles-null-man && tar -xzf titles-null-man-pages.tar.gz -C titles-null-man
man -M "$PWD/titles-null-man" InitEnv
~~~~
