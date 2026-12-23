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
#include <Engine/Graph/ResampleNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ResampleNode multiple constructions
class TestResampleNodeExtMultipleConstructions : public TestCase
{
public:
	TestResampleNodeExtMultipleConstructions() : TestCase("ResampleNode multiple constructions") {}

	bool Run() override
	{
		ResampleNode* node1 = new ResampleNode(nullptr);
		ResampleNode* node2 = new ResampleNode(nullptr);
		ResampleNode* node3 = new ResampleNode(nullptr);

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

// Test ResampleNode TYPE_ID consistency
class TestResampleNodeExtTypeIdConsistency : public TestCase
{
public:
	TestResampleNodeExtTypeIdConsistency() : TestCase("ResampleNode TYPE_ID consistency") {}

	bool Run() override
	{
		ResampleNode node1(nullptr);
		ResampleNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == ResampleNode::TYPE_ID);
		passed = passed && (ResampleNode::TYPE_ID == 0x0028);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode port constants values
class TestResampleNodeExtPortConstants : public TestCase
{
public:
	TestResampleNodeExtPortConstants() : TestCase("ResampleNode port constants values") {}

	bool Run() override
	{
		bool passed = (ResampleNode::INPUTPORT_CHANNEL == 0);
		passed = passed && (ResampleNode::OUTPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode attribute constants values
class TestResampleNodeExtAttributeConstants : public TestCase
{
public:
	TestResampleNodeExtAttributeConstants() : TestCase("ResampleNode attribute constants values") {}

	bool Run() override
	{
		bool passed = (ResampleNode::ATTRIB_SAMPLERATE == 0);
		passed = passed && (ResampleNode::ATTRIB_MODE == 1);
		passed = passed && (ResampleNode::ATTRIB_ALGORITHM == 2);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode clone type preservation
class TestResampleNodeExtCloneTypePreservation : public TestCase
{
public:
	TestResampleNodeExtCloneTypePreservation() : TestCase("ResampleNode clone type preservation") {}

	bool Run() override
	{
		ResampleNode node(nullptr);
		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == node.GetType());
		passed = passed && (cloned->GetType() == ResampleNode::TYPE_ID);

		ResampleNode* clonedNode = static_cast<ResampleNode*>(cloned);
		passed = passed && (strcmp(clonedNode->GetReadableType(), node.GetReadableType()) == 0);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode color components
class TestResampleNodeExtColorComponents : public TestCase
{
public:
	TestResampleNodeExtColorComponents() : TestCase("ResampleNode color components") {}

	bool Run() override
	{
		ResampleNode node(nullptr);
		Color color = node.GetColor();

		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);
		passed = passed && (color.a >= 0.0f && color.a <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode readable type content
class TestResampleNodeExtReadableTypeContent : public TestCase
{
public:
	TestResampleNodeExtReadableTypeContent() : TestCase("ResampleNode readable type content") {}

	bool Run() override
	{
		ResampleNode node(nullptr);
		const char* readableType = node.GetReadableType();

		bool passed = (readableType != nullptr);
		passed = passed && (strlen(readableType) > 0);
		passed = passed && (strcmp(readableType, "Resample") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode rule name format
class TestResampleNodeExtRuleNameFormat : public TestCase
{
public:
	TestResampleNodeExtRuleNameFormat() : TestCase("ResampleNode rule name format") {}

	bool Run() override
	{
		ResampleNode node(nullptr);
		const char* ruleName = node.GetRuleName();

		bool passed = (ruleName != nullptr);
		passed = passed && (strlen(ruleName) > 0);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);
		passed = passed && (strcmp(ruleName, "NODE_Resample") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode UUID validity
class TestResampleNodeExtUuidValidity : public TestCase
{
public:
	TestResampleNodeExtUuidValidity() : TestCase("ResampleNode UUID validity") {}

	bool Run() override
	{
		ResampleNode node(nullptr);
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

// Test ResampleNode base type
class TestResampleNodeExtBaseType : public TestCase
{
public:
	TestResampleNodeExtBaseType() : TestCase("ResampleNode base type") {}

	bool Run() override
	{
		ResampleNode node(nullptr);

		SPNode* spNode = dynamic_cast<SPNode*>(&node);
		GraphObject* graphObject = dynamic_cast<GraphObject*>(&node);

		bool passed = (spNode != nullptr);
		passed = passed && (graphObject != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode static UUID consistency
class TestResampleNodeExtStaticUuidConsistency : public TestCase
{
public:
	TestResampleNodeExtStaticUuidConsistency() : TestCase("ResampleNode static UUID consistency") {}

	bool Run() override
	{
		ResampleNode node(nullptr);
		const char* instanceUuid = node.GetTypeUuid();
		const char* staticUuid = ResampleNode::Uuid();

		bool passed = (strcmp(instanceUuid, staticUuid) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode rapid clones
class TestResampleNodeExtRapidClones : public TestCase
{
public:
	TestResampleNodeExtRapidClones() : TestCase("ResampleNode rapid clones") {}

	bool Run() override
	{
		ResampleNode node(nullptr);

		const int numClones = 10;
		GraphObject* clones[numClones];
		bool passed = true;

		for (int i = 0; i < numClones; i++)
		{
			clones[i] = node.Clone(nullptr);
			passed = passed && (clones[i] != nullptr);
			passed = passed && (clones[i]->GetType() == ResampleNode::TYPE_ID);
		}

		for (int i = 0; i < numClones; i++)
		{
			delete clones[i];
		}

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode palette category
class TestResampleNodeExtPaletteCategory : public TestCase
{
public:
	TestResampleNodeExtPaletteCategory() : TestCase("ResampleNode palette category") {}

	bool Run() override
	{
		ResampleNode node(nullptr);
		uint32 category = node.GetPaletteCategory();

		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode color consistency
class TestResampleNodeExtColorConsistency : public TestCase
{
public:
	TestResampleNodeExtColorConsistency() : TestCase("ResampleNode color consistency") {}

	bool Run() override
	{
		ResampleNode node1(nullptr);
		ResampleNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (color1.r == color2.r);
		passed = passed && (color1.g == color2.g);
		passed = passed && (color1.b == color2.b);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode attribute count
class TestResampleNodeExtAttributeCount : public TestCase
{
public:
	TestResampleNodeExtAttributeCount() : TestCase("ResampleNode attribute count") {}

	bool Run() override
	{
		// ResampleNode has 3 attributes (indices 0-2)
		bool passed = (ResampleNode::ATTRIB_ALGORITHM == 2);
		passed = passed && (ResampleNode::ATTRIB_SAMPLERATE == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ResampleNodeExtendedTest : public Test
{
public:
	ResampleNodeExtendedTest() : Test("Graph::ResampleNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestResampleNodeExtMultipleConstructions());
		AddTest(*new TestResampleNodeExtTypeIdConsistency());
		AddTest(*new TestResampleNodeExtPortConstants());
		AddTest(*new TestResampleNodeExtAttributeConstants());
		AddTest(*new TestResampleNodeExtCloneTypePreservation());
		AddTest(*new TestResampleNodeExtColorComponents());
		AddTest(*new TestResampleNodeExtReadableTypeContent());
		AddTest(*new TestResampleNodeExtRuleNameFormat());
		AddTest(*new TestResampleNodeExtUuidValidity());
		AddTest(*new TestResampleNodeExtBaseType());
		AddTest(*new TestResampleNodeExtStaticUuidConsistency());
		AddTest(*new TestResampleNodeExtRapidClones());
		AddTest(*new TestResampleNodeExtPaletteCategory());
		AddTest(*new TestResampleNodeExtColorConsistency());
		AddTest(*new TestResampleNodeExtAttributeCount());
	}
};

Test* GetResampleNodeExtendedTest()
{
	static ResampleNodeExtendedTest test;
	return &test;
}
