/**
 * @file TestTitleActor.cpp
 *
 * The actor of the test title.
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

#ifdef MLE_DIGITAL_WORKPRINT
#include "mle/MleActorClass.h"
#endif /* MLE_DIGITAL_WORKPRINT */
#include "mle/MleDirector.h"
#include "mle/MleScheduler.h"

#include "TestTitle.h"

MLE_ACTOR_SOURCE(TestTitleActor, MleActor)

TestTitleActor *TestTitleActor::s_leader = NULL;

#ifdef MLE_DIGITAL_WORKPRINT
void TestTitleActor::initClass(void)
{
    mleRegisterActorClass(TestTitleActor, MleActor);
    mleRegisterActorMember(TestTitleActor, id, int);
}
#endif /* MLE_DIGITAL_WORKPRINT */

void TestTitleActor::getProperty(MleObject *object, const char *name, unsigned char **value)
{
    if (strcmp("id", name) == 0)
        *((int *)value) = ((TestTitleActor *)object)->getIdProperty();
}

void TestTitleActor::setProperty(MleObject *object, const char *name, unsigned char *value)
{
    if (strcmp("id", name) == 0)
        ((TestTitleActor *)object)->setIdProperty(*((int *)value));
}

TestTitleActor::TestTitleActor() : id(0), m_frame(0)
{
}

TestTitleActor::~TestTitleActor()
{
    g_theTitle->m_theScheduler->remove(this);
    if (s_leader == this)
        s_leader = NULL;
}

void TestTitleActor::init(void)
{
    testTitleRecord("init", id);
    if (s_leader == NULL)
        s_leader = this;
    g_theTitle->m_theScheduler->insertFunc(PHASE_ACTOR, frame, this, this);
}

void TestTitleActor::frame(void *data)
{
    TestTitleActor *actor = (TestTitleActor *)data;
    const char *frames = getenv("TITLE_TEST_FRAMES");

    testTitleRecord("frame", actor->id, ++actor->m_frame);
    if (actor == s_leader && actor->m_frame >= (frames ? atoi(frames) : 1))
        g_theTitle->m_quit = TRUE;
}
