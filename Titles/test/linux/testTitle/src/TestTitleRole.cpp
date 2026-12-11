/**
 * @file TestTitleRole.cpp
 *
 * The role of the test title.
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

#include <stdlib.h>

#if defined(MLE_DIGITAL_PLAYPRINT)
#include <Inventor/sensors/SoOneShotSensor.h>
#endif

#include "mle/MleDirector.h"
#include "mle/MleScheduler.h"

#include "TestTitle.h"

MLE_ROLE_SOURCE(TestTitleRole, MleRole)

#if defined(MLE_DIGITAL_PLAYPRINT)
// The sensor stands for the redraw of a scene graph: it records each time
// that it is run, for the role that scheduled it.
static void sensorRun(void *data, SoSensor *)
{
    TestTitleRole *role = (TestTitleRole *)data;
    testTitleRecord("sensor", ((TestTitleActor *)role->getActor())->id);
}
#endif

TestTitleRole::TestTitleRole(MleActor *actor) : MleRole(actor), m_frame(0)
{
#if defined(MLE_DIGITAL_PLAYPRINT)
    m_sensor = getenv("TITLE_TEST_SENSOR") ? new SoOneShotSensor(sensorRun, this) : NULL;
#endif
    g_theTitle->m_theScheduler->insertFunc(PHASE_ROLE, frame, this, this);
}

TestTitleRole::~TestTitleRole()
{
    g_theTitle->m_theScheduler->remove(this);
#if defined(MLE_DIGITAL_PLAYPRINT)
    delete m_sensor;
#endif
}

void TestTitleRole::frame(void *data)
{
    TestTitleRole *role = (TestTitleRole *)data;
    testTitleRecord("role", ((TestTitleActor *)role->getActor())->id, ++role->m_frame);
#if defined(MLE_DIGITAL_PLAYPRINT)
    if (role->m_sensor)
        role->m_sensor->schedule();
#endif
}
