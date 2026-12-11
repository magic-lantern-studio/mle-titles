/**
 * @file TestTitle.h
 *
 * The actor, role and set of the test title: they record what the title does
 * to the file named by TITLE_TEST_RECORD, and the first actor ends the title
 * after TITLE_TEST_FRAMES frames (one if it is not set).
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

#ifndef __TESTTITLE_H_
#define __TESTTITLE_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mle/MleActor.h"
#include "mle/MleRole.h"
#include "mle/MleSet.h"

// Add a line to the record: "what" and the numbers.
inline void testTitleRecord(const char *what, int a = -1, int b = -1)
{
    const char *name = getenv("TITLE_TEST_RECORD");
    FILE *file = name ? fopen(name, "a") : NULL;
    if (file)
    {
        fprintf(file, "%s", what);
        if (a >= 0)
            fprintf(file, " %d", a);
        if (b >= 0)
            fprintf(file, " %d", b);
        fprintf(file, "\n");
        fclose(file);
    }
}

// An actor that records its initialisation and each frame. The actor that is
// initialised first ends the title.
class TestTitleActor : public MleActor
{
    MLE_ACTOR_HEADER(TestTitleActor);

  public:
    // The tables of the title, as well as the workprint, use these.
    static void getProperty(MleObject *object, const char *name, unsigned char **value);
    static void setProperty(MleObject *object, const char *name, unsigned char *value);

    MLE_ACTOR_PROPERTY(int, id, getIdProperty, setIdProperty)

    TestTitleActor();
    virtual ~TestTitleActor();
    virtual void init(void);

  private:
    static void frame(void *data);
    static TestTitleActor *s_leader;
    int m_frame;
};

#if defined(MLE_DIGITAL_PLAYPRINT)
class SoOneShotSensor;
#endif

// A role that records each frame, for the actor that it is of. In the runtime
// title, with TITLE_TEST_SENSOR set, it also schedules a sensor of the delay
// queue of Coin in each frame, as a change to a scene graph does.
class TestTitleRole : public MleRole
{
    MLE_ROLE_HEADER(TestTitleRole);

  public:
    TestTitleRole(MleActor *actor);
    virtual ~TestTitleRole();

  private:
    static void frame(void *data);
    int m_frame;
#if defined(MLE_DIGITAL_PLAYPRINT)
    SoOneShotSensor *m_sensor;
#endif
};

// A set that records the roles that are attached to it.
class TestTitleSet : public MleSet
{
    MLE_SET_HEADER(TestTitleSet);

  public:
    virtual void init(void);
    virtual void attach(MleRole *parent, MleRole *child);
};

#endif /* __TESTTITLE_H_ */
