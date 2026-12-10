/**
 * @file commands.h
 *
 * The commands that the tests of the titles run.
 */

// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2003-2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this source code, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

#ifndef __COMMANDS_H_
#define __COMMANDS_H_

#include "runProgram.h"

// The window of a title is that of its workprint: 640 by 480.
static const int WIDTH = 640;
static const int HEIGHT = 480;

static inline std::string mleRoot() { return MLE_ROOT; }

// The rehearsal player, which plays a Digital Workprint.
static inline ProgramCommand rehearsal(const std::vector<std::string> &arguments)
{
    ProgramCommand command;
    command.program = mleRoot() + "/bin/rehearsal/player";
    command.arguments = arguments;
    command.libraryPath = REHEARSAL_LIBRARY_PATH;
    command.settings = { "MLE_WORKPRINTS=" + mleRoot() + "/include" };
    return command;
}

// The helloWorld program, which also plays a Digital Workprint.
static inline ProgramCommand helloWorld(const std::vector<std::string> &arguments)
{
    ProgramCommand command = rehearsal(arguments);
    command.program = mleRoot() + "/bin/rehearsal/helloWorld";
    return command;
}

static inline ProgramCommand helloCube(const std::vector<std::string> &arguments)
{
    ProgramCommand command = rehearsal(arguments);
    command.program = mleRoot() + "/bin/rehearsal/helloCube";
    return command;
}

// What the program did when it ended by itself: it did not crash or hang.
#define EXPECT_ENDED(run) \
    EXPECT_FALSE((run).timedOut) << (run).describe(); \
    EXPECT_EQ((run).signal, 0) << (run).describe()

#endif /* __COMMANDS_H_ */
