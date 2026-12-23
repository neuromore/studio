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
#include <Engine/Graph/HrvNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test HrvNode multiple constructions
class TestHrvNodeExtMultipleConstructions : public TestCase
{
public:
	TestHrvNodeExtMultipleConstructions() : TestCase("HrvNode multiple constructions") {}

	bool Run() override
	{
		HrvNode* node1 = new HrvNode(nullptr);
		HrvNode* node2 = new HrvNode(nullptr);
		HrvNode* node3 = new HrvNode(nullptr);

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

// Test HrvNode TYPE_ID consistency
class TestHrvNodeExtTypeIdConsistency : public TestCase
{
public:
	TestHrvNodeExtTypeIdConsistency() : TestCase("HrvNode TYPE_ID consistency") {}

	bool Run() override
	{
		HrvNode node1(nullptr);
		HrvNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == HrvNode::TYPE_ID);
		passed = passed && (HrvNode::TYPE_ID == 0x0039);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode port constants values
class TestHrvNodeExtPortConstants : public TestCase
{
public:
	TestHrvNodeExtPortConstants() : TestCase("HrvNode port constants values") {}

	bool Run() override
	{
		bool passed = (HrvNode::INPUTPORT_CHANNEL == 0);
		passed = passed && (HrvNode::OUTPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode attribute constants values
class TestHrvNodeExtAttributeConstants : public TestCase
{
public:
	TestHrvNodeExtAttributeConstants() : TestCase("HrvNode attribute constants values") {}

	bool Run() override
	{
		bool passed = (HrvNode::ATTRIB_METHOD == 0);
		passed = passed && (HrvNode::ATTRIB_NUM_RR_INTERVALS == 1);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode clone type preservation
class TestHrvNodeExtCloneTypePreservation : public TestCase
{
public:
	TestHrvNodeExtCloneTypePreservation() : TestCase("HrvNode clone type preservation") {}

	bool Run() override
	{
		HrvNode node(nullptr);
		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == node.GetType());
		passed = passed && (cloned->GetType() == HrvNode::TYPE_ID);

		HrvNode* clonedNode = static_cast<HrvNode*>(cloned);
		passed = passed && (strcmp(clonedNode->GetReadableType(), node.GetReadableType()) == 0);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode color components
class TestHrvNodeExtColorComponents : public TestCase
{
public:
	TestHrvNodeExtColorComponents() : TestCase("HrvNode color components") {}

	bool Run() override
	{
		HrvNode node(nullptr);
		Color color = node.GetColor();

		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);
		passed = passed && (color.a >= 0.0f && color.a <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode readable type content
class TestHrvNodeExtReadableTypeContent : public TestCase
{
public:
	TestHrvNodeExtReadableTypeContent() : TestCase("HrvNode readable type content") {}

	bool Run() override
	{
		HrvNode node(nullptr);
		const char* readableType = node.GetReadableType();

		bool passed = (readableType != nullptr);
		passed = passed && (strlen(readableType) > 0);
		passed = passed && (strcmp(readableType, "HRV") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode rule name format
class TestHrvNodeExtRuleNameFormat : public TestCase
{
public:
	TestHrvNodeExtRuleNameFormat() : TestCase("HrvNode rule name format") {}

	bool Run() override
	{
		HrvNode node(nullptr);
		const char* ruleName = node.GetRuleName();

		bool passed = (ruleName != nullptr);
		passed = passed && (strlen(ruleName) > 0);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);
		passed = passed && (strcmp(ruleName, "NODE_HrvAnalysis") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode UUID validity
class TestHrvNodeExtUuidValidity : public TestCase
{
public:
	TestHrvNodeExtUuidValidity() : TestCase("HrvNode UUID validity") {}

	bool Run() override
	{
		HrvNode node(nullptr);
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

// Test HrvNode base type
class TestHrvNodeExtBaseType : public TestCase
{
public:
	TestHrvNodeExtBaseType() : TestCase("HrvNode base type") {}

	bool Run() override
	{
		HrvNode node(nullptr);

		SPNode* spNode = dynamic_cast<SPNode*>(&node);
		GraphObject* graphObject = dynamic_cast<GraphObject*>(&node);

		bool passed = (spNode != nullptr);
		passed = passed && (graphObject != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode static UUID consistency
class TestHrvNodeExtStaticUuidConsistency : public TestCase
{
public:
	TestHrvNodeExtStaticUuidConsistency() : TestCase("HrvNode static UUID consistency") {}

	bool Run() override
	{
		HrvNode node(nullptr);
		const char* instanceUuid = node.GetTypeUuid();
		const char* staticUuid = HrvNode::Uuid();

		bool passed = (strcmp(instanceUuid, staticUuid) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode rapid clones
class TestHrvNodeExtRapidClones : public TestCase
{
public:
	TestHrvNodeExtRapidClones() : TestCase("HrvNode rapid clones") {}

	bool Run() override
	{
		HrvNode node(nullptr);

		const int numClones = 10;
		GraphObject* clones[numClones];
		bool passed = true;

		for (int i = 0; i < numClones; i++)
		{
			clones[i] = node.Clone(nullptr);
			passed = passed && (clones[i] != nullptr);
			passed = passed && (clones[i]->GetType() == HrvNode::TYPE_ID);
		}

		for (int i = 0; i < numClones; i++)
		{
			delete clones[i];
		}

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode palette category
class TestHrvNodeExtPaletteCategory : public TestCase
{
public:
	TestHrvNodeExtPaletteCategory() : TestCase("HrvNode palette category") {}

	bool Run() override
	{
		HrvNode node(nullptr);
		uint32 category = node.GetPaletteCategory();

		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode color consistency
class TestHrvNodeExtColorConsistency : public TestCase
{
public:
	TestHrvNodeExtColorConsistency() : TestCase("HrvNode color consistency") {}

	bool Run() override
	{
		HrvNode node1(nullptr);
		HrvNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (color1.r == color2.r);
		passed = passed && (color1.g == color2.g);
		passed = passed && (color1.b == color2.b);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode attribute count
class TestHrvNodeExtAttributeCount : public TestCase
{
public:
	TestHrvNodeExtAttributeCount() : TestCase("HrvNode attribute count") {}

	bool Run() override
	{
		// HrvNode has 2 attributes (indices 0-1)
		bool passed = (HrvNode::ATTRIB_NUM_RR_INTERVALS == 1);
		passed = passed && (HrvNode::ATTRIB_METHOD == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class HrvNodeExtendedTest : public Test
{
public:
	HrvNodeExtendedTest() : Test("Graph::HrvNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestHrvNodeExtMultipleConstructions());
		AddTest(*new TestHrvNodeExtTypeIdConsistency());
		AddTest(*new TestHrvNodeExtPortConstants());
		AddTest(*new TestHrvNodeExtAttributeConstants());
		AddTest(*new TestHrvNodeExtCloneTypePreservation());
		AddTest(*new TestHrvNodeExtColorComponents());
		AddTest(*new TestHrvNodeExtReadableTypeContent());
		AddTest(*new TestHrvNodeExtRuleNameFormat());
		AddTest(*new TestHrvNodeExtUuidValidity());
		AddTest(*new TestHrvNodeExtBaseType());
		AddTest(*new TestHrvNodeExtStaticUuidConsistency());
		AddTest(*new TestHrvNodeExtRapidClones());
		AddTest(*new TestHrvNodeExtPaletteCategory());
		AddTest(*new TestHrvNodeExtColorConsistency());
		AddTest(*new TestHrvNodeExtAttributeCount());
	}
};

Test* GetHrvNodeExtendedTest()
{
	static HrvNodeExtendedTest test;
	return &test;
}
