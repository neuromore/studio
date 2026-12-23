/****************************************************************************
**
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** This file may be used under the terms of the neuromore
** Public License version 1 as published by neuromore co with exceptions as
** appearing in the file neuromore-class-exception.md included in the
** packaging of this file. Please review the following information to
** ensure the neuromore Public License requirements will be met:
** https://neuromore.com/npl
**
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Graph/Classifier.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test Classifier construction
class TestClassifierConstruction : public TestCase
{
public:
	TestClassifierConstruction() : TestCase("Classifier construction") {}

	bool Run() override
	{
		Classifier* classifier = new Classifier(nullptr);

		bool passed = (classifier != nullptr);

		delete classifier;

		mPassed = passed;
		return passed;
	}
};

// Test Classifier GetType
class TestClassifierGetType : public TestCase
{
public:
	TestClassifierGetType() : TestCase("Classifier GetType") {}

	bool Run() override
	{
		Classifier classifier(nullptr);

		bool passed = (classifier.GetType() == Classifier::TYPE_ID);
		passed = passed && (classifier.GetType() == 0x1001);

		mPassed = passed;
		return passed;
	}
};

// Test Classifier GetReadableType
class TestClassifierGetReadableType : public TestCase
{
public:
	TestClassifierGetReadableType() : TestCase("Classifier GetReadableType") {}

	bool Run() override
	{
		Classifier classifier(nullptr);

		bool passed = (strcmp(classifier.GetReadableType(), "Classifier") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Classifier GetTypeUuid
class TestClassifierGetTypeUuid : public TestCase
{
public:
	TestClassifierGetTypeUuid() : TestCase("Classifier GetTypeUuid") {}

	bool Run() override
	{
		Classifier classifier(nullptr);

		const char* uuid = classifier.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test Classifier Clone
class TestClassifierClone : public TestCase
{
public:
	TestClassifierClone() : TestCase("Classifier Clone") {}

	bool Run() override
	{
		Classifier classifier(nullptr);

		GraphObject* cloned = classifier.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == Classifier::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test Classifier attribute constants
class TestClassifierAttributeConstants : public TestCase
{
public:
	TestClassifierAttributeConstants() : TestCase("Classifier attribute constants") {}

	bool Run() override
	{
		bool passed = (Classifier::ATTRIB_INITTIME == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Classifier initial node counts
class TestClassifierInitialNodeCounts : public TestCase
{
public:
	TestClassifierInitialNodeCounts() : TestCase("Classifier initial node counts") {}

	bool Run() override
	{
		Classifier classifier(nullptr);

		bool passed = (classifier.GetNumInputNodes() == 0);
		passed = passed && (classifier.GetNumOutputNodes() == 0);
		passed = passed && (classifier.GetNumDeviceInputNodes() == 0);
		passed = passed && (classifier.GetNumFeedbackNodes() == 0);
		passed = passed && (classifier.GetNumCustomFeedbackNodes() == 0);
		passed = passed && (classifier.GetNumPointsNodes() == 0);
		passed = passed && (classifier.GetNumViewNodes() == 0);
		passed = passed && (classifier.GetNumLoretaNodes() == 0);
		passed = passed && (classifier.GetNumAnnotationNodes() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Classifier default init time
class TestClassifierDefaultInitTime : public TestCase
{
public:
	TestClassifierDefaultInitTime() : TestCase("Classifier default init time") {}

	bool Run() override
	{
		bool passed = (Classifier::DEFAULTINITTIME == 0.0);

		mPassed = passed;
		return passed;
	}
};

// A paused classifier has to report itself as paused so nodes that adapt over time, such
// as the auto threshold, can hold their state for the duration of the pause. Pause() used
// to set a flag that nothing ever read, which made pausing a no-op for those nodes.
class TestClassifierPauseState : public TestCase
{
public:
	TestClassifierPauseState() : TestCase("Classifier pause state") {}

	bool Run() override
	{
		Classifier* classifier = new Classifier(nullptr);

		bool passed = true;

		// a fresh classifier is running
		passed &= (classifier->IsPaused() == false);

		classifier->Pause();
		passed &= (classifier->IsPaused() == true);

		// pausing twice keeps it paused
		classifier->Pause();
		passed &= (classifier->IsPaused() == true);

		classifier->Continue();
		passed &= (classifier->IsPaused() == false);

		// and resuming twice keeps it running
		classifier->Continue();
		passed &= (classifier->IsPaused() == false);

		// the base Graph reports not paused, so nodes in a graph that cannot pause are
		// never told to freeze
		Graph* asGraph = classifier;
		classifier->Pause();
		passed &= (asGraph->IsPaused() == true);

		delete classifier;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ClassifierTest : public Test
{
public:
	ClassifierTest() : Test("Graph::Classifier Tests") {}

	void Setup() override
	{
		AddTest(*new TestClassifierConstruction());
		AddTest(*new TestClassifierGetType());
		AddTest(*new TestClassifierGetReadableType());
		AddTest(*new TestClassifierGetTypeUuid());
		AddTest(*new TestClassifierClone());
		AddTest(*new TestClassifierAttributeConstants());
		AddTest(*new TestClassifierInitialNodeCounts());
		AddTest(*new TestClassifierDefaultInitTime());
		AddTest(*new TestClassifierPauseState());
	}
};

Test* GetClassifierTest()
{
	static ClassifierTest test;
	return &test;
}
