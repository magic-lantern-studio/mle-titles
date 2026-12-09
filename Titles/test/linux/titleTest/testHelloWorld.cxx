/**
 * @file testHelloWorld.cxx
 *
 * Tests of the HelloWorld title: the helloWorld program and the rehearsal
 * player, on its Digital Workprint.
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

// The text of the label in the workprint.
static const char *TEXT = "Hello World!";

// A copy of HelloWorld.dwp in the directory, with the text of the label changed.
static std::string workprintWithText(const std::string &directory, const std::string &text)
{
    std::ifstream in(HELLOWORLD_WORKPRINT);
    std::stringstream contents;
    contents << in.rdbuf();
    std::string workprint = contents.str();
    size_t at = workprint.find(TEXT);
    if (at != std::string::npos)
        workprint.replace(at, strlen(TEXT), text);
    const std::string file = directory + "/" + text.substr(0, 4) + ".dwp";
    std::ofstream(file) << workprint;
    return file;
}

static ProgramRun show(ProgramCommand command, const std::string &directory)
{
    command.directory = directory;
    command.seconds = 6;
    command.capturePicture = true;
    return runProgram(command);
}

// The picture is not blank: it has the text on its background.
static void expectPicture(const ProgramRun &run)
{
    EXPECT_TRUE(run.windowSeen) << run.describe();
    EXPECT_TRUE(run.pictureTaken) << run.describe();
    EXPECT_GE(run.colors, 2u) << run.describe();
    EXPECT_GT(run.litPixels, 20u) << run.describe();
    EXPECT_EQ(run.output.find("DWP input error"), std::string::npos) << run.describe();
}

//
// The program and the player show the label.
//

TEST(HelloWorld, TheProgramShowsTheLabel)
{
    TemporaryDirectory directory;
    ProgramRun run = show(helloWorld({ HELLOWORLD_WORKPRINT }), directory.path());

    EXPECT_TRUE(run.timedOut) << run.describe();   // it runs until it is stopped
    EXPECT_EQ(run.width, WIDTH) << run.describe();
    EXPECT_EQ(run.height, HEIGHT) << run.describe();
    expectPicture(run);
}

TEST(HelloWorld, ThePlayerShowsTheLabel)
{
    TemporaryDirectory directory;
    ProgramRun run = show(rehearsal({ HELLOWORLD_WORKPRINT }), directory.path());

    EXPECT_TRUE(run.timedOut) << run.describe();
    expectPicture(run);
}

TEST(HelloWorld, ADifferentTextChangesThePicture)
{
    TemporaryDirectory directory;
    ProgramRun hello = show(helloWorld({ HELLOWORLD_WORKPRINT }), directory.path());
    const std::string other = workprintWithText(directory.path(), "Goodbye, World!");
    ProgramRun goodbye = show(helloWorld({ other }), directory.path());

    expectPicture(hello);
    expectPicture(goodbye);
    EXPECT_NE(hello.picture, goodbye.picture);
    // The same workprint gives the same picture.
    ProgramRun again = show(helloWorld({ HELLOWORLD_WORKPRINT }), directory.path());
    EXPECT_EQ(hello.picture, again.picture);
}

//
// The command line of the helloWorld program.
//

static ProgramRun runWith(const std::vector<std::string> &arguments)
{
    TemporaryDirectory directory;
    ProgramCommand command = helloWorld(arguments);
    command.directory = directory.path();
    command.seconds = 10;
    return runProgram(command);
}

TEST(HelloWorldCommandLine, PrintsItsUsageWithoutAWorkprint)
{
    ProgramRun run = runWith({});
    EXPECT_ENDED(run);
    EXPECT_EQ(run.status, 1) << run.describe();
    EXPECT_NE(run.output.find("Syntax:"), std::string::npos) << run.describe();
}

TEST(HelloWorldCommandLine, PrintsItsUsageWithTwoWorkprints)
{
    ProgramRun run = runWith({ HELLOWORLD_WORKPRINT, HELLOWORLD_WORKPRINT });
    EXPECT_ENDED(run);
    EXPECT_EQ(run.status, 1) << run.describe();
    EXPECT_NE(run.output.find("Syntax:"), std::string::npos) << run.describe();
}

TEST(HelloWorldCommandLine, PrintsItsUsageForAnOptionThatIsNotKnown)
{
    ProgramRun run = runWith({ "-x", HELLOWORLD_WORKPRINT });
    EXPECT_ENDED(run);
    EXPECT_EQ(run.status, 1) << run.describe();
    EXPECT_NE(run.output.find("Syntax:"), std::string::npos) << run.describe();
}

TEST(HelloWorldCommandLine, AcceptsTheVerboseOption)
{
    TemporaryDirectory directory;
    ProgramCommand command = helloWorld({ "-v", HELLOWORLD_WORKPRINT });
    command.directory = directory.path();
    command.seconds = 4;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.timedOut) << run.describe();   // it plays, as without it
    EXPECT_TRUE(run.windowSeen) << run.describe();
    EXPECT_EQ(run.output.find("Syntax:"), std::string::npos) << run.describe();
}

TEST(HelloWorldCommandLine, FailsOnAWorkprintThatDoesNotExist)
{
    TemporaryDirectory directory;
    ProgramRun run = runWith({ directory.path() + "/missing.dwp" });
    EXPECT_ENDED(run);
    EXPECT_NE(run.status, 0) << run.describe();
}

TEST(HelloWorldCommandLine, FailsOnAWorkprintWithAnError)
{
    TemporaryDirectory directory;
    const std::string bad = directory.path() + "/bad.dwp";
    std::ofstream(bad) << "( Bogus\n";
    ProgramRun run = runWith({ bad });
    EXPECT_ENDED(run);
    EXPECT_NE(run.status, 0) << run.describe();
    EXPECT_NE(run.output.find("DWP input error"), std::string::npos) << run.describe();
}

//
// Ending.
//

TEST(HelloWorldEnding, TheProgramEndsWhenTheWindowIsClosed)
{
    TemporaryDirectory directory;
    ProgramCommand command = helloWorld({ HELLOWORLD_WORKPRINT });
    command.directory = directory.path();
    command.closeWindow = true;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.closeAsked) << run.describe();
    EXPECT_ENDED(run);
    EXPECT_EQ(run.status, 0) << run.describe();
}

TEST(HelloWorldEnding, ThePlayerEndsWhenTheWindowIsClosed)
{
    TemporaryDirectory directory;
    ProgramCommand command = rehearsal({ HELLOWORLD_WORKPRINT });
    command.directory = directory.path();
    command.closeWindow = true;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.closeAsked) << run.describe();
    EXPECT_ENDED(run);
    EXPECT_EQ(run.status, 0) << run.describe();
}

TEST(HelloWorldEnding, TheProgramWaitsForEventsInsteadOfSpinning)
{
    TemporaryDirectory directory;
    ProgramCommand command = helloWorld({ HELLOWORLD_WORKPRINT });
    command.directory = directory.path();
    command.seconds = 5;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.windowSeen) << run.describe();
    EXPECT_LT(run.cpuSeconds, 2.5) << run.describe();
}
