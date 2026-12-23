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
#include <Engine/Graph/SignalGeneratorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SignalGeneratorNode construction
class TestSignalGeneratorNodeConstruction : public TestCase
{
public:
	TestSignalGeneratorNodeConstruction() : TestCase("SignalGeneratorNode construction") {}

	bool Run() override
	{
		SignalGeneratorNode* node = new SignalGeneratorNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode GetType
class TestSignalGeneratorNodeGetType : public TestCase
{
public:
	TestSignalGeneratorNodeGetType() : TestCase("SignalGeneratorNode GetType") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		bool passed = (node.GetType() == SignalGeneratorNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0023);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode GetReadableType
class TestSignalGeneratorNodeGetReadableType : public TestCase
{
public:
	TestSignalGeneratorNodeGetReadableType() : TestCase("SignalGeneratorNode GetReadableType") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Signal Generator") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode GetTypeUuid
class TestSignalGeneratorNodeGetTypeUuid : public TestCase
{
public:
	TestSignalGeneratorNodeGetTypeUuid() : TestCase("SignalGeneratorNode GetTypeUuid") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, SignalGeneratorNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode GetRuleName
class TestSignalGeneratorNodeGetRuleName : public TestCase
{
public:
	TestSignalGeneratorNodeGetRuleName() : TestCase("SignalGeneratorNode GetRuleName") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_SignalGenerator") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode GetColor
class TestSignalGeneratorNodeGetColor : public TestCase
{
public:
	TestSignalGeneratorNodeGetColor() : TestCase("SignalGeneratorNode GetColor") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode Clone
class TestSignalGeneratorNodeClone : public TestCase
{
public:
	TestSignalGeneratorNodeClone() : TestCase("SignalGeneratorNode Clone") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == SignalGeneratorNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode output port constant
class TestSignalGeneratorNodeOutputPort : public TestCase
{
public:
	TestSignalGeneratorNodeOutputPort() : TestCase("SignalGeneratorNode output port constant") {}

	bool Run() override
	{
		bool passed = (SignalGeneratorNode::OUTPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode signal type constants
class TestSignalGeneratorNodeSignalTypes : public TestCase
{
public:
	TestSignalGeneratorNodeSignalTypes() : TestCase("SignalGeneratorNode signal type constants") {}

	bool Run() override
	{
		bool passed = (SignalGeneratorNode::SIGNALTYPE_SINE == 0);
		passed = passed && (SignalGeneratorNode::SIGNALTYPE_SQUARE == 1);
		passed = passed && (SignalGeneratorNode::SIGNALTYPE_NOISE == 2);
		passed = passed && (SignalGeneratorNode::SIGNALTYPE_RAMP == 3);
		passed = passed && (SignalGeneratorNode::SIGNALTYPE_SAWTOOTH == 4);
		passed = passed && (SignalGeneratorNode::SIGNALTYPE_TRIANGLE == 5);
		passed = passed && (SignalGeneratorNode::SIGNALTYPE_BRAINWAVE == 6);
		passed = passed && (SignalGeneratorNode::NUM_SIGNALTYPES == 7);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode GetPaletteCategory
class TestSignalGeneratorNodeGetPaletteCategory : public TestCase
{
public:
	TestSignalGeneratorNodeGetPaletteCategory() : TestCase("SignalGeneratorNode GetPaletteCategory") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test SignalGeneratorNode GetNumSensors
class TestSignalGeneratorNodeGetNumSensors : public TestCase
{
public:
	TestSignalGeneratorNodeGetNumSensors() : TestCase("SignalGeneratorNode GetNumSensors") {}

	bool Run() override
	{
		SignalGeneratorNode node(nullptr);

		bool passed = (node.GetNumSensors() == 1);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SignalGeneratorNodeTest : public Test
{
public:
	SignalGeneratorNodeTest() : Test("Graph::SignalGeneratorNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestSignalGeneratorNodeConstruction());
		AddTest(*new TestSignalGeneratorNodeGetType());
		AddTest(*new TestSignalGeneratorNodeGetReadableType());
		AddTest(*new TestSignalGeneratorNodeGetTypeUuid());
		AddTest(*new TestSignalGeneratorNodeGetRuleName());
		AddTest(*new TestSignalGeneratorNodeGetColor());
		AddTest(*new TestSignalGeneratorNodeClone());
		AddTest(*new TestSignalGeneratorNodeOutputPort());
		AddTest(*new TestSignalGeneratorNodeSignalTypes());
		AddTest(*new TestSignalGeneratorNodeGetPaletteCategory());
		AddTest(*new TestSignalGeneratorNodeGetNumSensors());
	}
};

Test* GetSignalGeneratorNodeTest()
{
	static SignalGeneratorNodeTest test;
	return &test;
}
