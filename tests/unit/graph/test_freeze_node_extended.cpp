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
#include <Engine/Graph/FreezeNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test FreezeNode multiple constructions
class TestFreezeNodeExtMultipleConstructions : public TestCase
{
public:
	TestFreezeNodeExtMultipleConstructions() : TestCase("FreezeNode multiple constructions") {}

	bool Run() override
	{
		FreezeNode* node1 = new FreezeNode(nullptr);
		FreezeNode* node2 = new FreezeNode(nullptr);
		FreezeNode* node3 = new FreezeNode(nullptr);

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

// Test FreezeNode TYPE_ID consistency
class TestFreezeNodeExtTypeIdConsistency : public TestCase
{
public:
	TestFreezeNodeExtTypeIdConsistency() : TestCase("FreezeNode TYPE_ID consistency") {}

	bool Run() override
	{
		FreezeNode node1(nullptr);
		FreezeNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == FreezeNode::TYPE_ID);
		passed = passed && (FreezeNode::TYPE_ID == 0x0030);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode port constants values
class TestFreezeNodeExtPortConstants : public TestCase
{
public:
	TestFreezeNodeExtPortConstants() : TestCase("FreezeNode port constants values") {}

	bool Run() override
	{
		bool passed = (FreezeNode::INPUTPORT_VALUE == 0);
		passed = passed && (FreezeNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode attribute constants values
class TestFreezeNodeExtAttributeConstants : public TestCase
{
public:
	TestFreezeNodeExtAttributeConstants() : TestCase("FreezeNode attribute constants values") {}

	bool Run() override
	{
		bool passed = (FreezeNode::ATTRIB_DELAY_TYPE == 0);
		passed = passed && (FreezeNode::ATTRIB_DELAY_DURATION == 1);
		passed = passed && (FreezeNode::ATTRIB_DELAY_NUMSAMPLES == 2);
		passed = passed && (FreezeNode::ATTRIB_PASSTHROUGH == 3);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode clone type preservation
class TestFreezeNodeExtCloneTypePreservation : public TestCase
{
public:
	TestFreezeNodeExtCloneTypePreservation() : TestCase("FreezeNode clone type preservation") {}

	bool Run() override
	{
		FreezeNode node(nullptr);
		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == node.GetType());
		passed = passed && (cloned->GetType() == FreezeNode::TYPE_ID);

		FreezeNode* clonedNode = static_cast<FreezeNode*>(cloned);
		passed = passed && (strcmp(clonedNode->GetReadableType(), node.GetReadableType()) == 0);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode color components
class TestFreezeNodeExtColorComponents : public TestCase
{
public:
	TestFreezeNodeExtColorComponents() : TestCase("FreezeNode color components") {}

	bool Run() override
	{
		FreezeNode node(nullptr);
		Color color = node.GetColor();

		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);
		passed = passed && (color.a >= 0.0f && color.a <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode readable type content
class TestFreezeNodeExtReadableTypeContent : public TestCase
{
public:
	TestFreezeNodeExtReadableTypeContent() : TestCase("FreezeNode readable type content") {}

	bool Run() override
	{
		FreezeNode node(nullptr);
		const char* readableType = node.GetReadableType();

		bool passed = (readableType != nullptr);
		passed = passed && (strlen(readableType) > 0);
		passed = passed && (strcmp(readableType, "Freeze") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode rule name format
class TestFreezeNodeExtRuleNameFormat : public TestCase
{
public:
	TestFreezeNodeExtRuleNameFormat() : TestCase("FreezeNode rule name format") {}

	bool Run() override
	{
		FreezeNode node(nullptr);
		const char* ruleName = node.GetRuleName();

		bool passed = (ruleName != nullptr);
		passed = passed && (strlen(ruleName) > 0);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);
		passed = passed && (strcmp(ruleName, "NODE_Freeze") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode UUID validity
class TestFreezeNodeExtUuidValidity : public TestCase
{
public:
	TestFreezeNodeExtUuidValidity() : TestCase("FreezeNode UUID validity") {}

	bool Run() override
	{
		FreezeNode node(nullptr);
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

// Test FreezeNode base type
class TestFreezeNodeExtBaseType : public TestCase
{
public:
	TestFreezeNodeExtBaseType() : TestCase("FreezeNode base type") {}

	bool Run() override
	{
		FreezeNode node(nullptr);

		SPNode* spNode = dynamic_cast<SPNode*>(&node);
		GraphObject* graphObject = dynamic_cast<GraphObject*>(&node);

		bool passed = (spNode != nullptr);
		passed = passed && (graphObject != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode static UUID consistency
class TestFreezeNodeExtStaticUuidConsistency : public TestCase
{
public:
	TestFreezeNodeExtStaticUuidConsistency() : TestCase("FreezeNode static UUID consistency") {}

	bool Run() override
	{
		FreezeNode node(nullptr);
		const char* instanceUuid = node.GetTypeUuid();
		const char* staticUuid = FreezeNode::Uuid();

		bool passed = (strcmp(instanceUuid, staticUuid) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode rapid clones
class TestFreezeNodeExtRapidClones : public TestCase
{
public:
	TestFreezeNodeExtRapidClones() : TestCase("FreezeNode rapid clones") {}

	bool Run() override
	{
		FreezeNode node(nullptr);

		const int numClones = 10;
		GraphObject* clones[numClones];
		bool passed = true;

		for (int i = 0; i < numClones; i++)
		{
			clones[i] = node.Clone(nullptr);
			passed = passed && (clones[i] != nullptr);
			passed = passed && (clones[i]->GetType() == FreezeNode::TYPE_ID);
		}

		for (int i = 0; i < numClones; i++)
		{
			delete clones[i];
		}

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode palette category
class TestFreezeNodeExtPaletteCategory : public TestCase
{
public:
	TestFreezeNodeExtPaletteCategory() : TestCase("FreezeNode palette category") {}

	bool Run() override
	{
		FreezeNode node(nullptr);
		uint32 category = node.GetPaletteCategory();

		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode color consistency
class TestFreezeNodeExtColorConsistency : public TestCase
{
public:
	TestFreezeNodeExtColorConsistency() : TestCase("FreezeNode color consistency") {}

	bool Run() override
	{
		FreezeNode node1(nullptr);
		FreezeNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (color1.r == color2.r);
		passed = passed && (color1.g == color2.g);
		passed = passed && (color1.b == color2.b);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode delay type constants
class TestFreezeNodeExtDelayTypeConstants : public TestCase
{
public:
	TestFreezeNodeExtDelayTypeConstants() : TestCase("FreezeNode delay type constants") {}

	bool Run() override
	{
		bool passed = (FreezeNode::DELAYTYPE_DURATION == 0);
		passed = passed && (FreezeNode::DELAYTPE_NUMSAMPLES == 1);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FreezeNodeExtendedTest : public Test
{
public:
	FreezeNodeExtendedTest() : Test("Graph::FreezeNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestFreezeNodeExtMultipleConstructions());
		AddTest(*new TestFreezeNodeExtTypeIdConsistency());
		AddTest(*new TestFreezeNodeExtPortConstants());
		AddTest(*new TestFreezeNodeExtAttributeConstants());
		AddTest(*new TestFreezeNodeExtCloneTypePreservation());
		AddTest(*new TestFreezeNodeExtColorComponents());
		AddTest(*new TestFreezeNodeExtReadableTypeContent());
		AddTest(*new TestFreezeNodeExtRuleNameFormat());
		AddTest(*new TestFreezeNodeExtUuidValidity());
		AddTest(*new TestFreezeNodeExtBaseType());
		AddTest(*new TestFreezeNodeExtStaticUuidConsistency());
		AddTest(*new TestFreezeNodeExtRapidClones());
		AddTest(*new TestFreezeNodeExtPaletteCategory());
		AddTest(*new TestFreezeNodeExtColorConsistency());
		AddTest(*new TestFreezeNodeExtDelayTypeConstants());
	}
};

Test* GetFreezeNodeExtendedTest()
{
	static FreezeNodeExtendedTest test;
	return &test;
}
