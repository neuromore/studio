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
#include <Engine/Graph/OscOutputNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test OscOutputNode construction
class TestOscOutputNodeConstruction : public TestCase
{
public:
	TestOscOutputNodeConstruction() : TestCase("OscOutputNode construction") {}

	bool Run() override
	{
		OscOutputNode* node = new OscOutputNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode GetType
class TestOscOutputNodeGetType : public TestCase
{
public:
	TestOscOutputNodeGetType() : TestCase("OscOutputNode GetType") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		bool passed = (node.GetType() == OscOutputNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0035);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode GetReadableType
class TestOscOutputNodeGetReadableType : public TestCase
{
public:
	TestOscOutputNodeGetReadableType() : TestCase("OscOutputNode GetReadableType") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "OSC Output") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode GetTypeUuid
class TestOscOutputNodeGetTypeUuid : public TestCase
{
public:
	TestOscOutputNodeGetTypeUuid() : TestCase("OscOutputNode GetTypeUuid") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, OscOutputNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode GetRuleName
class TestOscOutputNodeGetRuleName : public TestCase
{
public:
	TestOscOutputNodeGetRuleName() : TestCase("OscOutputNode GetRuleName") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_OscOutput") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode GetColor
class TestOscOutputNodeGetColor : public TestCase
{
public:
	TestOscOutputNodeGetColor() : TestCase("OscOutputNode GetColor") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode Clone
class TestOscOutputNodeClone : public TestCase
{
public:
	TestOscOutputNodeClone() : TestCase("OscOutputNode Clone") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == OscOutputNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode attribute constants
class TestOscOutputNodeAttributeConstants : public TestCase
{
public:
	TestOscOutputNodeAttributeConstants() : TestCase("OscOutputNode attribute constants") {}

	bool Run() override
	{
		// ATTRIB_OSCADDRESS is offset from NUM_BASEATTRIBUTES
		bool passed = (OscOutputNode::ATTRIB_OSCADDRESS >= 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode port constants
class TestOscOutputNodePortConstants : public TestCase
{
public:
	TestOscOutputNodePortConstants() : TestCase("OscOutputNode port constants") {}

	bool Run() override
	{
		bool passed = (OscOutputNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode GetPaletteCategory
class TestOscOutputNodeGetPaletteCategory : public TestCase
{
public:
	TestOscOutputNodeGetPaletteCategory() : TestCase("OscOutputNode GetPaletteCategory") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class OscOutputNodeTest : public Test
{
public:
	OscOutputNodeTest() : Test("Graph::OscOutputNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestOscOutputNodeConstruction());
		AddTest(*new TestOscOutputNodeGetType());
		AddTest(*new TestOscOutputNodeGetReadableType());
		AddTest(*new TestOscOutputNodeGetTypeUuid());
		AddTest(*new TestOscOutputNodeGetRuleName());
		AddTest(*new TestOscOutputNodeGetColor());
		AddTest(*new TestOscOutputNodeClone());
		AddTest(*new TestOscOutputNodeAttributeConstants());
		AddTest(*new TestOscOutputNodePortConstants());
		AddTest(*new TestOscOutputNodeGetPaletteCategory());
	}
};

Test* GetOscOutputNodeTest()
{
	static OscOutputNodeTest test;
	return &test;
}
