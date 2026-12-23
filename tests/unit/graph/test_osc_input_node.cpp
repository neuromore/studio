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
#include <Engine/Graph/OscInputNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test OscInputNode construction
class TestOscInputNodeConstruction : public TestCase
{
public:
	TestOscInputNodeConstruction() : TestCase("OscInputNode construction") {}

	bool Run() override
	{
		OscInputNode* node = new OscInputNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode GetType
class TestOscInputNodeGetType : public TestCase
{
public:
	TestOscInputNodeGetType() : TestCase("OscInputNode GetType") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		bool passed = (node.GetType() == OscInputNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0022);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode GetReadableType
class TestOscInputNodeGetReadableType : public TestCase
{
public:
	TestOscInputNodeGetReadableType() : TestCase("OscInputNode GetReadableType") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "OSC Input") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode GetTypeUuid
class TestOscInputNodeGetTypeUuid : public TestCase
{
public:
	TestOscInputNodeGetTypeUuid() : TestCase("OscInputNode GetTypeUuid") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, OscInputNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode GetRuleName
class TestOscInputNodeGetRuleName : public TestCase
{
public:
	TestOscInputNodeGetRuleName() : TestCase("OscInputNode GetRuleName") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_OscInput") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode GetColor
class TestOscInputNodeGetColor : public TestCase
{
public:
	TestOscInputNodeGetColor() : TestCase("OscInputNode GetColor") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode Clone
class TestOscInputNodeClone : public TestCase
{
public:
	TestOscInputNodeClone() : TestCase("OscInputNode Clone") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == OscInputNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode attribute constants
class TestOscInputNodeAttributeConstants : public TestCase
{
public:
	TestOscInputNodeAttributeConstants() : TestCase("OscInputNode attribute constants") {}

	bool Run() override
	{
		// Attributes are offset from NUM_INPUTNODEATTRIBUTES
		bool passed = (OscInputNode::ATTRIB_SAMPLERATE > OscInputNode::ATTRIB_OSCADDRESS);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode port constants
class TestOscInputNodePortConstants : public TestCase
{
public:
	TestOscInputNodePortConstants() : TestCase("OscInputNode port constants") {}

	bool Run() override
	{
		bool passed = (OscInputNode::OUTPUTPORT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode GetPaletteCategory
class TestOscInputNodeGetPaletteCategory : public TestCase
{
public:
	TestOscInputNodeGetPaletteCategory() : TestCase("OscInputNode GetPaletteCategory") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class OscInputNodeTest : public Test
{
public:
	OscInputNodeTest() : Test("Graph::OscInputNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestOscInputNodeConstruction());
		AddTest(*new TestOscInputNodeGetType());
		AddTest(*new TestOscInputNodeGetReadableType());
		AddTest(*new TestOscInputNodeGetTypeUuid());
		AddTest(*new TestOscInputNodeGetRuleName());
		AddTest(*new TestOscInputNodeGetColor());
		AddTest(*new TestOscInputNodeClone());
		AddTest(*new TestOscInputNodeAttributeConstants());
		AddTest(*new TestOscInputNodePortConstants());
		AddTest(*new TestOscInputNodeGetPaletteCategory());
	}
};

Test* GetOscInputNodeTest()
{
	static OscInputNodeTest test;
	return &test;
}
