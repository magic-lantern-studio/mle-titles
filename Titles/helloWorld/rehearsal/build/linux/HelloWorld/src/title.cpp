/** @defgroup HelloWorldTitle Magic Lantern HelloWorld Title */

/**
 * @file title.cpp
 * @ingroup HelloWorldTitle
 *
 * @author Mark S. Millard
 * @date February 18, 2020
 *
 * This file implements the HelloWorld title.
 */

// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2017-2020 Wizzer Works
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
//  For information concerning this header file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

// Include Open Inventor header files.
#include <stdio.h>
#include <sys/select.h>
#include <chrono>

#include <Inventor/Xt/SoXt.h>
#include <Inventor/SoDB.h>
#include <Inventor/sensors/SoSensorManager.h>

// Include Magic Lantern header files.
#include "mle/mlMalloc.h"
#include "mle/mlFileio.h"
#include "mle/mlAssert.h"
#include "mle/mlTypes.h"

// Include Magic Lantern Runtime Engine header files.
#include "mle/MleLoad.h"
#include "mle/mlLoaders.h"
#include "mle/MleDirector.h"
#include "mle/MleScene.h"
#include "mle/MleGroup.h"
#include "mle/MleScheduler.h"
#include "mle/MleEventDispatcher.h"
#include "mle/mlPlatformData.h"
#include "mle/ivstage.h"

// Include Digital Workprint header files.
#include "mle/Dwp.h"
#include "mle/DwpItem.h"
#include "mle/DwpLoad.h"

// Include HelloWorld title header files.

// External declarations.
extern void mleDwpInit();

// Forward declarations.
static MleEventDispatcher *initEventMgr(MleEventEntry *eventTable,int numEvents);


// Global handle for Digital Workprint.
static MleDwpItem *g_workprint;


// Initialize the HelloWorld title environment.
MlBoolean initEnv(int argc, void **argv)
{
    // The Runtime Engine has no loaders of its own.
    mlLoadersInit();

	MleEventEntry *eventTable;
	long numEvents;
	void *(*initTitle)(void);
	char *workprint;

	// Parse arguments.
	if (argc != 4) {
		return ML_FALSE;
	} else {
		eventTable = (MleEventEntry *)argv[0];
		numEvents = (long) argv[1];
		workprint = (char *)argv[2];
        initTitle = (void *(*)(void))argv[3];
	}

	// TODO: Validate that the workprint exists and is a valid DWP file.

	// Initialize the quit flag.
	g_theTitle->m_quit = FALSE;

	// Load the Digital Workprint.
	mleDwpInit();

	// The classes of the scenes and groups of the workprint are in the
	// Runtime Engine: register them, as the rehearsal player does.
	MleScene::initClass();
	MleGroup::initClass();

	g_workprint = mlLoadWorkprint(workprint);
	if (g_workprint == NULL)
	{
		fprintf(stderr, "helloWorld ERROR: cannot load the Digital Workprint %s.\n", workprint);
		return ML_FALSE;
	}

    // Initialize scheduler.
    g_theTitle->m_theScheduler = new MleScheduler;

    // Now set it up to know the standard Magic Lantern phases
    // for actors, roles, sets, and stages.  The user
    // can override this by inserting and deleting phases
    // at will.
    g_theTitle->m_theScheduler->init();

    // Initialize event dispatch manager.
    g_theTitle->m_theEventMgr = initEventMgr(eventTable, numEvents);

    // Setup stage and set; Note: must follow initPlatform().
    if (initTitle)
        g_theTitle->m_titleData = initTitle();
    else
	    g_theTitle->m_titleData = NULL;

    // Create and initialize stage.
    new MleIvStage();
    ((MleIvStage *)MleStage::g_theStage)->init();

	// Initialize the platform data. The stage made some when it was
	// initialized: this replaces it, and the first is deleted.
	delete (MleIvPlatformData *)g_theTitle->m_platformData;
	g_theTitle->m_platformData = ((MleIvStage *)MleStage::g_theStage)->initPlatform();

    // Load the first group.
    (void) mlLoadBootScene(g_workprint);

    return ML_TRUE;
}


static void _processScheduledPhases(void)
{
    // Run all the scheduled phases.  This will even work if
    // the title author has inserted his own phases.
    MleSchedulerIterator iter(g_theTitle->m_theScheduler);
    for (MleSchedulerPhase *phase = iter.firstPhase();
         phase != NULL;
         phase = iter.nextPhase() )
    {
    	g_theTitle->m_theScheduler->go(phase);
    }
}


// Handle the X events and the Xt timers that are pending, without waiting.
// What is pending may be only a timer (Coin has one for its delay queue): it
// is run on its own, for nextEvent would wait for an X event after running it.
static void _processXtEvents(XtAppContext appContext)
{
    XtInputMask pending;
    while ((pending = XtAppPending(appContext)) != 0)
    {
        if (pending & XtIMXEvent)
        {
            XEvent event;
            SoXt::nextEvent(appContext, &event);
            Boolean dispatched = SoXt::dispatchEvent(&event);
        }
        else
            XtAppProcessEvent(appContext, pending);
    }
}


// Main loop of execution.
int mainLoop(void)
{
    // Get the application context for the stage.
    XtAppContext appContext = SoXt::getAppContext();

    // The connection to the X server, to wait for events on.
    const int connection = ConnectionNumber(SoXt::getDisplay());

    // The length of a frame (60 frames a second), and when the next is due.
    const std::chrono::microseconds frameLength(16667);
    std::chrono::steady_clock::time_point nextFrame = std::chrono::steady_clock::now();

    for (;;)
    {
        // Handle the input first, so that the frame acts on it.
        _processXtEvents(appContext);
#if 0
        while (XtAppPending(appContext))
            XtAppProcessEvent(appContext,XtIMAll);
#endif /* 0 */

        // Process phases registered with the scheduler.
        _processScheduledPhases();

        // Quit on title request.
        if (g_theTitle->m_quit == ML_TRUE)
            break;

        // Draw: run the sensors of the delay queue of Coin, as the redraw of
        // the stage. Xt runs them only when it waits (and on a timer of 1/12
        // second), and this loop does its own waiting.
        SoDB::getSensorManager()->processDelayQueue(TRUE);

        // Wait until the next frame is due, so that the title does not use the
        // processor while it has nothing to do, but handle each event as soon
        // as it comes, so that the input is not held up by the frame. A frame
        // that is late is followed at once by the next, with no catching up.
        nextFrame += frameLength;
        const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
        if (nextFrame < now)
            nextFrame = now;
        for (;;)
        {
            _processXtEvents(appContext);
            if (g_theTitle->m_quit == ML_TRUE)
                break;
            const long left = (long)std::chrono::duration_cast<std::chrono::microseconds>(
                nextFrame - std::chrono::steady_clock::now()).count();
            if (left <= 0)
                break;
            fd_set readFds;
            FD_ZERO(&readFds);
            FD_SET(connection, &readFds);
            struct timeval wait = { 0, (suseconds_t)left };
            select(connection + 1, &readFds, NULL, NULL, &wait);
        }
        if (g_theTitle->m_quit == ML_TRUE)
            break;
    }

    return 0;
}


// Clean up HelloCube title environment.
MlBoolean cleanupEnv(void)
{
    MLE_ASSERT(g_theTitle->m_theScheduler != NULL);
    MLE_ASSERT(g_theTitle->m_theEventMgr != NULL);
    MLE_ASSERT(g_theTitle->m_platformData != NULL);

    // Close Digital Workprint - XXX: unload functionality is not yet available.
    //mlUnloadWorkprint(g_workprint);

    // Cleanup Magic Lantern Runtime Engine and title components.
    delete g_theTitle->m_theScheduler;
    delete g_theTitle->m_theEventMgr;
    delete (MleIvPlatformData *)g_theTitle->m_platformData;
    //if (g_theTitle->m_titleData)
    //    delete g_theTitle->m_titleData;
    //mlFree(g_theTitle);

    return ML_TRUE;
}


// Initialize Magic Lantern Dispatch Manager.
MleEventDispatcher *initEventMgr(MleEventEntry *eventTable, int numEvents)
{
    // Initialize dispatch manager
    // - dynamically allocate memory for events
    // - make room for 'numEvents' total events
    // - do not use queing; Windows already does this
    g_theTitle->m_theEventMgr = new MleEventDispatcher();

    // Install Magic Lantern event callbacks.
    g_theTitle->m_theEventMgr->installEventCB(eventTable, numEvents);

    return g_theTitle->m_theEventMgr;
}
