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
#include <Engine/Graph/SwitchNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SwitchNode multiple constructions
class TestSwitchNodeExtMultipleConstructions : public TestCase
{
public:
	TestSwitchNodeExtMultipleConstructions() : TestCase("SwitchNode multiple constructions") {}

	bool Run() override
	{
		SwitchNode* node1 = new SwitchNode(nullptr);
		SwitchNode* node2 = new SwitchNode(nullptr);
		SwitchNode* node3 = new SwitchNode(nullptr);

		bool passed = (node1 != nullptr);
		passed = passed && (node2 != nullptr);
		passed = passed && (node3 != nullptr);
		passed = passed && (node1 != node2);
		passed = passed && (node2 != node3);

		delete node1;
		delete node2;
		delete node3;

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode TYPE_ID consistency
class TestSwitchNodeExtTypeIdConsistency : public TestCase
{
public:
	TestSwitchNodeExtTypeIdConsistency() : TestCase("SwitchNode TYPE_ID consistency") {}

	bool Run() override
	{
		SwitchNode node1(nullptr);
		SwitchNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == SwitchNode::TYPE_ID);
		passed = passed && (SwitchNode::TYPE_ID == 0x0058);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode port constants values
class TestSwitchNodeExtPortConstants : public TestCase
{
public:
	TestSwitchNodeExtPortConstants() : TestCase("SwitchNode port constants values") {}

	bool Run() override
	{
		bool passed = (SwitchNode::INPUTPORT_CONTROL == 0);
		passed = passed && (SwitchNode::INPUTPORT_SWITCHPORT0 == 1);
		passed = passed && (SwitchNode::INPUTPORT_SWITCHPORT1 == 2);
		passed = passed && (SwitchNode::OUTPUTPORT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode attribute constants values
class TestSwitchNodeExtAttributeConstants : public TestCase
{
public:
	TestSwitchNodeExtAttributeConstants() : TestCase("SwitchNode attribute constants values") {}

	bool Run() override
	{
		bool passed = (SwitchNode::ATTRIB_NUMINPUTPORTS == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode clone type preservation
class TestSwitchNodeExtCloneTypePreservation : public TestCase
{
public:
	TestSwitchNodeExtCloneTypePreservation() : TestCase("SwitchNode clone type preservation") {}

	bool Run() override
	{
		SwitchNode node(nullptr);
		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == node.GetType());
		passed = passed && (cloned->GetType() == SwitchNode::TYPE_ID);

		SwitchNode* clonedNode = static_cast<SwitchNode*>(cloned);
		passed = passed && (strcmp(clonedNode->GetReadableType(), node.GetReadableType()) == 0);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode color components
class TestSwitchNodeExtColorComponents : public TestCase
{
public:
	TestSwitchNodeExtColorComponents() : TestCase("SwitchNode color components") {}

	bool Run() override
	{
		SwitchNode node(nullptr);
		Color color = node.GetColor();

		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);
		passed = passed && (color.a >= 0.0f && color.a <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode readable type content
class TestSwitchNodeExtReadableTypeContent : public TestCase
{
public:
	TestSwitchNodeExtReadableTypeContent() : TestCase("SwitchNode readable type content") {}

	bool Run() override
	{
		SwitchNode node(nullptr);
		const char* readableType = node.GetReadableType();

		bool passed = (readableType != nullptr);
		passed = passed && (strlen(readableType) > 0);
		passed = passed && (strcmp(readableType, "Switch") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode rule name format
class TestSwitchNodeExtRuleNameFormat : public TestCase
{
public:
	TestSwitchNodeExtRuleNameFormat() : TestCase("SwitchNode rule name format") {}

	bool Run() override
	{
		SwitchNode node(nullptr);
		const char* ruleName = node.GetRuleName();

		bool passed = (ruleName != nullptr);
		passed = passed && (strlen(ruleName) > 0);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);
		passed = passed && (strcmp(ruleName, "NODE_Switch") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode UUID validity
class TestSwitchNodeExtUuidValidity : public TestCase
{
public:
	TestSwitchNodeExtUuidValidity() : TestCase("SwitchNode UUID validity") {}

	bool Run() override
	{
		SwitchNode node(nullptr);
		const char* uuid = node.GetTypeUuid();

		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);

		int dashCount = 0;
		for (size_t i = 0; uuid[i] != '\0'; i++)
		{
			if (uuid[i] == '-') dashCount++;
		}
		passed = passed && (dashCount == 4);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode base type
class TestSwitchNodeExtBaseType : public TestCase
{
public:
	TestSwitchNodeExtBaseType() : TestCase("SwitchNode base type") {}

	bool Run() override
	{
		SwitchNode node(nullptr);

		SPNode* spNode = dynamic_cast<SPNode*>(&node);
		GraphObject* graphObject = dynamic_cast<GraphObject*>(&node);

		bool passed = (spNode != nullptr);
		passed = passed && (graphObject != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode static UUID consistency
class TestSwitchNodeExtStaticUuidConsistency : public TestCase
{
public:
	TestSwitchNodeExtStaticUuidConsistency() : TestCase("SwitchNode static UUID consistency") {}

	bool Run() override
	{
		SwitchNode node(nullptr);
		const char* instanceUuid = node.GetTypeUuid();
		const char* staticUuid = SwitchNode::Uuid();

		bool passed = (strcmp(instanceUuid, staticUuid) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode rapid clones
class TestSwitchNodeExtRapidClones : public TestCase
{
public:
	TestSwitchNodeExtRapidClones() : TestCase("SwitchNode rapid clones") {}

	bool Run() override
	{
		SwitchNode node(nullptr);

		const int numClones = 10;
		GraphObject* clones[numClones];
		bool passed = true;

		for (int i = 0; i < numClones; i++)
		{
			clones[i] = node.Clone(nullptr);
			passed = passed && (clones[i] != nullptr);
			passed = passed && (clones[i]->GetType() == SwitchNode::TYPE_ID);
		}

		for (int i = 0; i < numClones; i++)
		{
			delete clones[i];
		}

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode palette category
class TestSwitchNodeExtPaletteCategory : public TestCase
{
public:
	TestSwitchNodeExtPaletteCategory() : TestCase("SwitchNode palette category") {}

	bool Run() override
	{
		SwitchNode node(nullptr);
		uint32 category = node.GetPaletteCategory();

		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode color consistency
class TestSwitchNodeExtColorConsistency : public TestCase
{
public:
	TestSwitchNodeExtColorConsistency() : TestCase("SwitchNode color consistency") {}

	bool Run() override
	{
		SwitchNode node1(nullptr);
		SwitchNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (color1.r == color2.r);
		passed = passed && (color1.g == color2.g);
		passed = passed && (color1.b == color2.b);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode switch port constants
class TestSwitchNodeExtSwitchPortConstants : public TestCase
{
public:
	TestSwitchNodeExtSwitchPortConstants() : TestCase("SwitchNode switch port constants") {}

	bool Run() override
	{
		bool passed = (SwitchNode::INPUTPORT_SWITCHPORT0 == 1);
		passed = passed && (SwitchNode::INPUTPORT_SWITCHPORT1 == 2);
		passed = passed && (SwitchNode::INPUTPORT_SWITCHPORT1 > SwitchNode::INPUTPORT_SWITCHPORT0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SwitchNodeExtendedTest : public Test
{
public:
	SwitchNodeExtendedTest() : Test("Graph::SwitchNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestSwitchNodeExtMultipleConstructions());
		AddTest(*new TestSwitchNodeExtTypeIdConsistency());
		AddTest(*new TestSwitchNodeExtPortConstants());
		AddTest(*new TestSwitchNodeExtAttributeConstants());
		AddTest(*new TestSwitchNodeExtCloneTypePreservation());
		AddTest(*new TestSwitchNodeExtColorComponents());
		AddTest(*new TestSwitchNodeExtReadableTypeContent());
		AddTest(*new TestSwitchNodeExtRuleNameFormat());
		AddTest(*new TestSwitchNodeExtUuidValidity());
		AddTest(*new TestSwitchNodeExtBaseType());
		AddTest(*new TestSwitchNodeExtStaticUuidConsistency());
		AddTest(*new TestSwitchNodeExtRapidClones());
		AddTest(*new TestSwitchNodeExtPaletteCategory());
		AddTest(*new TestSwitchNodeExtColorConsistency());
		AddTest(*new TestSwitchNodeExtSwitchPortConstants());
	}
};

Test* GetSwitchNodeExtendedTest()
{
	static SwitchNodeExtendedTest test;
	return &test;
}
