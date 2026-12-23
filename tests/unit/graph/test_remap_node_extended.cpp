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
#include <Engine/Graph/RemapNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test RemapNode multiple constructions
class TestRemapNodeExtMultipleConstructions : public TestCase
{
public:
	TestRemapNodeExtMultipleConstructions() : TestCase("RemapNode multiple constructions") {}

	bool Run() override
	{
		RemapNode* node1 = new RemapNode(nullptr);
		RemapNode* node2 = new RemapNode(nullptr);
		RemapNode* node3 = new RemapNode(nullptr);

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

// Test RemapNode TYPE_ID consistency
class TestRemapNodeExtTypeIdConsistency : public TestCase
{
public:
	TestRemapNodeExtTypeIdConsistency() : TestCase("RemapNode TYPE_ID consistency") {}

	bool Run() override
	{
		RemapNode node1(nullptr);
		RemapNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == RemapNode::TYPE_ID);
		passed = passed && (RemapNode::TYPE_ID == 0x0010);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode port constants values
class TestRemapNodeExtPortConstants : public TestCase
{
public:
	TestRemapNodeExtPortConstants() : TestCase("RemapNode port constants values") {}

	bool Run() override
	{
		bool passed = (RemapNode::INPUTPORT_X == 0);
		passed = passed && (RemapNode::INPUTPORT_MAX_IN == 1);
		passed = passed && (RemapNode::INPUTPORT_MIN_IN == 2);
		passed = passed && (RemapNode::INPUTPORT_MAX_OUT == 3);
		passed = passed && (RemapNode::INPUTPORT_MIN_OUT == 4);
		passed = passed && (RemapNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode attribute constants values
class TestRemapNodeExtAttributeConstants : public TestCase
{
public:
	TestRemapNodeExtAttributeConstants() : TestCase("RemapNode attribute constants values") {}

	bool Run() override
	{
		bool passed = (RemapNode::ATTRIB_INPUTMIN == 0);
		passed = passed && (RemapNode::ATTRIB_INPUTMAX == 1);
		passed = passed && (RemapNode::ATTRIB_OUTPUTMIN == 2);
		passed = passed && (RemapNode::ATTRIB_OUTPUTMAX == 3);
		passed = passed && (RemapNode::ATTRIB_CLAMP == 4);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode clone type preservation
class TestRemapNodeExtCloneTypePreservation : public TestCase
{
public:
	TestRemapNodeExtCloneTypePreservation() : TestCase("RemapNode clone type preservation") {}

	bool Run() override
	{
		RemapNode node(nullptr);
		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == node.GetType());
		passed = passed && (cloned->GetType() == RemapNode::TYPE_ID);

		RemapNode* clonedNode = static_cast<RemapNode*>(cloned);
		passed = passed && (strcmp(clonedNode->GetReadableType(), node.GetReadableType()) == 0);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode color components
class TestRemapNodeExtColorComponents : public TestCase
{
public:
	TestRemapNodeExtColorComponents() : TestCase("RemapNode color components") {}

	bool Run() override
	{
		RemapNode node(nullptr);
		Color color = node.GetColor();

		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);
		passed = passed && (color.a >= 0.0f && color.a <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode readable type content
class TestRemapNodeExtReadableTypeContent : public TestCase
{
public:
	TestRemapNodeExtReadableTypeContent() : TestCase("RemapNode readable type content") {}

	bool Run() override
	{
		RemapNode node(nullptr);
		const char* readableType = node.GetReadableType();

		bool passed = (readableType != nullptr);
		passed = passed && (strlen(readableType) > 0);
		passed = passed && (strcmp(readableType, "Remap") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode rule name format
class TestRemapNodeExtRuleNameFormat : public TestCase
{
public:
	TestRemapNodeExtRuleNameFormat() : TestCase("RemapNode rule name format") {}

	bool Run() override
	{
		RemapNode node(nullptr);
		const char* ruleName = node.GetRuleName();

		bool passed = (ruleName != nullptr);
		passed = passed && (strlen(ruleName) > 0);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);
		passed = passed && (strcmp(ruleName, "NODE_Remap") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode UUID validity
class TestRemapNodeExtUuidValidity : public TestCase
{
public:
	TestRemapNodeExtUuidValidity() : TestCase("RemapNode UUID validity") {}

	bool Run() override
	{
		RemapNode node(nullptr);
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

// Test RemapNode base type
class TestRemapNodeExtBaseType : public TestCase
{
public:
	TestRemapNodeExtBaseType() : TestCase("RemapNode base type") {}

	bool Run() override
	{
		RemapNode node(nullptr);

		SPNode* spNode = dynamic_cast<SPNode*>(&node);
		GraphObject* graphObject = dynamic_cast<GraphObject*>(&node);

		bool passed = (spNode != nullptr);
		passed = passed && (graphObject != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode static UUID consistency
class TestRemapNodeExtStaticUuidConsistency : public TestCase
{
public:
	TestRemapNodeExtStaticUuidConsistency() : TestCase("RemapNode static UUID consistency") {}

	bool Run() override
	{
		RemapNode node(nullptr);
		const char* instanceUuid = node.GetTypeUuid();
		const char* staticUuid = RemapNode::Uuid();

		bool passed = (strcmp(instanceUuid, staticUuid) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode rapid clones
class TestRemapNodeExtRapidClones : public TestCase
{
public:
	TestRemapNodeExtRapidClones() : TestCase("RemapNode rapid clones") {}

	bool Run() override
	{
		RemapNode node(nullptr);

		const int numClones = 10;
		GraphObject* clones[numClones];
		bool passed = true;

		for (int i = 0; i < numClones; i++)
		{
			clones[i] = node.Clone(nullptr);
			passed = passed && (clones[i] != nullptr);
			passed = passed && (clones[i]->GetType() == RemapNode::TYPE_ID);
		}

		for (int i = 0; i < numClones; i++)
		{
			delete clones[i];
		}

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode palette category
class TestRemapNodeExtPaletteCategory : public TestCase
{
public:
	TestRemapNodeExtPaletteCategory() : TestCase("RemapNode palette category") {}

	bool Run() override
	{
		RemapNode node(nullptr);
		uint32 category = node.GetPaletteCategory();

		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode color consistency
class TestRemapNodeExtColorConsistency : public TestCase
{
public:
	TestRemapNodeExtColorConsistency() : TestCase("RemapNode color consistency") {}

	bool Run() override
	{
		RemapNode node1(nullptr);
		RemapNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (color1.r == color2.r);
		passed = passed && (color1.g == color2.g);
		passed = passed && (color1.b == color2.b);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode input port count
class TestRemapNodeExtInputPortCount : public TestCase
{
public:
	TestRemapNodeExtInputPortCount() : TestCase("RemapNode input port count") {}

	bool Run() override
	{
		// RemapNode has 5 input ports (indices 0-4)
		bool passed = (RemapNode::INPUTPORT_MIN_OUT == 4);
		passed = passed && (RemapNode::INPUTPORT_X == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class RemapNodeExtendedTest : public Test
{
public:
	RemapNodeExtendedTest() : Test("Graph::RemapNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestRemapNodeExtMultipleConstructions());
		AddTest(*new TestRemapNodeExtTypeIdConsistency());
		AddTest(*new TestRemapNodeExtPortConstants());
		AddTest(*new TestRemapNodeExtAttributeConstants());
		AddTest(*new TestRemapNodeExtCloneTypePreservation());
		AddTest(*new TestRemapNodeExtColorComponents());
		AddTest(*new TestRemapNodeExtReadableTypeContent());
		AddTest(*new TestRemapNodeExtRuleNameFormat());
		AddTest(*new TestRemapNodeExtUuidValidity());
		AddTest(*new TestRemapNodeExtBaseType());
		AddTest(*new TestRemapNodeExtStaticUuidConsistency());
		AddTest(*new TestRemapNodeExtRapidClones());
		AddTest(*new TestRemapNodeExtPaletteCategory());
		AddTest(*new TestRemapNodeExtColorConsistency());
		AddTest(*new TestRemapNodeExtInputPortCount());
	}
};

Test* GetRemapNodeExtendedTest()
{
	static RemapNodeExtendedTest test;
	return &test;
}
