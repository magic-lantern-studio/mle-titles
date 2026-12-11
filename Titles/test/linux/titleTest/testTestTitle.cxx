/**
 * @file testTestTitle.cxx
 *
 * Tests of the runtime test title, which has actors, roles and a set: the
 * mastering of its workprint, and what the title does when it is run.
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
#include <sstream>

#include <gtest/gtest.h>

#include "commands.h"

namespace fs = std::filesystem;

static std::string read(const fs::path &file)
{
    std::ifstream in(file);
    std::stringstream contents;
    contents << in.rdbuf();
    return contents.str();
}

// How many lines of the record are the line.
static int lines(const std::string &record, const std::string &line)
{
    int count = 0;
    std::istringstream in(record);
    for (std::string text; std::getline(in, text); )
        count += text == line;
    return count;
}

static ProgramCommand testTitle(const fs::path &directory,
    const std::vector<std::string> &arguments, const std::string &frames)
{
    ProgramCommand command;
    command.program = mleRoot() + "/bin/runtime/testTitle";
    command.arguments = arguments;
    command.libraryPath = RUNTIME_LIBRARY_PATH;
    command.directory = directory.string();
    command.settings = { "TITLE_TEST_RECORD=" + (directory / "record").string(),
        "TITLE_TEST_FRAMES=" + frames };
    return command;
}

//
// Mastering.
//

TEST(TestTitleMastering, MakesTheTablesAndThePlayprintOfTheWorkprint)
{
    TemporaryDirectory directory;
    const fs::path gen = fs::path(directory.path()) / "gen";
    fs::create_directory(gen);
    const std::string workprint = TESTTITLE_WORKPRINT;
    const std::vector<std::vector<std::string>> tools = {
        { "gengroup", "-l", "-d", "gen", "linux", workprint, "actorid.h", "groupid.h" },
        { "genscene", "-l", "-d", "gen", "linux", workprint, "sceneid.h" },
        { "genmedia", "-l", "-d", "gen", "linux", workprint, "testTitle.BOM" },
        { "gentables", "-d", "gen", "linux", workprint },
        { "genppscript", "-d", "gen", "linux", workprint, "testTitle.dpp", "testTitle.py", "mlchunk" },
        { "gendpp", "-l", "-s", "gen", "-d", "gen", "linux", workprint, "gen/testTitle.py" },
    };
    for (const std::vector<std::string> &tool : tools)
    {
        ProgramCommand command;
        command.program = mleRoot() + "/bin/" + tool[0];
        command.arguments.assign(tool.begin() + 1, tool.end());
        command.libraryPath = mleRoot() + "/lib";
        command.settings = { "MLE_ROOT=" + mleRoot(), "MLE_WORKPRINTS=" + mleRoot() + "/include" };
        command.directory = directory.path();
        ProgramRun run = runProgram(command);
        EXPECT_FALSE(run.timedOut) << run.describe();
        EXPECT_EQ(run.status, 0) << tool[0] << "\n" << run.describe();
    }

    // The tables have the classes of the workprint, and the ids its actors.
    const std::string tables = read(gen / "mltables.cxx");
    for (const char *name : { "_mlCreateTestTitleActor", "_mlCreateTestTitleRole", "_mlCreateTestTitleSet" })
        EXPECT_NE(tables.find(name), std::string::npos) << name;
    const std::string actors = read(gen / "actorid.h");
    for (const char *name : { "first", "second", "third" })
        EXPECT_NE(actors.find(name), std::string::npos) << name << "\n" << actors;
    EXPECT_GT(fs::file_size(gen / "testTitle.dpp"), 0u);
}

//
// Running.
//

TEST(TestTitle, InitializesItsActorsAndAttachesTheirRoles)
{
    TemporaryDirectory directory;
    ProgramRun run = runProgram(testTitle(directory.path(), { TESTTITLE_PLAYPRINT }, "1"));
    const std::string record = read(fs::path(directory.path()) / "record");

    EXPECT_FALSE(run.timedOut) << run.describe() << record;
    EXPECT_EQ(run.status, 0) << run.describe() << record;
    for (const char *line : { "init 1", "init 2", "init 3", "attach 1", "attach 2" })
        EXPECT_EQ(lines(record, line), 1) << line << "\n" << record;
    // The third actor has no role.
    EXPECT_EQ(lines(record, "attach 3"), 0) << record;
    // The actors are initialized before they are played.
    EXPECT_LT(record.find("init 3"), record.find("frame 1"));
}

TEST(TestTitle, EndsAfterTheFramesThatTheLeaderPlays)
{
    TemporaryDirectory directory;
    ProgramRun run = runProgram(testTitle(directory.path(), { TESTTITLE_PLAYPRINT }, "5"));
    const std::string record = read(fs::path(directory.path()) / "record");

    EXPECT_FALSE(run.timedOut) << run.describe() << record;
    EXPECT_EQ(run.status, 0) << run.describe() << record;
    // Every actor and every role is played once in each frame.
    for (int id : { 1, 2, 3 })
        for (int frame = 1; frame <= 5; frame++)
            EXPECT_EQ(lines(record, "frame " + std::to_string(id) + " " + std::to_string(frame)), 1)
                << id << " " << frame << "\n" << record;
    for (int id : { 1, 2 })
        for (int frame = 1; frame <= 5; frame++)
            EXPECT_EQ(lines(record, "role " + std::to_string(id) + " " + std::to_string(frame)), 1)
                << id << " " << frame << "\n" << record;
    EXPECT_EQ(lines(record, "frame 1 6"), 0) << record;
    EXPECT_EQ(record.find("role 3"), std::string::npos) << record;
}

TEST(TestTitle, ShowsItsStageAndEndsWhenTheWindowIsClosed)
{
    TemporaryDirectory directory;
    ProgramCommand command = testTitle(directory.path(), { TESTTITLE_PLAYPRINT }, "2000000000");
    command.closeWindow = true;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.windowSeen) << run.describe();
    EXPECT_EQ(run.width, WIDTH) << run.describe();
    EXPECT_EQ(run.height, HEIGHT) << run.describe();
    EXPECT_TRUE(run.closeAsked) << run.describe();
    EXPECT_FALSE(run.timedOut) << run.describe();
    EXPECT_EQ(run.signal, 0) << run.describe();
    EXPECT_EQ(run.status, 0) << run.describe();
}

TEST(TestTitle, PlaysFramesAtTheRateOfTheLoop)
{
    TemporaryDirectory directory;
    ProgramCommand command = testTitle(directory.path(), { TESTTITLE_PLAYPRINT }, "2000000000");
    command.seconds = 4;
    ProgramRun run = runProgram(command);
    const std::string record = read(fs::path(directory.path()) / "record");

    // The loop waits for no more than a frame (16 ms): it plays at most about
    // 60 frames in a second, and uses little of the processor.
    EXPECT_TRUE(run.timedOut) << run.describe();
    EXPECT_GT(lines(record, "frame 1 20"), 0) << "too few frames";
    EXPECT_EQ(lines(record, "frame 1 1000"), 0) << "too many frames";
    EXPECT_LT(run.cpuSeconds, 3.0) << run.describe();
}

// Coin keeps a timer of Xt for the sensors of its delay queue (as the redraw
// of a scene graph that changes in each frame): the loop must run it without
// waiting for an X event, which does not come when nothing happens on the
// display, so that the frames go on.
TEST(TestTitle, PlaysFramesWhileCoinHasSensorsToRun)
{
    TemporaryDirectory directory;
    ProgramCommand command = testTitle(directory.path(), { TESTTITLE_PLAYPRINT }, "60");
    command.settings.push_back("TITLE_TEST_SENSOR=1");
    command.seconds = 10;
    ProgramRun run = runProgram(command);
    const std::string record = read(fs::path(directory.path()) / "record");

    EXPECT_FALSE(run.timedOut) << run.describe() << "frames: " << lines(record, "frame 1 60");
    EXPECT_EQ(run.status, 0) << run.describe();
    EXPECT_EQ(lines(record, "frame 1 60"), 1) << "the last frame was not played";
}

// The sensors of the delay queue (as the redraw of the stage) are run in each
// frame, not only when the timer of the queue of Coin (1/12 second) is due.
TEST(TestTitle, RunsTheSensorsOfCoinInEachFrame)
{
    TemporaryDirectory directory;
    ProgramCommand command = testTitle(directory.path(), { TESTTITLE_PLAYPRINT }, "120");
    command.settings.push_back("TITLE_TEST_SENSOR=1");
    command.seconds = 15;
    ProgramRun run = runProgram(command);
    const std::string record = read(fs::path(directory.path()) / "record");

    EXPECT_FALSE(run.timedOut) << run.describe();
    EXPECT_EQ(lines(record, "frame 1 120"), 1) << "the last frame was not played";
    // The sensor that is scheduled in the last frame may not be run.
    EXPECT_GE(lines(record, "sensor 1"), 110) << "sensor runs: " << lines(record, "sensor 1");
}

// An event of the window (here, the close of the window manager) is handled
// at once, while the title plays frames and runs the sensors of Coin.
TEST(TestTitle, HandlesAnEventAtOnceWhilePlayingFrames)
{
    TemporaryDirectory directory;
    ProgramCommand command = testTitle(directory.path(), { TESTTITLE_PLAYPRINT }, "2000000000");
    command.settings.push_back("TITLE_TEST_SENSOR=1");
    command.closeWindow = true;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.closeAsked) << run.describe();
    EXPECT_EQ(run.status, 0) << run.describe();
    EXPECT_GE(run.closeSeconds, 0.0) << run.describe();
    EXPECT_LT(run.closeSeconds, 0.5) << run.describe();
}

TEST(TestTitle, FailsOnAPlayprintThatIsNotOne)
{
    TemporaryDirectory directory;
    const std::string text = directory.path() + "/text.dpp";
    std::ofstream(text) << "This is not a Digital Playprint.\n";
    ProgramRun run = runProgram(testTitle(directory.path(), { text }, "1"));

    EXPECT_FALSE(run.timedOut) << run.describe();
    EXPECT_NE(run.status, 0) << run.describe();
    EXPECT_EQ(run.signal, 0) << run.describe();
}

//
// The rehearsal variant: the player plays the workprint, with the actor, role
// and set of the title as modules.
//

static ProgramCommand player(const fs::path &directory, const std::string &frames)
{
    ProgramCommand command = rehearsal({ TESTTITLE_WORKPRINT });
    command.directory = directory.string();
    command.settings.push_back("TITLE_TEST_RECORD=" + (directory / "record").string());
    command.settings.push_back("TITLE_TEST_FRAMES=" + frames);
    return command;
}

TEST(TestTitleRehearsal, ThePlayerPlaysTheActorsAndTheirRoles)
{
    TemporaryDirectory directory;
    ProgramRun run = runProgram(player(directory.path(), "5"));
    const std::string record = read(fs::path(directory.path()) / "record");

    EXPECT_FALSE(run.timedOut) << run.describe() << record;
    EXPECT_EQ(run.status, 0) << run.describe() << record;
    EXPECT_EQ(run.output.find("DWP input error"), std::string::npos) << run.describe();
    for (const char *line : { "set init", "init 1", "init 2", "init 3", "attach 1", "attach 2" })
        EXPECT_EQ(lines(record, line), 1) << line << "\n" << record;
    EXPECT_EQ(lines(record, "attach 3"), 0) << record;
    for (int id : { 1, 2, 3 })
        for (int frame = 1; frame <= 5; frame++)
            EXPECT_EQ(lines(record, "frame " + std::to_string(id) + " " + std::to_string(frame)), 1)
                << id << " " << frame << "\n" << record;
    for (int id : { 1, 2 })
        EXPECT_EQ(lines(record, "role " + std::to_string(id) + " 5"), 1) << record;
    EXPECT_EQ(record.find("role 3"), std::string::npos) << record;
    EXPECT_EQ(lines(record, "frame 1 6"), 0) << record;
}

TEST(TestTitleRehearsal, ThePlayerEndsWhenTheWindowIsClosed)
{
    TemporaryDirectory directory;
    ProgramCommand command = player(directory.path(), "2000000000");
    command.closeWindow = true;
    ProgramRun run = runProgram(command);

    EXPECT_TRUE(run.windowSeen) << run.describe();
    EXPECT_TRUE(run.closeAsked) << run.describe();
    EXPECT_FALSE(run.timedOut) << run.describe();
    EXPECT_EQ(run.signal, 0) << run.describe();
    EXPECT_EQ(run.status, 0) << run.describe();
}
