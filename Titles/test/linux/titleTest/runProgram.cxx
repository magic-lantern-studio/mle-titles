/**
 * @file runProgram.cxx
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

#include <chrono>
#include <map>
#include <cstdlib>
#include <cstring>
#include <filesystem>

#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <X11/Xutil.h>

#include "runProgram.h"

namespace fs = std::filesystem;

// The name of the window of the Inventor stage.
static const char *STAGE_WINDOW = "Magic Lantern - Inventor Stage";

std::string ProgramRun::describe() const
{
    return "timed out " + std::to_string(timedOut) + ", status " +
        std::to_string(status) + ", signal " + std::to_string(signal) +
        ", window " + std::to_string(windowSeen) + " " + std::to_string(width) + "x" +
        std::to_string(height) + ", cpu " + std::to_string(cpuSeconds) +
        "\noutput:\n" + output;
}

TemporaryDirectory::TemporaryDirectory()
{
    char name[] = "/tmp/titleTest.XXXXXX";
    m_path = mkdtemp(name) ? name : "";
}

TemporaryDirectory::~TemporaryDirectory()
{
    if (! m_path.empty())
        fs::remove_all(m_path);
}

// A window that the title closes between the search and a request about it
// is an error of the request that the search ignores: Xlib would end the test
// program with it otherwise.
static int ignoreWindowError(Display *, XErrorEvent *)
{
    return 0;
}

// The top-level window of the stage, or 0.
static Window findStageWindow(Display *display)
{
    Window root, parent, *windows = NULL, found = 0;
    unsigned int count = 0;
    XQueryTree(display, DefaultRootWindow(display), &root, &parent, &windows, &count);
    for (unsigned int i = 0; i < count && ! found; i++)
    {
        char *name = NULL;
        if (XFetchName(display, windows[i], &name) && name)
        {
            XWindowAttributes attributes;
            if (strcmp(name, STAGE_WINDOW) == 0 &&
                XGetWindowAttributes(display, windows[i], &attributes) &&
                attributes.map_state == IsViewable)
                found = windows[i];
            XFree(name);
        }
    }
    if (windows)
        XFree(windows);
    return found;
}

// Close the window as a window manager does for its close button: ask it, if
// it handles WM_DELETE_WINDOW, and otherwise end its connection to the server.
static void closeWindow(Display *display, Window window)
{
    Atom protocols = XInternAtom(display, "WM_PROTOCOLS", False);
    Atom deleteWindow = XInternAtom(display, "WM_DELETE_WINDOW", False);
    Atom *list = NULL;
    int length = 0;
    bool handled = false;
    if (XGetWMProtocols(display, window, &list, &length))
    {
        for (int i = 0; i < length; i++)
            handled = handled || list[i] == deleteWindow;
        XFree(list);
    }
    if (handled)
    {
        XEvent event;
        memset(&event, 0, sizeof(event));
        event.xclient.type = ClientMessage;
        event.xclient.window = window;
        event.xclient.message_type = protocols;
        event.xclient.format = 32;
        event.xclient.data.l[0] = (long)deleteWindow;
        event.xclient.data.l[1] = CurrentTime;
        XSendEvent(display, window, False, NoEventMask, &event);
    }
    else
        XKillClient(display, window);
    XSync(display, False);
}

// Take the picture of the window, and count its colors.
static void takePicture(Display *display, Window window, ProgramRun &run)
{
    XWindowAttributes attributes;
    if (! XGetWindowAttributes(display, window, &attributes))
        return;
    XImage *image = XGetImage(display, window, 0, 0, attributes.width,
        attributes.height, AllPlanes, ZPixmap);
    if (image == NULL)
        return;
    std::map<unsigned long, unsigned> counts;
    run.picture.clear();
    for (int y = 0; y < image->height; y++)
        for (int x = 0; x < image->width; x++)
        {
            unsigned long pixel = XGetPixel(image, x, y);
            counts[pixel]++;
            run.picture.append((const char *)&pixel, 4);
        }
    unsigned most = 0;
    for (const auto &count : counts)
        most = count.second > most ? count.second : most;
    run.colors = counts.size();
    run.litPixels = image->width * image->height - most;
    run.pictureTaken = true;
    XDestroyImage(image);
}

ProgramRun runProgram(const ProgramCommand &command)
{
    ProgramRun run = { false, -1, 0, "", 0.0, false, 0, 0, false, -1.0, false, "", 0, 0 };

    std::vector<char *> argv = { (char *)command.program.c_str() };
    for (const std::string &argument : command.arguments)
        argv.push_back((char *)argument.c_str());
    argv.push_back(NULL);

    int out[2];
    if (pipe(out) != 0)
        return run;
    Display *display = XOpenDisplay(NULL);
    if (display)
        XSetErrorHandler(ignoreWindowError);
    pid_t child = fork();
    if (child == 0)
    {
        // A group of its own, to be killed as a whole.
        setpgid(0, 0);
        dup2(out[1], STDOUT_FILENO);
        dup2(out[1], STDERR_FILENO);
        close(out[0]);
        close(out[1]);
        if (display)
            close(ConnectionNumber(display));
        if (chdir(command.directory.c_str()) != 0)
            _exit(127);
        const char *path = getenv("LD_LIBRARY_PATH");
        std::string library = command.libraryPath;
        if (path)
            library += std::string(library.empty() ? "" : ":") + path;
        setenv("LD_LIBRARY_PATH", library.c_str(), 1);
        unsetenv("__MLE_PLAY_MODE__");
        for (const std::string &setting : command.settings)
            putenv((char *)setting.c_str());
        execv(command.program.c_str(), argv.data());
        _exit(127);
    }
    close(out[1]);

    // Read the output until the program closes it, or the time is over.
    using clock = std::chrono::steady_clock;
    const auto end = clock::now() + std::chrono::seconds(command.seconds);
    clock::time_point seen, closed;
    bool pictureStable = false;
    std::string lastPicture;
    for (;;)
    {
        if (display)
        {
            Window window = findStageWindow(display);
            if (window)
            {
                XWindowAttributes attributes;
                if (! run.windowSeen)
                    seen = clock::now();
                run.windowSeen = true;
                if (XGetWindowAttributes(display, window, &attributes))
                {
                    run.width = attributes.width;
                    run.height = attributes.height;
                }
                // Once the title has had time to draw: take the picture again
                // until it is not blank and is the same twice, because a slow
                // machine takes longer to draw the first frame.
                if (command.capturePicture && ! pictureStable &&
                    clock::now() - seen > std::chrono::milliseconds(1500))
                {
                    takePicture(display, window, run);
                    pictureStable = run.pictureTaken && run.litPixels > 0 &&
                        run.picture == lastPicture;
                    lastPicture = run.picture;
                }
                // Once the title has had time to start its loop.
                if (command.closeWindow && ! run.closeAsked &&
                    clock::now() - seen > std::chrono::milliseconds(1000))
                {
                    closeWindow(display, window);
                    run.closeAsked = true;
                    closed = clock::now();
                }
            }
        }
        const auto left = std::chrono::duration_cast<std::chrono::milliseconds>(
            end - clock::now()).count();
        if (left <= 0)
        {
            run.timedOut = true;
            kill(-child, SIGKILL);
            break;
        }
        struct pollfd ready = { out[0], POLLIN, 0 };
        int waited = poll(&ready, 1, left < 100 ? (int)left : 100);
        if (waited == 0)
            continue;
        char buffer[4096];
        ssize_t count = waited < 0 ? -1 : read(out[0], buffer, sizeof(buffer));
        if (count <= 0)
        {
            if (run.closeAsked)
                run.closeSeconds = std::chrono::duration<double>(clock::now() - closed).count();
            break;
        }
        run.output.append(buffer, count);
    }
    close(out[0]);
    if (display)
        XCloseDisplay(display);

    int state = 0;
    struct rusage usage;
    wait4(child, &state, 0, &usage);
    if (WIFEXITED(state))
        run.status = WEXITSTATUS(state);
    else if (WIFSIGNALED(state))
        run.signal = WTERMSIG(state);
    run.cpuSeconds = usage.ru_utime.tv_sec + usage.ru_stime.tv_sec +
        (usage.ru_utime.tv_usec + usage.ru_stime.tv_usec) / 1e6;
    return run;
}
