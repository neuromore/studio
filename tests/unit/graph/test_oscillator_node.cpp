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
#include <Engine/Graph/OscillatorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test OscillatorNode construction
class TestOscillatorNodeConstruction : public TestCase
{
public:
	TestOscillatorNodeConstruction() : TestCase("OscillatorNode construction") {}

	bool Run() override
	{
		OscillatorNode* node = new OscillatorNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode GetType
class TestOscillatorNodeGetType : public TestCase
{
public:
	TestOscillatorNodeGetType() : TestCase("OscillatorNode GetType") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		bool passed = (node.GetType() == OscillatorNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0048);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode GetReadableType
class TestOscillatorNodeGetReadableType : public TestCase
{
public:
	TestOscillatorNodeGetReadableType() : TestCase("OscillatorNode GetReadableType") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Oscillator") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode GetTypeUuid
class TestOscillatorNodeGetTypeUuid : public TestCase
{
public:
	TestOscillatorNodeGetTypeUuid() : TestCase("OscillatorNode GetTypeUuid") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, OscillatorNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode GetRuleName
class TestOscillatorNodeGetRuleName : public TestCase
{
public:
	TestOscillatorNodeGetRuleName() : TestCase("OscillatorNode GetRuleName") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Oscillator") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode GetColor
class TestOscillatorNodeGetColor : public TestCase
{
public:
	TestOscillatorNodeGetColor() : TestCase("OscillatorNode GetColor") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode Clone
class TestOscillatorNodeClone : public TestCase
{
public:
	TestOscillatorNodeClone() : TestCase("OscillatorNode Clone") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == OscillatorNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode port constants
class TestOscillatorNodePortConstants : public TestCase
{
public:
	TestOscillatorNodePortConstants() : TestCase("OscillatorNode port constants") {}

	bool Run() override
	{
		bool passed = (OscillatorNode::INPUTPORT_AMPLITUDE == 0);
		passed = passed && (OscillatorNode::INPUTPORT_FREQUENCY == 1);
		passed = passed && (OscillatorNode::INPUTPORT_PHASE == 2);
		passed = passed && (OscillatorNode::OUTPUTPORT_SIGNAL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode attribute constants
class TestOscillatorNodeAttributeConstants : public TestCase
{
public:
	TestOscillatorNodeAttributeConstants() : TestCase("OscillatorNode attribute constants") {}

	bool Run() override
	{
		bool passed = (OscillatorNode::ATTRIB_SAMPLERATE == 0);
		passed = passed && (OscillatorNode::ATTRIB_WAVEFORM == 1);
		passed = passed && (OscillatorNode::ATTRIB_DEFAULT_AMPLITUDE == 2);
		passed = passed && (OscillatorNode::ATTRIB_DEFAULT_FREQUENCY == 3);
		passed = passed && (OscillatorNode::ATTRIB_DEFAULT_PHASE == 4);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode GetPaletteCategory
class TestOscillatorNodeGetPaletteCategory : public TestCase
{
public:
	TestOscillatorNodeGetPaletteCategory() : TestCase("OscillatorNode GetPaletteCategory") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class OscillatorNodeTest : public Test
{
public:
	OscillatorNodeTest() : Test("Graph::OscillatorNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestOscillatorNodeConstruction());
		AddTest(*new TestOscillatorNodeGetType());
		AddTest(*new TestOscillatorNodeGetReadableType());
		AddTest(*new TestOscillatorNodeGetTypeUuid());
		AddTest(*new TestOscillatorNodeGetRuleName());
		AddTest(*new TestOscillatorNodeGetColor());
		AddTest(*new TestOscillatorNodeClone());
		AddTest(*new TestOscillatorNodePortConstants());
		AddTest(*new TestOscillatorNodeAttributeConstants());
		AddTest(*new TestOscillatorNodeGetPaletteCategory());
	}
};

Test* GetOscillatorNodeTest()
{
	static OscillatorNodeTest test;
	return &test;
}
