/**
 * @file testLabelWidget.cxx
 *
 * Tests, in the process of the test, of the LabelWidget actor and role of the
 * HelloWorld title: the properties of the actor, what the role puts in its
 * scene graph, and how a change of the actor reaches it.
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
#include <string>

#include <gtest/gtest.h>

#include <Inventor/SoDB.h>
#include <Inventor/SoPath.h>
#include <Inventor/actions/SoSearchAction.h>
#include <Inventor/nodes/SoText2.h>
#include <Inventor/nodes/SoTranslation.h>

#include "mle/MleActor.h"
#include "mle/MleRole.h"
#include "math/vector.h"

#include "LabelWidgetActor.h"
#include "LabelWidgetRole.h"

namespace {

// Inventor's database, which the role uses.
class Environment : public ::testing::Environment
{
  public:
    virtual void SetUp() { SoDB::init(); }
};
::testing::Environment *const environment =
    ::testing::AddGlobalTestEnvironment(new Environment);

class LabelWidgetTest : public ::testing::Test
{
  protected:
    virtual void SetUp()
    {
        actor = new LabelWidgetActor;
        role = new LabelWidgetRole(actor);
    }

    // The role is deleted before its actor.
    virtual void TearDown()
    {
        delete role;
        delete actor;
    }

    // The first node of the type in the scene graph of the role, or NULL.
    SoNode *find(SoType type)
    {
        SoSearchAction search;
        search.setType(type);
        search.setInterest(SoSearchAction::FIRST);
        search.apply(role->getRoot());
        SoPath *path = search.getPath();
        return path ? path->getTail() : NULL;
    }

    // The text that the scene graph shows.
    std::string shownText()
    {
        SoText2 *text = (SoText2 *)find(SoText2::getClassTypeId());
        return text ? std::string(text->string[0].getString()) : "<no text>";
    }

    // Where the scene graph puts the text.
    SbVec3f shownPosition()
    {
        SoTranslation *at = (SoTranslation *)find(SoTranslation::getClassTypeId());
        return at ? at->translation.getValue() : SbVec3f(-1, -1, -1);
    }

    static std::string property(MleObject *object, const char *name)
    {
        unsigned char *value = NULL;
        LabelWidgetActor::getProperty(object, name, &value);
        return value ? std::string((const char *)value) : "<null>";
    }

    LabelWidgetActor *actor;
    LabelWidgetRole *role;
};

//
// The properties of the actor.
//

TEST_F(LabelWidgetTest, TheActorStartsWithItsDefaults)
{
    EXPECT_EQ(property(actor, "id"), "Label Widget");
    EXPECT_EQ(property(actor, "text"), "Text Label");
    EXPECT_FLOAT_EQ(actor->getPositionProperty()[0], 0);
    EXPECT_FLOAT_EQ(actor->getPositionProperty()[1], 0);
}

TEST_F(LabelWidgetTest, ThePropertiesAreReadBackAsTheyAreSet)
{
    LabelWidgetActor::setProperty(actor, "id", (unsigned char *)"label-1");
    LabelWidgetActor::setProperty(actor, "text", (unsigned char *)"A longer text than the default one");
    MlVector2 position;
    position.setValue(ML_SCALAR(3), ML_SCALAR(-4));
    LabelWidgetActor::setProperty(actor, "position", (unsigned char *)&position);

    EXPECT_EQ(property(actor, "id"), "label-1");
    EXPECT_EQ(property(actor, "text"), "A longer text than the default one");
    MlVector2 read;
    LabelWidgetActor::getProperty(actor, "position", (unsigned char **)&read);
    EXPECT_FLOAT_EQ(read[0], 3);
    EXPECT_FLOAT_EQ(read[1], -4);
}

TEST_F(LabelWidgetTest, AnEmptyTextIsAProperty)
{
    LabelWidgetActor::setProperty(actor, "text", (unsigned char *)"");
    EXPECT_EQ(property(actor, "text"), "");
}

TEST_F(LabelWidgetTest, APropertyThatIsNotKnownChangesNothing)
{
    LabelWidgetActor::setProperty(actor, "color", (unsigned char *)"red");
    unsigned char *value = NULL;
    LabelWidgetActor::getProperty(actor, "color", &value);
    EXPECT_EQ(value, nullptr);
    EXPECT_EQ(property(actor, "id"), "Label Widget");
    EXPECT_EQ(property(actor, "text"), "Text Label");
}

//
// The role.
//

TEST_F(LabelWidgetTest, TheRoleStartsWithADefaultLabel)
{
    EXPECT_EQ(shownText(), "Default Label");
    EXPECT_FLOAT_EQ(shownPosition()[0], 0);
    EXPECT_FLOAT_EQ(shownPosition()[1], 0);
    EXPECT_FLOAT_EQ(shownPosition()[2], 0.25f);   // in front of the plane
}

TEST_F(LabelWidgetTest, TheRoleIsAttachedToItsActor)
{
    EXPECT_EQ(actor->getRole(), role);
    EXPECT_EQ(role->getActor(), actor);
}

TEST_F(LabelWidgetTest, InitPutsThePropertiesInTheSceneGraph)
{
    LabelWidgetActor::setProperty(actor, "text", (unsigned char *)"Hello World!");
    MlVector2 position;
    position.setValue(ML_SCALAR(10), ML_SCALAR(20));
    LabelWidgetActor::setProperty(actor, "position", (unsigned char *)&position);
    actor->init();

    EXPECT_EQ(shownText(), "Hello World!");
    EXPECT_FLOAT_EQ(shownPosition()[0], 10);
    EXPECT_FLOAT_EQ(shownPosition()[1], 20);
    EXPECT_STREQ((const char *)role->getAttribute("label"), "Hello World!");
    EXPECT_FLOAT_EQ(((MlVector2 *)role->getAttribute("position"))->operator[](0), 10);
}

TEST_F(LabelWidgetTest, ANewTextChangesTheSceneGraph)
{
    actor->init();
    EXPECT_EQ(shownText(), "Text Label");
    actor->setText((char *)"Goodbye");
    EXPECT_EQ(shownText(), "Goodbye");
    EXPECT_STREQ((const char *)role->getAttribute("label"), "Goodbye");
    actor->setText((char *)"");
    EXPECT_EQ(shownText(), "");
}

TEST_F(LabelWidgetTest, ANewPositionMovesTheText)
{
    actor->init();
    MlVector2 position;
    position.setValue(ML_SCALAR(-5), ML_SCALAR(7));
    actor->setPosition(position);

    EXPECT_FLOAT_EQ(shownPosition()[0], -5);
    EXPECT_FLOAT_EQ(shownPosition()[1], 7);
    EXPECT_FLOAT_EQ(shownPosition()[2], 0.25f);
}

TEST_F(LabelWidgetTest, AnEditOfTheTextReachesTheRole)
{
    actor->init();
    LabelWidgetActor::setProperty(actor, "text", (unsigned char *)"Edited");
    EXPECT_EQ(shownText(), "Text Label");   // until the edit is resolved
    actor->resolveEdit("text");
    EXPECT_EQ(shownText(), "Edited");
}

TEST_F(LabelWidgetTest, AnEditOfThePositionReachesTheRole)
{
    actor->init();
    MlVector2 position;
    position.setValue(ML_SCALAR(1), ML_SCALAR(2));
    LabelWidgetActor::setProperty(actor, "position", (unsigned char *)&position);
    actor->resolveEdit("position");
    EXPECT_FLOAT_EQ(shownPosition()[0], 1);
    EXPECT_FLOAT_EQ(shownPosition()[1], 2);

    // With no property named, the position is resolved.
    position.setValue(ML_SCALAR(8), ML_SCALAR(9));
    LabelWidgetActor::setProperty(actor, "position", (unsigned char *)&position);
    actor->resolveEdit(NULL);
    EXPECT_FLOAT_EQ(shownPosition()[0], 8);
}

TEST_F(LabelWidgetTest, TheRoleIgnoresAnAttributeThatIsNotKnown)
{
    role->setAttribute("color", (void *)"red");
    EXPECT_EQ(role->getAttribute("color"), nullptr);
    EXPECT_EQ(shownText(), "Default Label");
}

TEST_F(LabelWidgetTest, TheRoleKeepsAnEmptyLabelWhenItHasNoText)
{
    role->setAttribute("label", NULL);
    EXPECT_EQ(shownText(), "");
    EXPECT_EQ(role->getAttribute("label"), nullptr);
}

} // namespace
