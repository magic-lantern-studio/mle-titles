/**
 * @file testCube.cxx
 *
 * Tests, in the process of the test, of the actor, role, set and stage of
 * the HelloCube title. The stage is a real one, with a window on the X server
 * of DISPLAY, as in the title.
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

#include <gtest/gtest.h>

#include <Inventor/SoDB.h>
#include <Inventor/SoPath.h>
#include <Inventor/actions/SoSearchAction.h>
#include <Inventor/nodes/SoCube.h>
#include <Inventor/nodes/SoMaterial.h>
#include <Inventor/nodes/SoOrthographicCamera.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoRotation.h>
#include <Inventor/nodes/SoSwitch.h>
#include <Inventor/Xt/SoXtRenderArea.h>

#include "mle/MleActor.h"
#include "mle/MleDirector.h"
#include "mle/MleScheduler.h"
#include "mle/MleSet.h"
#include "mle/mlPlatformData.h"
#include "mle/mlArray.h"

#include "CubeActor.h"
#include "CubeRole.h"
#include "CubeSet.h"
#include "CubeStage.h"

// The director of the title, which the stage and the set use.
MleDirector *g_theTitle;

namespace {

// The stage of the title, with what the macros of its class make protected made
// public to the tests.
class TestStage : public CubeStage
{
  public:
    using CubeStage::m_viewer;
    using CubeStage::m_sets;
    using CubeStage::update;
    using CubeStage::eventHandler;
};

// What main() of a title sets up before it creates its stage.
class Environment : public ::testing::Environment
{
  public:
    virtual void SetUp()
    {
        g_theTitle = new MleDirector;
        memset(g_theTitle, 0, sizeof(MleDirector));
        g_theTitle->m_theScheduler = new MleScheduler;
        g_theTitle->m_theScheduler->init();
        stage = new TestStage;
    }
    virtual void TearDown() { delete stage; }
    TestStage *stage;
};
Environment *const environment =
    (Environment *)::testing::AddGlobalTestEnvironment(new Environment);

TestStage *theStage() { return (TestStage *)CubeStage::cast(MleStage::g_theStage); }

// The group of the stage that has the roots of the sets.
SoGroup *sets()
{
    return (SoGroup *)theStage()->m_sets;
}

// The first node of the type under the node, or NULL.
SoNode *find(SoNode *root, SoType type)
{
    SoSearchAction search;
    search.setType(type);
    search.setInterest(SoSearchAction::FIRST);
    search.apply(root);
    SoPath *path = search.getPath();
    return path ? path->getTail() : NULL;
}

MleArray<float> array(float a, float b, float c)
{
    MleArray<float> values(3);
    values[0] = a;
    values[1] = b;
    values[2] = c;
    return values;
}

//
// The actor and the role.
//

class CubeActorTest : public ::testing::Test
{
  protected:
    virtual void SetUp()
    {
        MleSet::g_currentSet = NULL;
        actor = new CubeActor;
        role = new CubeRole(actor);
    }
    // The role is deleted before its actor.
    virtual void TearDown()
    {
        delete role;
        delete actor;
    }

    SoCube *cube() { return (SoCube *)find(role->getRoot(), SoCube::getClassTypeId()); }
    SbColor color()
    {
        SoMaterial *material = (SoMaterial *)find(role->getRoot(), SoMaterial::getClassTypeId());
        return material->diffuseColor[0];
    }

    CubeActor *actor;
    CubeRole *role;
};

TEST_F(CubeActorTest, TheActorStartsAsAGreenUnitCubeAtTheOrigin)
{
    EXPECT_FLOAT_EQ(actor->getPositionProperty()[0], 0);
    EXPECT_FLOAT_EQ(actor->getPositionProperty()[2], 0);
    MleArray<float> geometry = *actor->getGeometryProperty();
    ASSERT_EQ(geometry.size(), 3);
    for (int i = 0; i < 3; i++)
        EXPECT_FLOAT_EQ(geometry[i], 1);
    MleArray<float> color = *actor->getColorProperty();
    ASSERT_EQ(color.size(), 3);
    EXPECT_FLOAT_EQ(color[0], 0);
    EXPECT_FLOAT_EQ(color[1], 1);
    EXPECT_FLOAT_EQ(color[2], 0);
}

TEST_F(CubeActorTest, ThePropertiesAreReadBackAsTheyAreSet)
{
    MlVector3 position;
    position.setValue(ML_SCALAR(1), ML_SCALAR(2), ML_SCALAR(3));
    MleArray<float> geometry = array(4, 5, 6), color = array(0.25f, 0.5f, 0.75f);
    CubeActor::setProperty(actor, "position", (unsigned char *)&position);
    CubeActor::setProperty(actor, "geometry", (unsigned char *)&geometry);
    CubeActor::setProperty(actor, "color", (unsigned char *)&color);

    MlVector3 readPosition;
    MleArray<float> readGeometry, readColor;
    CubeActor::getProperty(actor, "position", (unsigned char **)&readPosition);
    CubeActor::getProperty(actor, "geometry", (unsigned char **)&readGeometry);
    CubeActor::getProperty(actor, "color", (unsigned char **)&readColor);
    EXPECT_FLOAT_EQ(readPosition[0], 1);
    EXPECT_FLOAT_EQ(readPosition[2], 3);
    ASSERT_EQ(readGeometry.size(), 3);
    EXPECT_FLOAT_EQ(readGeometry[2], 6);
    ASSERT_EQ(readColor.size(), 3);
    EXPECT_FLOAT_EQ(readColor[1], 0.5f);
}

TEST_F(CubeActorTest, APropertyThatIsNotKnownChangesNothing)
{
    MleArray<float> size = array(9, 9, 9);
    CubeActor::setProperty(actor, "size", (unsigned char *)&size);
    MleArray<float> read;
    CubeActor::getProperty(actor, "size", (unsigned char **)&read);
    EXPECT_EQ(read.size(), 0);
    { MleArray<float> geometry = *actor->getGeometryProperty(); EXPECT_FLOAT_EQ(geometry[0], 1); }
}

TEST_F(CubeActorTest, TheRoleStartsRedAndWithItsCube)
{
    ASSERT_NE(cube(), nullptr);
    EXPECT_FLOAT_EQ(color()[0], 1);
    EXPECT_FLOAT_EQ(color()[1], 0);
    // Under the transform that Mle3dRole puts first.
    EXPECT_EQ(role->getRoot()->getChild(0)->getTypeId(), SoTransform::getClassTypeId());
}

TEST_F(CubeActorTest, InitPutsThePropertiesInTheSceneGraph)
{
    MleArray<float> geometry = array(2, 3, 4), color = array(0, 0, 1);
    CubeActor::setProperty(actor, "geometry", (unsigned char *)&geometry);
    CubeActor::setProperty(actor, "color", (unsigned char *)&color);
    actor->init();

    EXPECT_FLOAT_EQ(cube()->width.getValue(), 2);
    EXPECT_FLOAT_EQ(cube()->height.getValue(), 3);
    EXPECT_FLOAT_EQ(cube()->depth.getValue(), 4);
    EXPECT_FLOAT_EQ(this->color()[0], 0);
    EXPECT_FLOAT_EQ(this->color()[2], 1);
}

TEST_F(CubeActorTest, NewValuesChangeTheSceneGraph)
{
    actor->init();
    MleArray<float> geometry = array(5, 6, 7), rgb = array(1, 1, 0);
    actor->setGeometry(geometry);
    actor->setColor(rgb);

    EXPECT_FLOAT_EQ(cube()->width.getValue(), 5);
    EXPECT_FLOAT_EQ(cube()->depth.getValue(), 7);
    EXPECT_FLOAT_EQ(color()[0], 1);
    EXPECT_FLOAT_EQ(color()[1], 1);
    EXPECT_FLOAT_EQ(color()[2], 0);
    { MleArray<float> stored = *actor->getColorProperty(); EXPECT_FLOAT_EQ(stored[1], 1); }
}

TEST_F(CubeActorTest, AnEditOfAPropertyReachesTheRole)
{
    actor->init();
    MleArray<float> geometry = array(8, 8, 8), color = array(0, 1, 1);
    CubeActor::setProperty(actor, "geometry", (unsigned char *)&geometry);
    CubeActor::setProperty(actor, "color", (unsigned char *)&color);
    EXPECT_FLOAT_EQ(cube()->width.getValue(), 1);   // until the edit is resolved
    actor->resolveEdit("geometry");
    EXPECT_FLOAT_EQ(cube()->width.getValue(), 8);
    actor->resolveEdit("color");
    EXPECT_FLOAT_EQ(this->color()[2], 1);
    actor->resolveEdit(NULL);   // the position, which the role keeps
}

TEST_F(CubeActorTest, AGeometryOrColorWithFewerThanThreeValuesIsLeftOut)
{
    actor->init();
    MleArray<float> two(2);
    two[0] = 9;
    two[1] = 9;
    actor->setGeometry(two);

    EXPECT_FLOAT_EQ(cube()->width.getValue(), 1);
    EXPECT_FLOAT_EQ(cube()->depth.getValue(), 1);

    // As does a color with fewer than three components.
    actor->setColor(two);
    EXPECT_FLOAT_EQ(color()[0], 0);
    EXPECT_FLOAT_EQ(color()[1], 1);
    EXPECT_FLOAT_EQ(color()[2], 0);
}

//
// The set.
//

class CubeSetTest : public ::testing::Test
{
  protected:
    virtual void SetUp()
    {
        MleSet::g_currentSet = NULL;
        set = new CubeSet;
    }
    virtual void TearDown() { delete set; }

    CubeRole *newRole()
    {
        MleSet::g_currentSet = NULL;
        return new CubeRole(new CubeActor);
    }
    static void deleteRole(CubeRole *role)
    {
        MleActor *actor = role->getActor();
        delete role;
        delete actor;
    }

    CubeSet *set;
};

TEST_F(CubeSetTest, TheSetIsAddedToTheStage)
{
    EXPECT_GE(sets()->findChild(set->getRoot()), 0);
}

TEST_F(CubeSetTest, ADeletedSetLeavesTheStage)
{
    const int before = sets()->getNumChildren();
    CubeSet *other = new CubeSet;
    EXPECT_EQ(sets()->getNumChildren(), before + 1);
    delete other;
    EXPECT_EQ(sets()->getNumChildren(), before);
}

TEST_F(CubeSetTest, TheCameraIsPerspectiveUntilTheSwitchIsChanged)
{
    EXPECT_TRUE(set->getCamera()->isOfType(SoPerspectiveCamera::getClassTypeId()));
    SoSwitch *cameras = (SoSwitch *)find(set->getRoot(), SoSwitch::getClassTypeId());
    ASSERT_NE(cameras, nullptr);
    EXPECT_EQ(cameras->getNumChildren(), 2);
    cameras->whichChild.setValue(1);
    EXPECT_TRUE(set->getCamera()->isOfType(SoOrthographicCamera::getClassTypeId()));
    EXPECT_FLOAT_EQ(set->getCamera()->position.getValue()[2], 3);
}

TEST_F(CubeSetTest, TheHeadlightFollowsTheCamera)
{
    SoRotation *light = (SoRotation *)find(set->getRoot(), SoRotation::getClassTypeId());
    ASSERT_NE(light, nullptr);
    const SbRotation turned(SbVec3f(0, 1, 0), 1.0f);
    set->getCamera()->orientation.setValue(turned);
    EXPECT_TRUE(light->rotation.getValue().equals(turned, 1e-5f));
}

TEST_F(CubeSetTest, ARoleAttachedToTheSetIsInItsSceneGraph)
{
    CubeRole *role = newRole();
    set->attach(NULL, role);
    EXPECT_GE(set->getRoot()->findChild(role->getRoot()), 0);
    EXPECT_EQ(role->m_ivParent, set->getRoot());

    // The role takes itself out of the set when it is deleted.
    SoSeparator *root = set->getRoot();
    root->ref();
    const int before = root->getNumChildren();
    deleteRole(role);
    EXPECT_EQ(root->getNumChildren(), before - 1);
    root->unref();
}

TEST_F(CubeSetTest, ARoleAttachedToAnotherRoleIsUnderIt)
{
    CubeRole *parent = newRole(), *child = newRole();
    set->attach(NULL, parent);
    set->attach(parent, child);
    EXPECT_GE(parent->getRoot()->findChild(child->getRoot()), 0);
    EXPECT_EQ(child->m_ivParent, parent->getRoot());
    deleteRole(child);
    EXPECT_EQ(parent->getRoot()->findChild(parent->getRoot()), -1);
    deleteRole(parent);
}

TEST_F(CubeSetTest, ThePositionIsAPropertyOfTheSet)
{
    MlVector2 position;
    position.setValue(ML_SCALAR(5), ML_SCALAR(6));
    CubeSet::setProperty(set, "position", (unsigned char *)&position);
    MlVector2 read;
    CubeSet::getProperty(set, "position", (unsigned char **)&read);
    EXPECT_FLOAT_EQ(read[0], 5);
    EXPECT_FLOAT_EQ(read[1], 6);
    set->resolveEdit("position");
}

TEST_F(CubeSetTest, APropertyThatIsNotKnownChangesNothing)
{
    MlVector2 size;
    size.setValue(ML_SCALAR(640), ML_SCALAR(480));
    CubeSet::setProperty(set, "size", (unsigned char *)&size);
    EXPECT_FLOAT_EQ(set->getPositionProperty()[0], 0);
}

//
// The stage.
//

TEST(CubeStageTest, TheStageHasItsWindowOnTheDisplay)
{
    TestStage *stage = theStage();
    ASSERT_NE(stage->getDisplay(), nullptr);
    EXPECT_NE(stage->getWindow(), (Window)0);
    EXPECT_EQ(stage->getFD(), ConnectionNumber(stage->getDisplay()));
    EXPECT_EQ(stage->m_viewer->getSize()[0], 640);
    EXPECT_EQ(stage->m_viewer->getSize()[1], 480);
}

TEST(CubeStageTest, TheStageGivesItsPlatformData)
{
    ASSERT_NE(g_theTitle->m_platformData, nullptr);
    MleIvPlatformData *data = (MleIvPlatformData *)g_theTitle->m_platformData;
    EXPECT_NE(data->m_widget, nullptr);
    EXPECT_NE(data->m_appContext, nullptr);
}

TEST(CubeStageTest, TheSizeIsAProperty)
{
    MlVector2 size;
    size.setValue(ML_SCALAR(320), ML_SCALAR(200));
    CubeStage::setProperty(theStage(), "size", (unsigned char *)&size);
    MlVector2 read;
    CubeStage::getProperty(theStage(), "size", (unsigned char **)&read);
    EXPECT_FLOAT_EQ(read[0], 320);
    EXPECT_FLOAT_EQ(read[1], 200);
    // A property that is not known is left out.
    CubeStage::setProperty(theStage(), "title", (unsigned char *)"x");
}

TEST(CubeStageTest, TheEventsAreLeftToTheViewer)
{
    XAnyEvent event;
    memset(&event, 0, sizeof(event));
    EXPECT_EQ(TestStage::eventHandler(theStage(), &event), 0);
}

TEST(CubeStageTest, TheStageRendersItsSets)
{
    CubeSet *set = new CubeSet;
    TestStage::update(theStage());
    EXPECT_GE(sets()->findChild(set->getRoot()), 0);
    delete set;
}

} // namespace
