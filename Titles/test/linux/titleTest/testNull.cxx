/**
 * @file testNull.cxx
 *
 * Tests of the Null title: played by the rehearsal player from its Digital
 * Workprint, mastered by the tools, and run from its Digital Playprint.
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

#include <filesystem>
#include <fstream>

#include <gtest/gtest.h>

#include "runProgram.h"

namespace fs = std::filesystem;

// The window of the title is that of the workprint: 640 by 480.
static const int WIDTH = 640;
static const int HEIGHT = 480;

static std::string mleRoot() { return MLE_ROOT; }

// The environment of a tool or of a title, where the part libraries are.
static ProgramCommand rehearsal(const std::vector<std::string> &arguments)
{
    ProgramCommand command;
    command.program = mleRoot() + "/bin/rehearsal/player";
    command.arguments = arguments;
    command.libraryPath = REHEARSAL_LIBRARY_PATH;
    command.settings = { "MLE_WORKPRINTS=" + mleRoot() + "/include" };
    return command;
}

static ProgramCommand runtime(const std::vector<std::string> &arguments)
{
    ProgramCommand command;
    command.program = mleRoot() + "/bin/runtime/null";
    command.arguments = arguments;
    command.libraryPath = RUNTIME_LIBRARY_PATH;
    return command;
}

static ProgramCommand tool(const std::string &name,
    const std::vector<std::string> &arguments)
{
    ProgramCommand command;
    command.program = mleRoot() + "/bin/" + name;
    command.arguments = arguments;
    command.libraryPath = mleRoot() + "/lib";
    command.settings = { "MLE_ROOT=" + mleRoot(),
        "MLE_WORKPRINTS=" + mleRoot() + "/include" };
    return command;
}

static bool hasContents(const fs::path &file)
{
    return fs::exists(file) && fs::file_size(file) > 0;
}

// What the program did when it ended by itself: it did not crash or hang.
#define EXPECT_ENDED(run) \
    EXPECT_FALSE((run).timedOut) << (run).describe(); \
    EXPECT_EQ((run).signal, 0) << (run).describe()

//
// The rehearsal Null title: the player plays null.dwp.
//

TEST(NullRehearsal, PlaysTheWorkprint)
{
    TemporaryDirectory directory;
    ProgramCommand command = rehearsal({ NULL_REHEARSAL_WORKPRINT });
    command.directory = directory.path();
    command.seconds = 5;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.timedOut) << run.describe();   // it plays until it is stopped
    EXPECT_TRUE(run.windowSeen) << run.describe();
    EXPECT_EQ(run.width, WIDTH) << run.describe();
    EXPECT_EQ(run.height, HEIGHT) << run.describe();
    EXPECT_EQ(run.output.find("DWP input error"), std::string::npos) << run.describe();
    EXPECT_EQ(run.output.find("ERROR"), std::string::npos) << run.describe();
}

TEST(NullRehearsal, EndsWhenTheWindowIsClosed)
{
    TemporaryDirectory directory;
    ProgramCommand command = rehearsal({ NULL_REHEARSAL_WORKPRINT });
    command.directory = directory.path();
    command.closeWindow = true;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.closeAsked) << run.describe();
    EXPECT_ENDED(run);
    EXPECT_EQ(run.status, 0) << run.describe();
}

//
// Mastering: the tools of the Null CMake build, in the same order.
//

// Run the tools on the workprint in the directory, as the build does. It is
// the commands that are the same as those of Titles/null/linux/null/CMakeLists.txt.
static std::vector<ProgramCommand> masteringCommands(const std::string &workprint,
    const std::string &directory)
{
    std::vector<ProgramCommand> commands = {
        tool("gengroup", { "-l", "-d", "gen", "linux", workprint, "actorid.h", "groupid.h" }),
        tool("genscene", { "-l", "-d", "gen", "linux", workprint, "sceneid.h" }),
        tool("genmedia", { "-l", "-d", "gen", "linux", workprint, "null.BOM" }),
        tool("gentables", { "-d", "gen", "linux", workprint }),
        tool("genppscript", { "-d", "gen", "linux", workprint, "null.dpp", "null.py", "mlchunk" }),
        tool("gendpp", { "-l", "-s", "gen", "-d", "gen", "linux", workprint, "gen/null.py" }),
    };
    for (ProgramCommand &command : commands)
        command.directory = directory;
    return commands;
}

TEST(NullMastering, MakesTheTitleFilesFromTheWorkprint)
{
    TemporaryDirectory directory;
    fs::create_directory(fs::path(directory.path()) / "gen");
    for (const ProgramCommand &command :
         masteringCommands(NULL_RUNTIME_WORKPRINT, directory.path()))
    {
        ProgramRun run = runProgram(command);
        EXPECT_ENDED(run);
        EXPECT_EQ(run.status, 0) << command.program << "\n" << run.describe();
    }

    const fs::path gen = fs::path(directory.path()) / "gen";
    for (const char *file : { "actorid.h", "groupid.h", "sceneid.h", "null.BOM",
        "mltables.cxx", "mlchunk.cxx", "mlchunk.h", "null.py", "null.dpp" })
        EXPECT_TRUE(hasContents(gen / file)) << file;
}

TEST(NullMastering, ToolsFailOnAWorkprintThatDoesNotExist)
{
    TemporaryDirectory directory;
    fs::create_directory(fs::path(directory.path()) / "gen");
    for (const ProgramCommand &command :
         masteringCommands(directory.path() + "/missing.dwp", directory.path()))
    {
        // gendpp reads the script, not the workprint.
        if (command.program.find("gendpp") != std::string::npos)
            continue;
        ProgramRun run = runProgram(command);
        EXPECT_ENDED(run);
        EXPECT_NE(run.status, 0) << command.program << "\n" << run.describe();
    }
}

TEST(NullMastering, ToolsFailOnAWorkprintWithAnError)
{
    TemporaryDirectory directory;
    const std::string bad = directory.path() + "/bad.dwp";
    std::ofstream(bad) << "( Bogus\n";
    fs::create_directory(fs::path(directory.path()) / "gen");
    for (const ProgramCommand &command : masteringCommands(bad, directory.path()))
    {
        if (command.program.find("gendpp") != std::string::npos)
            continue;
        ProgramRun run = runProgram(command);
        EXPECT_ENDED(run);
        EXPECT_NE(run.status, 0) << command.program << "\n" << run.describe();
        EXPECT_NE(run.output.find("DWP input error"), std::string::npos) << run.describe();
    }
}

//
// The runtime Null title: the program plays its Digital Playprint.
//

TEST(NullRuntime, ShowsItsWindowAndStaysUp)
{
    TemporaryDirectory directory;
    ProgramCommand command = runtime({ NULL_PLAYPRINT });
    command.directory = directory.path();
    command.seconds = 5;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.timedOut) << run.describe();
    EXPECT_TRUE(run.windowSeen) << run.describe();
    EXPECT_EQ(run.width, WIDTH) << run.describe();
    EXPECT_EQ(run.height, HEIGHT) << run.describe();
}

TEST(NullRuntime, EndsWhenTheWindowIsClosed)
{
    TemporaryDirectory directory;
    ProgramCommand command = runtime({ NULL_PLAYPRINT });
    command.directory = directory.path();
    command.closeWindow = true;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.closeAsked) << run.describe();
    EXPECT_ENDED(run);
    EXPECT_EQ(run.status, 0) << run.describe();
}

TEST(NullRuntime, WaitsForEventsInsteadOfSpinning)
{
    TemporaryDirectory directory;
    ProgramCommand command = runtime({ NULL_PLAYPRINT });
    command.directory = directory.path();
    command.seconds = 5;
    ProgramRun run = runProgram(command);

    // A title with nothing to do uses a small part of the processor.
    EXPECT_TRUE(run.windowSeen) << run.describe();
    EXPECT_LT(run.cpuSeconds, 2.5) << run.describe();
}

TEST(NullRuntime, PrintsItsUsageWithoutAPlayprint)
{
    TemporaryDirectory directory;
    ProgramCommand command = runtime({});
    command.directory = directory.path();
    ProgramRun run = runProgram(command);

    EXPECT_ENDED(run);
    EXPECT_NE(run.status, 0) << run.describe();
    EXPECT_NE(run.output.find("Syntax:"), std::string::npos) << run.describe();
}

TEST(NullRuntime, PrintsItsUsageWithTwoPlayprints)
{
    TemporaryDirectory directory;
    ProgramCommand command = runtime({ NULL_PLAYPRINT, NULL_PLAYPRINT });
    command.directory = directory.path();
    ProgramRun run = runProgram(command);

    EXPECT_ENDED(run);
    EXPECT_NE(run.status, 0) << run.describe();
    EXPECT_NE(run.output.find("Syntax:"), std::string::npos) << run.describe();
}

TEST(NullRuntime, FailsOnAPlayprintThatDoesNotExist)
{
    TemporaryDirectory directory;
    ProgramCommand command = runtime({ directory.path() + "/missing.dpp" });
    command.directory = directory.path();
    ProgramRun run = runProgram(command);

    EXPECT_ENDED(run);
    EXPECT_NE(run.status, 0) << run.describe();
}

TEST(NullRuntime, FailsOnAFileThatIsNotAPlayprint)
{
    TemporaryDirectory directory;
    const std::string text = directory.path() + "/text.dpp";
    std::ofstream(text) << "This is not a Digital Playprint.\n";
    ProgramCommand command = runtime({ text });
    command.directory = directory.path();
    ProgramRun run = runProgram(command);

    EXPECT_ENDED(run);
    EXPECT_NE(run.status, 0) << run.describe();
}
