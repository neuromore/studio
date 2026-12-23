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
#include <Engine/Graph/FrequencyBandNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test FrequencyBandNode multiple constructions
class TestFrequencyBandNodeExtMultipleConstructions : public TestCase
{
public:
	TestFrequencyBandNodeExtMultipleConstructions() : TestCase("FrequencyBandNode multiple constructions") {}

	bool Run() override
	{
		FrequencyBandNode* node1 = new FrequencyBandNode(nullptr);
		FrequencyBandNode* node2 = new FrequencyBandNode(nullptr);
		FrequencyBandNode* node3 = new FrequencyBandNode(nullptr);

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

// Test FrequencyBandNode TYPE_ID consistency
class TestFrequencyBandNodeExtTypeIdConsistency : public TestCase
{
public:
	TestFrequencyBandNodeExtTypeIdConsistency() : TestCase("FrequencyBandNode TYPE_ID consistency") {}

	bool Run() override
	{
		FrequencyBandNode node1(nullptr);
		FrequencyBandNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == FrequencyBandNode::TYPE_ID);
		passed = passed && (FrequencyBandNode::TYPE_ID == 0x0017);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode port constants values
class TestFrequencyBandNodeExtPortConstants : public TestCase
{
public:
	TestFrequencyBandNodeExtPortConstants() : TestCase("FrequencyBandNode port constants values") {}

	bool Run() override
	{
		bool passed = (FrequencyBandNode::INPUTPORT_SPECTRUM == 0);
		passed = passed && (FrequencyBandNode::OUTPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode attribute constants values
class TestFrequencyBandNodeExtAttributeConstants : public TestCase
{
public:
	TestFrequencyBandNodeExtAttributeConstants() : TestCase("FrequencyBandNode attribute constants values") {}

	bool Run() override
	{
		bool passed = (FrequencyBandNode::ATTRIB_VALUETYPE == 0);
		passed = passed && (FrequencyBandNode::ATTRIB_BAND == 1);
		passed = passed && (FrequencyBandNode::ATTRIB_MAXFREQ == 2);
		passed = passed && (FrequencyBandNode::ATTRIB_MINFREQ == 3);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode clone type preservation
class TestFrequencyBandNodeExtCloneTypePreservation : public TestCase
{
public:
	TestFrequencyBandNodeExtCloneTypePreservation() : TestCase("FrequencyBandNode clone type preservation") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);
		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == node.GetType());
		passed = passed && (cloned->GetType() == FrequencyBandNode::TYPE_ID);

		FrequencyBandNode* clonedNode = static_cast<FrequencyBandNode*>(cloned);
		passed = passed && (strcmp(clonedNode->GetReadableType(), node.GetReadableType()) == 0);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode color components
class TestFrequencyBandNodeExtColorComponents : public TestCase
{
public:
	TestFrequencyBandNodeExtColorComponents() : TestCase("FrequencyBandNode color components") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);
		Color color = node.GetColor();

		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);
		passed = passed && (color.a >= 0.0f && color.a <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode readable type content
class TestFrequencyBandNodeExtReadableTypeContent : public TestCase
{
public:
	TestFrequencyBandNodeExtReadableTypeContent() : TestCase("FrequencyBandNode readable type content") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);
		const char* readableType = node.GetReadableType();

		bool passed = (readableType != nullptr);
		passed = passed && (strlen(readableType) > 0);
		passed = passed && (strcmp(readableType, "Frequency Band") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode rule name format
class TestFrequencyBandNodeExtRuleNameFormat : public TestCase
{
public:
	TestFrequencyBandNodeExtRuleNameFormat() : TestCase("FrequencyBandNode rule name format") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);
		const char* ruleName = node.GetRuleName();

		bool passed = (ruleName != nullptr);
		passed = passed && (strlen(ruleName) > 0);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);
		passed = passed && (strcmp(ruleName, "NODE_FrequencyBand") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode UUID validity
class TestFrequencyBandNodeExtUuidValidity : public TestCase
{
public:
	TestFrequencyBandNodeExtUuidValidity() : TestCase("FrequencyBandNode UUID validity") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);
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

// Test FrequencyBandNode base type
class TestFrequencyBandNodeExtBaseType : public TestCase
{
public:
	TestFrequencyBandNodeExtBaseType() : TestCase("FrequencyBandNode base type") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);

		SPNode* spNode = dynamic_cast<SPNode*>(&node);
		GraphObject* graphObject = dynamic_cast<GraphObject*>(&node);

		bool passed = (spNode != nullptr);
		passed = passed && (graphObject != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode static UUID consistency
class TestFrequencyBandNodeExtStaticUuidConsistency : public TestCase
{
public:
	TestFrequencyBandNodeExtStaticUuidConsistency() : TestCase("FrequencyBandNode static UUID consistency") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);
		const char* instanceUuid = node.GetTypeUuid();
		const char* staticUuid = FrequencyBandNode::Uuid();

		bool passed = (strcmp(instanceUuid, staticUuid) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode rapid clones
class TestFrequencyBandNodeExtRapidClones : public TestCase
{
public:
	TestFrequencyBandNodeExtRapidClones() : TestCase("FrequencyBandNode rapid clones") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);

		const int numClones = 10;
		GraphObject* clones[numClones];
		bool passed = true;

		for (int i = 0; i < numClones; i++)
		{
			clones[i] = node.Clone(nullptr);
			passed = passed && (clones[i] != nullptr);
			passed = passed && (clones[i]->GetType() == FrequencyBandNode::TYPE_ID);
		}

		for (int i = 0; i < numClones; i++)
		{
			delete clones[i];
		}

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode palette category
class TestFrequencyBandNodeExtPaletteCategory : public TestCase
{
public:
	TestFrequencyBandNodeExtPaletteCategory() : TestCase("FrequencyBandNode palette category") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);
		uint32 category = node.GetPaletteCategory();

		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode color consistency
class TestFrequencyBandNodeExtColorConsistency : public TestCase
{
public:
	TestFrequencyBandNodeExtColorConsistency() : TestCase("FrequencyBandNode color consistency") {}

	bool Run() override
	{
		FrequencyBandNode node1(nullptr);
		FrequencyBandNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (color1.r == color2.r);
		passed = passed && (color1.g == color2.g);
		passed = passed && (color1.b == color2.b);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode value type constants
class TestFrequencyBandNodeExtValueTypeConstants : public TestCase
{
public:
	TestFrequencyBandNodeExtValueTypeConstants() : TestCase("FrequencyBandNode value type constants") {}

	bool Run() override
	{
		bool passed = (FrequencyBandNode::VALUE_AMPLITUDE == 0);
		passed = passed && (FrequencyBandNode::VALUE_POWER == 1);
		passed = passed && (FrequencyBandNode::VALUE_PHASE == 2);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FrequencyBandNodeExtendedTest : public Test
{
public:
	FrequencyBandNodeExtendedTest() : Test("Graph::FrequencyBandNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestFrequencyBandNodeExtMultipleConstructions());
		AddTest(*new TestFrequencyBandNodeExtTypeIdConsistency());
		AddTest(*new TestFrequencyBandNodeExtPortConstants());
		AddTest(*new TestFrequencyBandNodeExtAttributeConstants());
		AddTest(*new TestFrequencyBandNodeExtCloneTypePreservation());
		AddTest(*new TestFrequencyBandNodeExtColorComponents());
		AddTest(*new TestFrequencyBandNodeExtReadableTypeContent());
		AddTest(*new TestFrequencyBandNodeExtRuleNameFormat());
		AddTest(*new TestFrequencyBandNodeExtUuidValidity());
		AddTest(*new TestFrequencyBandNodeExtBaseType());
		AddTest(*new TestFrequencyBandNodeExtStaticUuidConsistency());
		AddTest(*new TestFrequencyBandNodeExtRapidClones());
		AddTest(*new TestFrequencyBandNodeExtPaletteCategory());
		AddTest(*new TestFrequencyBandNodeExtColorConsistency());
		AddTest(*new TestFrequencyBandNodeExtValueTypeConstants());
	}
};

Test* GetFrequencyBandNodeExtendedTest()
{
	static FrequencyBandNodeExtendedTest test;
	return &test;
}
