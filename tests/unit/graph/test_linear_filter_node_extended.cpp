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
#include <Engine/Graph/LinearFilterNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test LinearFilterNode multiple constructions
class TestLinearFilterNodeExtMultipleConstructions : public TestCase
{
public:
	TestLinearFilterNodeExtMultipleConstructions() : TestCase("LinearFilterNode multiple constructions") {}

	bool Run() override
	{
		LinearFilterNode* node1 = new LinearFilterNode(nullptr);
		LinearFilterNode* node2 = new LinearFilterNode(nullptr);
		LinearFilterNode* node3 = new LinearFilterNode(nullptr);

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

// Test LinearFilterNode TYPE_ID consistency
class TestLinearFilterNodeExtTypeIdConsistency : public TestCase
{
public:
	TestLinearFilterNodeExtTypeIdConsistency() : TestCase("LinearFilterNode TYPE_ID consistency") {}

	bool Run() override
	{
		LinearFilterNode node1(nullptr);
		LinearFilterNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == LinearFilterNode::TYPE_ID);
		passed = passed && (LinearFilterNode::TYPE_ID == 0x0021);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode port constants values
class TestLinearFilterNodeExtPortConstants : public TestCase
{
public:
	TestLinearFilterNodeExtPortConstants() : TestCase("LinearFilterNode port constants values") {}

	bool Run() override
	{
		bool passed = (LinearFilterNode::INPUTPORT_CHANNEL == 0);
		passed = passed && (LinearFilterNode::OUTPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode attribute constants values
class TestLinearFilterNodeExtAttributeConstants : public TestCase
{
public:
	TestLinearFilterNodeExtAttributeConstants() : TestCase("LinearFilterNode attribute constants values") {}

	bool Run() override
	{
		bool passed = (LinearFilterNode::ATTRIB_FILTERTYPE == 0);
		passed = passed && (LinearFilterNode::ATTRIB_FILTERMETHOD == 1);
		passed = passed && (LinearFilterNode::ATTRIB_FILTERORDER == 2);
		passed = passed && (LinearFilterNode::ATTRIB_CASCADELENGTH == 3);
		passed = passed && (LinearFilterNode::ATTRIB_LOWCUTFREQ == 4);
		passed = passed && (LinearFilterNode::ATTRIB_HIGHCUTFREQ == 5);
		passed = passed && (LinearFilterNode::ATTRIB_CHEBYSHEVRIPPLE == 6);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode clone type preservation
class TestLinearFilterNodeExtCloneTypePreservation : public TestCase
{
public:
	TestLinearFilterNodeExtCloneTypePreservation() : TestCase("LinearFilterNode clone type preservation") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);
		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == node.GetType());
		passed = passed && (cloned->GetType() == LinearFilterNode::TYPE_ID);

		LinearFilterNode* clonedNode = static_cast<LinearFilterNode*>(cloned);
		passed = passed && (strcmp(clonedNode->GetReadableType(), node.GetReadableType()) == 0);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode color components
class TestLinearFilterNodeExtColorComponents : public TestCase
{
public:
	TestLinearFilterNodeExtColorComponents() : TestCase("LinearFilterNode color components") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);
		Color color = node.GetColor();

		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);
		passed = passed && (color.a >= 0.0f && color.a <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode readable type content
class TestLinearFilterNodeExtReadableTypeContent : public TestCase
{
public:
	TestLinearFilterNodeExtReadableTypeContent() : TestCase("LinearFilterNode readable type content") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);
		const char* readableType = node.GetReadableType();

		bool passed = (readableType != nullptr);
		passed = passed && (strlen(readableType) > 0);
		passed = passed && (strcmp(readableType, "IIR/FIR Filter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode rule name format
class TestLinearFilterNodeExtRuleNameFormat : public TestCase
{
public:
	TestLinearFilterNodeExtRuleNameFormat() : TestCase("LinearFilterNode rule name format") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);
		const char* ruleName = node.GetRuleName();

		bool passed = (ruleName != nullptr);
		passed = passed && (strlen(ruleName) > 0);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);
		passed = passed && (strcmp(ruleName, "NODE_LinearFilter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode UUID validity
class TestLinearFilterNodeExtUuidValidity : public TestCase
{
public:
	TestLinearFilterNodeExtUuidValidity() : TestCase("LinearFilterNode UUID validity") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);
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

// Test LinearFilterNode base type
class TestLinearFilterNodeExtBaseType : public TestCase
{
public:
	TestLinearFilterNodeExtBaseType() : TestCase("LinearFilterNode base type") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);

		SPNode* spNode = dynamic_cast<SPNode*>(&node);
		GraphObject* graphObject = dynamic_cast<GraphObject*>(&node);

		bool passed = (spNode != nullptr);
		passed = passed && (graphObject != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode static UUID consistency
class TestLinearFilterNodeExtStaticUuidConsistency : public TestCase
{
public:
	TestLinearFilterNodeExtStaticUuidConsistency() : TestCase("LinearFilterNode static UUID consistency") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);
		const char* instanceUuid = node.GetTypeUuid();
		const char* staticUuid = LinearFilterNode::Uuid();

		bool passed = (strcmp(instanceUuid, staticUuid) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode rapid clones
class TestLinearFilterNodeExtRapidClones : public TestCase
{
public:
	TestLinearFilterNodeExtRapidClones() : TestCase("LinearFilterNode rapid clones") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);

		const int numClones = 10;
		GraphObject* clones[numClones];
		bool passed = true;

		for (int i = 0; i < numClones; i++)
		{
			clones[i] = node.Clone(nullptr);
			passed = passed && (clones[i] != nullptr);
			passed = passed && (clones[i]->GetType() == LinearFilterNode::TYPE_ID);
		}

		for (int i = 0; i < numClones; i++)
		{
			delete clones[i];
		}

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode palette category
class TestLinearFilterNodeExtPaletteCategory : public TestCase
{
public:
	TestLinearFilterNodeExtPaletteCategory() : TestCase("LinearFilterNode palette category") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);
		uint32 category = node.GetPaletteCategory();

		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode color consistency
class TestLinearFilterNodeExtColorConsistency : public TestCase
{
public:
	TestLinearFilterNodeExtColorConsistency() : TestCase("LinearFilterNode color consistency") {}

	bool Run() override
	{
		LinearFilterNode node1(nullptr);
		LinearFilterNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (color1.r == color2.r);
		passed = passed && (color1.g == color2.g);
		passed = passed && (color1.b == color2.b);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode attribute count
class TestLinearFilterNodeExtAttributeCount : public TestCase
{
public:
	TestLinearFilterNodeExtAttributeCount() : TestCase("LinearFilterNode attribute count") {}

	bool Run() override
	{
		// LinearFilterNode has 7 attributes (indices 0-6)
		bool passed = (LinearFilterNode::ATTRIB_CHEBYSHEVRIPPLE == 6);
		passed = passed && (LinearFilterNode::ATTRIB_FILTERTYPE == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class LinearFilterNodeExtendedTest : public Test
{
public:
	LinearFilterNodeExtendedTest() : Test("Graph::LinearFilterNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestLinearFilterNodeExtMultipleConstructions());
		AddTest(*new TestLinearFilterNodeExtTypeIdConsistency());
		AddTest(*new TestLinearFilterNodeExtPortConstants());
		AddTest(*new TestLinearFilterNodeExtAttributeConstants());
		AddTest(*new TestLinearFilterNodeExtCloneTypePreservation());
		AddTest(*new TestLinearFilterNodeExtColorComponents());
		AddTest(*new TestLinearFilterNodeExtReadableTypeContent());
		AddTest(*new TestLinearFilterNodeExtRuleNameFormat());
		AddTest(*new TestLinearFilterNodeExtUuidValidity());
		AddTest(*new TestLinearFilterNodeExtBaseType());
		AddTest(*new TestLinearFilterNodeExtStaticUuidConsistency());
		AddTest(*new TestLinearFilterNodeExtRapidClones());
		AddTest(*new TestLinearFilterNodeExtPaletteCategory());
		AddTest(*new TestLinearFilterNodeExtColorConsistency());
		AddTest(*new TestLinearFilterNodeExtAttributeCount());
	}
};

Test* GetLinearFilterNodeExtendedTest()
{
	static LinearFilterNodeExtendedTest test;
	return &test;
}
