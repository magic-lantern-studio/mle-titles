# Overview

The **Test Title** is a small title with content, made for the tests of mle-titles. Its workprint has a stage, a set and a group of three actors, two of which have a role on the set. The actors, roles and set record what they do, so it shows the loading of actors, their properties and roles, the attaching of the roles to the set, and the scheduler. It is run by the [runtime](https://magic-lantern-studio.github.io/mle-core-mlert/runtime/index.html) flavor of the Runtime Engine. [Choose another title](../index.html).

These pages describe the sources of its Linux build, in `Titles/test/linux/testTitle` of [mle-titles](https://github.com/magic-lantern-studio/mle-titles). Sources that the build generates from the workprint are not included.

## Files

| File | Description |
|------|-------------|
| TestTitle.h | The actor, role and set of the test title: they record what the title does to the file named by TITLE_TEST_RECORD, and the first actor ends the title after TITLE_TEST_FRAMES frames (one if it is not set). |
| TestTitleActor.cpp | The actor of the test title. |
| TestTitleRole.cpp | The role of the test title. |
| TestTitleSet.cpp | The set of the test title. |
| callback.cpp | This file implements the events and their callbacks which are specific to this title. |
| callback.h | This file contains declarations for events and their callbacks which are specific to this title. |
| main.cpp | This file implements the main entry points into the test title. |
| title.cpp | This file implements the main entry points into the test title. |

## Building and running

The project wiki describes how:

- [Test Title for the Linux platform](https://github.com/magic-lantern-studio/mle-titles/wiki/Test-Title-for-Linux-Platform)

## Unix manual pages

The same reference is available as section 3 manual pages: [download titles-testTitle-man-pages.tar.gz](titles-testTitle-man-pages.tar.gz). To read them:

~~~~{.sh}
mkdir -p titles-testTitle-man && tar -xzf titles-testTitle-man-pages.tar.gz -C titles-testTitle-man
man -M "$PWD/titles-testTitle-man" TestTitleActor
~~~~
