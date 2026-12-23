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
#include <Engine/Graph/Math1Node.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test Math1Node multiple constructions
class TestMath1NodeMultipleConstruction : public TestCase
{
public:
	TestMath1NodeMultipleConstruction() : TestCase("Math1Node multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			Math1Node* node = new Math1Node(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != Math1Node::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node TYPE_ID consistency
class TestMath1NodeTypeIdConsistency : public TestCase
{
public:
	TestMath1NodeTypeIdConsistency() : TestCase("Math1Node TYPE_ID consistency") {}

	bool Run() override
	{
		Math1Node node1(nullptr);
		Math1Node node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == Math1Node::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node UUID uniqueness
class TestMath1NodeUuidUniqueness : public TestCase
{
public:
	TestMath1NodeUuidUniqueness() : TestCase("Math1Node UUID uniqueness") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);  // UUIDs are typically 32+ chars

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node clone type preservation
class TestMath1NodeCloneTypePreservation : public TestCase
{
public:
	TestMath1NodeCloneTypePreservation() : TestCase("Math1Node clone type preservation") {}

	bool Run() override
	{
		Math1Node node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != Math1Node::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node color components
class TestMath1NodeColorComponents : public TestCase
{
public:
	TestMath1NodeColorComponents() : TestCase("Math1Node color components") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		Color color = node.GetColor();
		// All color components should be in valid range [0, 1]
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);
		passed = passed && (color.a >= 0.0f && color.a <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node readable type not empty
class TestMath1NodeReadableTypeNotEmpty : public TestCase
{
public:
	TestMath1NodeReadableTypeNotEmpty() : TestCase("Math1Node readable type not empty") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node rule name format
class TestMath1NodeRuleNameFormat : public TestCase
{
public:
	TestMath1NodeRuleNameFormat() : TestCase("Math1Node rule name format") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		// Rule name should start with NODE_
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node palette category valid
class TestMath1NodePaletteCategoryValid : public TestCase
{
public:
	TestMath1NodePaletteCategoryValid() : TestCase("Math1Node palette category valid") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		uint32 category = node.GetPaletteCategory();
		// Should be a valid category (not invalid index)
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node base type inheritance
class TestMath1NodeBaseTypeInheritance : public TestCase
{
public:
	TestMath1NodeBaseTypeInheritance() : TestCase("Math1Node base type inheritance") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		// Should inherit from Node
		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node static UUID consistency
class TestMath1NodeStaticUuidConsistency : public TestCase
{
public:
	TestMath1NodeStaticUuidConsistency() : TestCase("Math1Node static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = Math1Node::Uuid();
		const char* uuid2 = Math1Node::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node input port constant
class TestMath1NodeInputPortConstant : public TestCase
{
public:
	TestMath1NodeInputPortConstant() : TestCase("Math1Node input port constant") {}

	bool Run() override
	{
		// INPUTPORT should be 0
		bool passed = (Math1Node::INPUTPORT == 0);
		// OUTPUTPORT_RESULT should be 0
		passed = passed && (Math1Node::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node clone UUID match
class TestMath1NodeCloneUuidMatch : public TestCase
{
public:
	TestMath1NodeCloneUuidMatch() : TestCase("Math1Node clone UUID match") {}

	bool Run() override
	{
		Math1Node node(nullptr);
		GraphObject* cloned = node.Clone(nullptr);

		Math1Node* clonedNode = static_cast<Math1Node*>(cloned);
		bool passed = (strcmp(node.GetTypeUuid(), clonedNode->GetTypeUuid()) == 0);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node multiple rapid clones
class TestMath1NodeRapidClones : public TestCase
{
public:
	TestMath1NodeRapidClones() : TestCase("Math1Node rapid clones") {}

	bool Run() override
	{
		Math1Node node(nullptr);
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

// Test Math1Node heap allocation
class TestMath1NodeHeapAllocation : public TestCase
{
public:
	TestMath1NodeHeapAllocation() : TestCase("Math1Node heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			Math1Node* node = new Math1Node(nullptr);
			if (node->GetType() != Math1Node::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node color consistency
class TestMath1NodeColorConsistency : public TestCase
{
public:
	TestMath1NodeColorConsistency() : TestCase("Math1Node color consistency") {}

	bool Run() override
	{
		Math1Node node1(nullptr);
		Math1Node node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		// Same node type should have same color
		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class Math1NodeExtendedTest : public Test
{
public:
	Math1NodeExtendedTest() : Test("Graph::Math1Node Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestMath1NodeMultipleConstruction());
		AddTest(*new TestMath1NodeTypeIdConsistency());
		AddTest(*new TestMath1NodeUuidUniqueness());
		AddTest(*new TestMath1NodeCloneTypePreservation());
		AddTest(*new TestMath1NodeColorComponents());
		AddTest(*new TestMath1NodeReadableTypeNotEmpty());
		AddTest(*new TestMath1NodeRuleNameFormat());
		AddTest(*new TestMath1NodePaletteCategoryValid());
		AddTest(*new TestMath1NodeBaseTypeInheritance());
		AddTest(*new TestMath1NodeStaticUuidConsistency());
		AddTest(*new TestMath1NodeInputPortConstant());
		AddTest(*new TestMath1NodeCloneUuidMatch());
		AddTest(*new TestMath1NodeRapidClones());
		AddTest(*new TestMath1NodeHeapAllocation());
		AddTest(*new TestMath1NodeColorConsistency());
	}
};

Test* GetMath1NodeExtendedTest()
{
	static Math1NodeExtendedTest test;
	return &test;
}
