/**
 * @file runProgram.h
 *
 * Run a program of a title, or a tool, as a user does.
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

#ifndef __RUNPROGRAM_H_
#define __RUNPROGRAM_H_

#include <string>
#include <vector>

struct ProgramRun
{
    bool timedOut;          // the program was still running when the time was over
    int status;             // the exit status, or -1 if a signal ended it
    int signal;             // the signal, or 0
    std::string output;     // stdout and stderr
    double cpuSeconds;      // the processor time of the program
    bool windowSeen;        // a window of the stage was shown
    int width, height;      // its size, when it was last seen
    bool closeAsked;        // the window was asked to close
    double closeSeconds;    // from then until the program ended, or -1
    bool pictureTaken;      // the window was captured (see capturePicture)
    std::string picture;    // its pixels, 4 bytes each
    unsigned colors;        // the number of different colors in it
    unsigned litPixels;     // the pixels that are not of the color most of it has
    std::string describe() const;
};

struct ProgramCommand
{
    std::string program;
    std::vector<std::string> arguments;
    // The directories of the shared libraries, after those of the test.
    std::string libraryPath;
    // Settings of the environment, NAME=value.
    std::vector<std::string> settings;
    // The directory to run in; it must exist.
    std::string directory;
    // The time limit: the program is killed after it.
    int seconds = 20;
    // Close the window, as a window manager does, once it is shown.
    bool closeWindow = false;
    // Capture the picture of the window once the title has had time to draw it.
    bool capturePicture = false;
};

// A new, empty directory that is removed with the object.
class TemporaryDirectory
{
  public:
    TemporaryDirectory();
    ~TemporaryDirectory();
    const std::string &path() const { return m_path; }
  private:
    std::string m_path;
};

// Run the program in the directory, under the X server of DISPLAY.
ProgramRun runProgram(const ProgramCommand &command);

#endif /* __RUNPROGRAM_H_ */
