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
#include <Engine/Graph/Math2Node.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test Math2Node multiple constructions
class TestMath2NodeMultipleConstruction : public TestCase
{
public:
	TestMath2NodeMultipleConstruction() : TestCase("Math2Node multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			Math2Node* node = new Math2Node(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != Math2Node::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node TYPE_ID consistency
class TestMath2NodeTypeIdConsistency : public TestCase
{
public:
	TestMath2NodeTypeIdConsistency() : TestCase("Math2Node TYPE_ID consistency") {}

	bool Run() override
	{
		Math2Node node1(nullptr);
		Math2Node node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == Math2Node::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node input port X constant
class TestMath2NodeInputPortX : public TestCase
{
public:
	TestMath2NodeInputPortX() : TestCase("Math2Node input port X") {}

	bool Run() override
	{
		bool passed = (Math2Node::INPUTPORT_X == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node input port Y constant
class TestMath2NodeInputPortY : public TestCase
{
public:
	TestMath2NodeInputPortY() : TestCase("Math2Node input port Y") {}

	bool Run() override
	{
		bool passed = (Math2Node::INPUTPORT_Y == 1);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node output port constant
class TestMath2NodeOutputPort : public TestCase
{
public:
	TestMath2NodeOutputPort() : TestCase("Math2Node output port") {}

	bool Run() override
	{
		bool passed = (Math2Node::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node clone type preservation
class TestMath2NodeCloneTypePreservation : public TestCase
{
public:
	TestMath2NodeCloneTypePreservation() : TestCase("Math2Node clone type preservation") {}

	bool Run() override
	{
		Math2Node node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != Math2Node::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node color components
class TestMath2NodeColorComponents : public TestCase
{
public:
	TestMath2NodeColorComponents() : TestCase("Math2Node color components") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node readable type not empty
class TestMath2NodeReadableTypeNotEmpty : public TestCase
{
public:
	TestMath2NodeReadableTypeNotEmpty() : TestCase("Math2Node readable type not empty") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node rule name format
class TestMath2NodeRuleNameFormat : public TestCase
{
public:
	TestMath2NodeRuleNameFormat() : TestCase("Math2Node rule name format") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node UUID validity
class TestMath2NodeUuidValidity : public TestCase
{
public:
	TestMath2NodeUuidValidity() : TestCase("Math2Node UUID validity") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node base type
class TestMath2NodeBaseType : public TestCase
{
public:
	TestMath2NodeBaseType() : TestCase("Math2Node base type") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node static UUID consistency
class TestMath2NodeStaticUuidConsistency : public TestCase
{
public:
	TestMath2NodeStaticUuidConsistency() : TestCase("Math2Node static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = Math2Node::Uuid();
		const char* uuid2 = Math2Node::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node clone UUID match
class TestMath2NodeCloneUuidMatch : public TestCase
{
public:
	TestMath2NodeCloneUuidMatch() : TestCase("Math2Node clone UUID match") {}

	bool Run() override
	{
		Math2Node node(nullptr);
		GraphObject* cloned = node.Clone(nullptr);

		Math2Node* clonedNode = static_cast<Math2Node*>(cloned);
		bool passed = (strcmp(node.GetTypeUuid(), clonedNode->GetTypeUuid()) == 0);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node rapid clones
class TestMath2NodeRapidClones : public TestCase
{
public:
	TestMath2NodeRapidClones() : TestCase("Math2Node rapid clones") {}

	bool Run() override
	{
		Math2Node node(nullptr);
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

// Test Math2Node heap allocation
class TestMath2NodeHeapAllocation : public TestCase
{
public:
	TestMath2NodeHeapAllocation() : TestCase("Math2Node heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			Math2Node* node = new Math2Node(nullptr);
			if (node->GetType() != Math2Node::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node palette category valid
class TestMath2NodePaletteCategoryValid : public TestCase
{
public:
	TestMath2NodePaletteCategoryValid() : TestCase("Math2Node palette category valid") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node color consistency
class TestMath2NodeColorConsistency : public TestCase
{
public:
	TestMath2NodeColorConsistency() : TestCase("Math2Node color consistency") {}

	bool Run() override
	{
		Math2Node node1(nullptr);
		Math2Node node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class Math2NodeExtendedTest : public Test
{
public:
	Math2NodeExtendedTest() : Test("Graph::Math2Node Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestMath2NodeMultipleConstruction());
		AddTest(*new TestMath2NodeTypeIdConsistency());
		AddTest(*new TestMath2NodeInputPortX());
		AddTest(*new TestMath2NodeInputPortY());
		AddTest(*new TestMath2NodeOutputPort());
		AddTest(*new TestMath2NodeCloneTypePreservation());
		AddTest(*new TestMath2NodeColorComponents());
		AddTest(*new TestMath2NodeReadableTypeNotEmpty());
		AddTest(*new TestMath2NodeRuleNameFormat());
		AddTest(*new TestMath2NodeUuidValidity());
		AddTest(*new TestMath2NodeBaseType());
		AddTest(*new TestMath2NodeStaticUuidConsistency());
		AddTest(*new TestMath2NodeCloneUuidMatch());
		AddTest(*new TestMath2NodeRapidClones());
		AddTest(*new TestMath2NodeHeapAllocation());
		AddTest(*new TestMath2NodePaletteCategoryValid());
		AddTest(*new TestMath2NodeColorConsistency());
	}
};

Test* GetMath2NodeExtendedTest()
{
	static Math2NodeExtendedTest test;
	return &test;
}
