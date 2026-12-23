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
#include <Engine/Graph/VolumeControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test VolumeControlNode multiple constructions
class TestVolumeControlNodeMultipleConstruction : public TestCase
{
public:
	TestVolumeControlNodeMultipleConstruction() : TestCase("VolumeControlNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			VolumeControlNode* node = new VolumeControlNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != VolumeControlNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode TYPE_ID consistency
class TestVolumeControlNodeTypeIdConsistency : public TestCase
{
public:
	TestVolumeControlNodeTypeIdConsistency() : TestCase("VolumeControlNode TYPE_ID consistency") {}

	bool Run() override
	{
		VolumeControlNode node1(nullptr);
		VolumeControlNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == VolumeControlNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode input port constant
class TestVolumeControlNodeInputPortConstant : public TestCase
{
public:
	TestVolumeControlNodeInputPortConstant() : TestCase("VolumeControlNode input port constant") {}

	bool Run() override
	{
		bool passed = (VolumeControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode clone type preservation
class TestVolumeControlNodeCloneTypePreservation : public TestCase
{
public:
	TestVolumeControlNodeCloneTypePreservation() : TestCase("VolumeControlNode clone type preservation") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != VolumeControlNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode color components
class TestVolumeControlNodeColorComponents : public TestCase
{
public:
	TestVolumeControlNodeColorComponents() : TestCase("VolumeControlNode color components") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode readable type content
class TestVolumeControlNodeReadableTypeContent : public TestCase
{
public:
	TestVolumeControlNodeReadableTypeContent() : TestCase("VolumeControlNode readable type content") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Volume Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode rule name format
class TestVolumeControlNodeRuleNameFormat : public TestCase
{
public:
	TestVolumeControlNodeRuleNameFormat() : TestCase("VolumeControlNode rule name format") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode UUID validity
class TestVolumeControlNodeUuidValidity : public TestCase
{
public:
	TestVolumeControlNodeUuidValidity() : TestCase("VolumeControlNode UUID validity") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode base type
class TestVolumeControlNodeBaseType : public TestCase
{
public:
	TestVolumeControlNodeBaseType() : TestCase("VolumeControlNode base type") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode static UUID consistency
class TestVolumeControlNodeStaticUuidConsistency : public TestCase
{
public:
	TestVolumeControlNodeStaticUuidConsistency() : TestCase("VolumeControlNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = VolumeControlNode::Uuid();
		const char* uuid2 = VolumeControlNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode palette category
class TestVolumeControlNodePaletteCategory : public TestCase
{
public:
	TestVolumeControlNodePaletteCategory() : TestCase("VolumeControlNode palette category") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode color consistency
class TestVolumeControlNodeColorConsistency : public TestCase
{
public:
	TestVolumeControlNodeColorConsistency() : TestCase("VolumeControlNode color consistency") {}

	bool Run() override
	{
		VolumeControlNode node1(nullptr);
		VolumeControlNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode rapid clones
class TestVolumeControlNodeRapidClones : public TestCase
{
public:
	TestVolumeControlNodeRapidClones() : TestCase("VolumeControlNode rapid clones") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 20; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned == nullptr)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode heap allocation
class TestVolumeControlNodeHeapAllocation : public TestCase
{
public:
	TestVolumeControlNodeHeapAllocation() : TestCase("VolumeControlNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			VolumeControlNode* node = new VolumeControlNode(nullptr);
			if (node->GetType() != VolumeControlNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode TYPE_ID value
class TestVolumeControlNodeTypeIdValue : public TestCase
{
public:
	TestVolumeControlNodeTypeIdValue() : TestCase("VolumeControlNode TYPE_ID value") {}

	bool Run() override
	{
		bool passed = (VolumeControlNode::TYPE_ID == 0x0060);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class VolumeControlNodeExtendedTest : public Test
{
public:
	VolumeControlNodeExtendedTest() : Test("Graph::VolumeControlNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestVolumeControlNodeMultipleConstruction());
		AddTest(*new TestVolumeControlNodeTypeIdConsistency());
		AddTest(*new TestVolumeControlNodeInputPortConstant());
		AddTest(*new TestVolumeControlNodeCloneTypePreservation());
		AddTest(*new TestVolumeControlNodeColorComponents());
		AddTest(*new TestVolumeControlNodeReadableTypeContent());
		AddTest(*new TestVolumeControlNodeRuleNameFormat());
		AddTest(*new TestVolumeControlNodeUuidValidity());
		AddTest(*new TestVolumeControlNodeBaseType());
		AddTest(*new TestVolumeControlNodeStaticUuidConsistency());
		AddTest(*new TestVolumeControlNodePaletteCategory());
		AddTest(*new TestVolumeControlNodeColorConsistency());
		AddTest(*new TestVolumeControlNodeRapidClones());
		AddTest(*new TestVolumeControlNodeHeapAllocation());
		AddTest(*new TestVolumeControlNodeTypeIdValue());
	}
};

Test* GetVolumeControlNodeExtendedTest()
{
	static VolumeControlNodeExtendedTest test;
	return &test;
}
