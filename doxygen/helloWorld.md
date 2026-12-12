# Overview

The **Hello World** title shows the text "Hello World!" on the 3D set of an Inventor stage. It is not mastered: its program plays the title from its Digital Workprint, as the Rehearsal Player does, with the [rehearsal](https://magic-lantern-studio.github.io/mle-core-mlert/rehearsal/index.html) flavor of the Runtime Engine. It has an actor and a role of its own, LabelWidgetActor and LabelWidgetRole. [Choose another title](../index.html).

These pages describe the sources of its Linux build, in `Titles/helloWorld/rehearsal` of [mle-titles](https://github.com/magic-lantern-studio/mle-titles). Sources that the build generates from the workprint are not included.

## Files

| File | Description |
|------|-------------|
| callback.cpp | This file implements the events for the HelloWorld title. |
| callback.h | This file defines the event callbacks for the HelloWorld title. |
| helloWorld.cpp | This file implements the HelloWorld title. |
| title.cpp | This file implements the HelloWorld title. |
| LabelWidgetActor.cpp | This file implements the LabelWidgetActor for the HelloWorld title. |
| LabelWidgetRole.cpp | This file implements the LabelWidgetRole for the HelloWorld title. |
| LabelWidgetActor.h | This file defines the LabelWidgetActor for the HelloWorld title. |
| LabelWidgetRole.h | This file defines the LabelWidgetRole for the HelloWorld title. |
| WidgetActor.h | The export macro of the library of the part. |
| WidgetRole.h | The export macro of the library of the part. |

## Building and running

The project wiki describes how:

- [Hello World for the Linux platform](https://github.com/magic-lantern-studio/mle-titles/wiki/Hello-World-for-Linux-Platform)
- [Hello World for the Rehearsal Player](https://github.com/magic-lantern-studio/mle-titles/wiki/Hello-World-for-Rehearsal-Player)

## Unix manual pages

The same reference is available as section 3 manual pages: [download titles-helloWorld-man-pages.tar.gz](titles-helloWorld-man-pages.tar.gz). To read them:

~~~~{.sh}
mkdir -p titles-helloWorld-man && tar -xzf titles-helloWorld-man-pages.tar.gz -C titles-helloWorld-man
man -M "$PWD/titles-helloWorld-man" LabelWidgetActor
~~~~
