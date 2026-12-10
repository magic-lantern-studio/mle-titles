/**
 * @file testHelloCube.cxx
 *
 * Tests of the HelloCube title: the rehearsal player on its Digital Workprint.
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

#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>

#include <gtest/gtest.h>

#include "commands.h"

namespace fs = std::filesystem;

static std::string read(const std::string &file)
{
    std::ifstream in(file);
    std::stringstream contents;
    contents << in.rdbuf();
    return contents.str();
}

// A copy of HelloCube.dwp in the directory with the text replaced.
static std::string workprintWith(const std::string &directory, const std::string &name,
    const std::string &from, const std::string &to)
{
    std::string workprint = read(HELLOCUBE_WORKPRINT);
    size_t at = workprint.find(from);
    if (at != std::string::npos)
        workprint.replace(at, from.size(), to);
    const std::string file = directory + "/" + name + ".dwp";
    std::ofstream(file) << workprint;
    return file;
}

static ProgramRun show(const std::string &workprint, const std::string &directory)
{
    ProgramCommand command = rehearsal({ workprint });
    command.directory = directory;
    command.seconds = 6;
    command.capturePicture = true;
    return runProgram(command);
}

// The pixels of the picture whose main color is that of the mask (0xff0000 for
// red, 0xff00 for green).
static unsigned pixelsOf(const ProgramRun &run, unsigned mask)
{
    unsigned count = 0;
    for (size_t i = 0; i + 4 <= run.picture.size(); i += 4)
    {
        unsigned pixel;
        memcpy(&pixel, run.picture.data() + i, 4);
        const int red = (pixel >> 16) & 0xff, green = (pixel >> 8) & 0xff, blue = pixel & 0xff;
        const bool isRed = red > green + 60 && red > blue + 60;
        const bool isGreen = green > red + 60 && green > blue + 60;
        if ((mask == 0xff0000 && isRed) || (mask == 0xff00 && isGreen))
            count++;
    }
    return count;
}

TEST(HelloCube, ThePlayerShowsTheCube)
{
    TemporaryDirectory directory;
    ProgramRun run = show(HELLOCUBE_WORKPRINT, directory.path());

    EXPECT_TRUE(run.timedOut) << run.describe();   // it plays until it is stopped
    EXPECT_TRUE(run.windowSeen) << run.describe();
    EXPECT_EQ(run.width, WIDTH) << run.describe();
    EXPECT_EQ(run.height, HEIGHT) << run.describe();
    EXPECT_TRUE(run.pictureTaken) << run.describe();
    EXPECT_EQ(run.output.find("DWP input error"), std::string::npos) << run.describe();
    EXPECT_EQ(run.output.find("ERROR"), std::string::npos) << run.describe();
    // The cube is green, and does not fill the window.
    EXPECT_GT(pixelsOf(run, 0xff00), 1000u) << run.describe();
    EXPECT_EQ(pixelsOf(run, 0xff0000), 0u) << run.describe();
    EXPECT_LT(pixelsOf(run, 0xff00), (unsigned)(WIDTH * HEIGHT / 2));
}

TEST(HelloCube, ABiggerCubeShowsMorePixels)
{
    TemporaryDirectory directory;
    ProgramRun small = show(HELLOCUBE_WORKPRINT, directory.path());
    ProgramRun big = show(workprintWith(directory.path(), "big",
        "[ 1.0, 1.0, 1.0 ]", "[ 2.0, 2.0, 2.0 ]"), directory.path());

    EXPECT_GT(pixelsOf(big, 0xff00), pixelsOf(small, 0xff00)) << big.describe();
    EXPECT_NE(small.picture, big.picture);
}

TEST(HelloCube, TheColorOfTheWorkprintIsTheColorOfTheCube)
{
    TemporaryDirectory directory;
    const std::string red = workprintWith(directory.path(), "red",
        "( PropertyDef geometry FloatArray )",
        "( PropertyDef geometry FloatArray )\n  ( PropertyDef color FloatArray )");
    // The color property is set on the actor.
    std::string workprint = read(red);
    size_t at = workprint.find("( RoleBinding CubeRole 3dSet )");
    ASSERT_NE(at, std::string::npos);
    workprint.insert(at, "( Property color FloatArray [ 1.0, 0.0, 0.0 ] )\n      ");
    std::ofstream(red) << workprint;
    ProgramRun run = show(red, directory.path());

    EXPECT_EQ(run.output.find("DWP input error"), std::string::npos) << run.describe();
    EXPECT_GT(pixelsOf(run, 0xff0000), 1000u) << run.describe();
    EXPECT_EQ(pixelsOf(run, 0xff00), 0u) << run.describe();
}

TEST(HelloCube, ThePlayerEndsWhenTheWindowIsClosed)
{
    TemporaryDirectory directory;
    ProgramCommand command = rehearsal({ HELLOCUBE_WORKPRINT });
    command.directory = directory.path();
    command.closeWindow = true;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.closeAsked) << run.describe();
    EXPECT_ENDED(run);
    EXPECT_EQ(run.status, 0) << run.describe();
}

TEST(HelloCube, ThePlayerWaitsForEventsInsteadOfSpinning)
{
    TemporaryDirectory directory;
    ProgramCommand command = rehearsal({ HELLOCUBE_WORKPRINT });
    command.directory = directory.path();
    command.seconds = 5;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.windowSeen) << run.describe();
    EXPECT_LT(run.cpuSeconds, 2.5) << run.describe();
}

TEST(HelloCube, ThePlayerFailsOnAWorkprintThatNamesAStageThatDoesNotExist)
{
    TemporaryDirectory directory;
    const std::string file = workprintWith(directory.path(), "nostage",
        "CubeStage", "NoSuchStage");
    ProgramCommand command = rehearsal({ file });
    command.directory = directory.path();
    command.seconds = 15;
    ProgramRun run = runProgram(command);

    EXPECT_ENDED(run);
    EXPECT_NE(run.status, 0) << run.describe();
}

//
// The helloCube program, which plays the title as the player does.
//

TEST(HelloCubeProgram, TheProgramShowsTheCube)
{
    TemporaryDirectory directory;
    ProgramCommand command = helloCube({ HELLOCUBE_WORKPRINT });
    command.directory = directory.path();
    command.seconds = 6;
    command.capturePicture = true;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.timedOut) << run.describe();   // it plays until it is stopped
    EXPECT_TRUE(run.windowSeen) << run.describe();
    EXPECT_EQ(run.width, WIDTH) << run.describe();
    EXPECT_EQ(run.height, HEIGHT) << run.describe();
    EXPECT_TRUE(run.pictureTaken) << run.describe();
    EXPECT_GT(pixelsOf(run, 0xff00), 1000u) << run.describe();
    EXPECT_EQ(pixelsOf(run, 0xff0000), 0u) << run.describe();
}

static ProgramRun runHelloCubeWith(const std::vector<std::string> &arguments)
{
    TemporaryDirectory directory;
    ProgramCommand command = helloCube(arguments);
    command.directory = directory.path();
    command.seconds = 10;
    return runProgram(command);
}

TEST(HelloCubeProgram, FailsOnAWorkprintThatDoesNotExist)
{
    TemporaryDirectory directory;
    ProgramRun run = runHelloCubeWith({ directory.path() + "/missing.dwp" });
    EXPECT_ENDED(run);
    EXPECT_NE(run.status, 0) << run.describe();
}

TEST(HelloCubeProgram, FailsOnAWorkprintWithAnError)
{
    TemporaryDirectory directory;
    const std::string bad = directory.path() + "/bad.dwp";
    std::ofstream(bad) << "( Bogus\n";
    ProgramRun run = runHelloCubeWith({ bad });
    EXPECT_ENDED(run);
    EXPECT_NE(run.status, 0) << run.describe();
    EXPECT_NE(run.output.find("DWP input error"), std::string::npos) << run.describe();
}

TEST(HelloCubeProgram, TheProgramEndsWhenTheWindowIsClosed)
{
    TemporaryDirectory directory;
    ProgramCommand command = helloCube({ HELLOCUBE_WORKPRINT });
    command.directory = directory.path();
    command.closeWindow = true;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.closeAsked) << run.describe();
    EXPECT_ENDED(run);
    EXPECT_EQ(run.status, 0) << run.describe();
}
