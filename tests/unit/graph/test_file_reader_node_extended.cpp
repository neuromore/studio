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
#include <Engine/Graph/FileReaderNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test FileReaderNode multiple constructions
class TestFileReaderNodeMultipleConstruction : public TestCase
{
public:
	TestFileReaderNodeMultipleConstruction() : TestCase("FileReaderNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			FileReaderNode* node = new FileReaderNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != FileReaderNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode TYPE_ID consistency
class TestFileReaderNodeTypeIdConsistency : public TestCase
{
public:
	TestFileReaderNodeTypeIdConsistency() : TestCase("FileReaderNode TYPE_ID consistency") {}

	bool Run() override
	{
		FileReaderNode node1(nullptr);
		FileReaderNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == FileReaderNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode output port constant
class TestFileReaderNodeOutputPortConstant : public TestCase
{
public:
	TestFileReaderNodeOutputPortConstant() : TestCase("FileReaderNode output port constant") {}

	bool Run() override
	{
		bool passed = (FileReaderNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode attribute ordering
class TestFileReaderNodeAttributeOrdering : public TestCase
{
public:
	TestFileReaderNodeAttributeOrdering() : TestCase("FileReaderNode attribute ordering") {}

	bool Run() override
	{
		bool passed = (FileReaderNode::ATTRIB_FORMAT > FileReaderNode::ATTRIB_URL);
		passed = passed && (FileReaderNode::ATTRIB_SAMPLERATE > FileReaderNode::ATTRIB_FORMAT);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode clone type preservation
class TestFileReaderNodeCloneTypePreservation : public TestCase
{
public:
	TestFileReaderNodeCloneTypePreservation() : TestCase("FileReaderNode clone type preservation") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != FileReaderNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode color components
class TestFileReaderNodeColorComponents : public TestCase
{
public:
	TestFileReaderNodeColorComponents() : TestCase("FileReaderNode color components") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode readable type content
class TestFileReaderNodeReadableTypeContent : public TestCase
{
public:
	TestFileReaderNodeReadableTypeContent() : TestCase("FileReaderNode readable type content") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "File Reader") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode rule name format
class TestFileReaderNodeRuleNameFormat : public TestCase
{
public:
	TestFileReaderNodeRuleNameFormat() : TestCase("FileReaderNode rule name format") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode UUID validity
class TestFileReaderNodeUuidValidity : public TestCase
{
public:
	TestFileReaderNodeUuidValidity() : TestCase("FileReaderNode UUID validity") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode base type
class TestFileReaderNodeBaseType : public TestCase
{
public:
	TestFileReaderNodeBaseType() : TestCase("FileReaderNode base type") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode static UUID consistency
class TestFileReaderNodeStaticUuidConsistency : public TestCase
{
public:
	TestFileReaderNodeStaticUuidConsistency() : TestCase("FileReaderNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = FileReaderNode::Uuid();
		const char* uuid2 = FileReaderNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode palette category
class TestFileReaderNodePaletteCategory : public TestCase
{
public:
	TestFileReaderNodePaletteCategory() : TestCase("FileReaderNode palette category") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode color consistency
class TestFileReaderNodeColorConsistency : public TestCase
{
public:
	TestFileReaderNodeColorConsistency() : TestCase("FileReaderNode color consistency") {}

	bool Run() override
	{
		FileReaderNode node1(nullptr);
		FileReaderNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode rapid clones
class TestFileReaderNodeRapidClones : public TestCase
{
public:
	TestFileReaderNodeRapidClones() : TestCase("FileReaderNode rapid clones") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);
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

// Test FileReaderNode heap allocation
class TestFileReaderNodeHeapAllocation : public TestCase
{
public:
	TestFileReaderNodeHeapAllocation() : TestCase("FileReaderNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			FileReaderNode* node = new FileReaderNode(nullptr);
			if (node->GetType() != FileReaderNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FileReaderNodeExtendedTest : public Test
{
public:
	FileReaderNodeExtendedTest() : Test("Graph::FileReaderNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestFileReaderNodeMultipleConstruction());
		AddTest(*new TestFileReaderNodeTypeIdConsistency());
		AddTest(*new TestFileReaderNodeOutputPortConstant());
		AddTest(*new TestFileReaderNodeAttributeOrdering());
		AddTest(*new TestFileReaderNodeCloneTypePreservation());
		AddTest(*new TestFileReaderNodeColorComponents());
		AddTest(*new TestFileReaderNodeReadableTypeContent());
		AddTest(*new TestFileReaderNodeRuleNameFormat());
		AddTest(*new TestFileReaderNodeUuidValidity());
		AddTest(*new TestFileReaderNodeBaseType());
		AddTest(*new TestFileReaderNodeStaticUuidConsistency());
		AddTest(*new TestFileReaderNodePaletteCategory());
		AddTest(*new TestFileReaderNodeColorConsistency());
		AddTest(*new TestFileReaderNodeRapidClones());
		AddTest(*new TestFileReaderNodeHeapAllocation());
	}
};

Test* GetFileReaderNodeExtendedTest()
{
	static FileReaderNodeExtendedTest test;
	return &test;
}
