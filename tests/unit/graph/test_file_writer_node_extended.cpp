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
#include <Engine/Graph/FileWriterNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test FileWriterNode multiple constructions
class TestFileWriterNodeMultipleConstruction : public TestCase
{
public:
	TestFileWriterNodeMultipleConstruction() : TestCase("FileWriterNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			FileWriterNode* node = new FileWriterNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != FileWriterNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode TYPE_ID consistency
class TestFileWriterNodeTypeIdConsistency : public TestCase
{
public:
	TestFileWriterNodeTypeIdConsistency() : TestCase("FileWriterNode TYPE_ID consistency") {}

	bool Run() override
	{
		FileWriterNode node1(nullptr);
		FileWriterNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == FileWriterNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode input port constant
class TestFileWriterNodeInputPortConstant : public TestCase
{
public:
	TestFileWriterNodeInputPortConstant() : TestCase("FileWriterNode input port constant") {}

	bool Run() override
	{
		bool passed = (FileWriterNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode all attribute constants
class TestFileWriterNodeAllAttributeConstants : public TestCase
{
public:
	TestFileWriterNodeAllAttributeConstants() : TestCase("FileWriterNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (FileWriterNode::ATTRIB_FILE == 0);
		passed = passed && (FileWriterNode::ATTRIB_FORMAT == 1);
		passed = passed && (FileWriterNode::ATTRIB_WRITEMODE == 2);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode clone type preservation
class TestFileWriterNodeCloneTypePreservation : public TestCase
{
public:
	TestFileWriterNodeCloneTypePreservation() : TestCase("FileWriterNode clone type preservation") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != FileWriterNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode color components
class TestFileWriterNodeColorComponents : public TestCase
{
public:
	TestFileWriterNodeColorComponents() : TestCase("FileWriterNode color components") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode readable type content
class TestFileWriterNodeReadableTypeContent : public TestCase
{
public:
	TestFileWriterNodeReadableTypeContent() : TestCase("FileWriterNode readable type content") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "File Writer") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode rule name format
class TestFileWriterNodeRuleNameFormat : public TestCase
{
public:
	TestFileWriterNodeRuleNameFormat() : TestCase("FileWriterNode rule name format") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode UUID validity
class TestFileWriterNodeUuidValidity : public TestCase
{
public:
	TestFileWriterNodeUuidValidity() : TestCase("FileWriterNode UUID validity") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode base type
class TestFileWriterNodeBaseType : public TestCase
{
public:
	TestFileWriterNodeBaseType() : TestCase("FileWriterNode base type") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode static UUID consistency
class TestFileWriterNodeStaticUuidConsistency : public TestCase
{
public:
	TestFileWriterNodeStaticUuidConsistency() : TestCase("FileWriterNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = FileWriterNode::Uuid();
		const char* uuid2 = FileWriterNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode palette category
class TestFileWriterNodePaletteCategory : public TestCase
{
public:
	TestFileWriterNodePaletteCategory() : TestCase("FileWriterNode palette category") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode color consistency
class TestFileWriterNodeColorConsistency : public TestCase
{
public:
	TestFileWriterNodeColorConsistency() : TestCase("FileWriterNode color consistency") {}

	bool Run() override
	{
		FileWriterNode node1(nullptr);
		FileWriterNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode rapid clones
class TestFileWriterNodeRapidClones : public TestCase
{
public:
	TestFileWriterNodeRapidClones() : TestCase("FileWriterNode rapid clones") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);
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

// Test FileWriterNode heap allocation
class TestFileWriterNodeHeapAllocation : public TestCase
{
public:
	TestFileWriterNodeHeapAllocation() : TestCase("FileWriterNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			FileWriterNode* node = new FileWriterNode(nullptr);
			if (node->GetType() != FileWriterNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FileWriterNodeExtendedTest : public Test
{
public:
	FileWriterNodeExtendedTest() : Test("Graph::FileWriterNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestFileWriterNodeMultipleConstruction());
		AddTest(*new TestFileWriterNodeTypeIdConsistency());
		AddTest(*new TestFileWriterNodeInputPortConstant());
		AddTest(*new TestFileWriterNodeAllAttributeConstants());
		AddTest(*new TestFileWriterNodeCloneTypePreservation());
		AddTest(*new TestFileWriterNodeColorComponents());
		AddTest(*new TestFileWriterNodeReadableTypeContent());
		AddTest(*new TestFileWriterNodeRuleNameFormat());
		AddTest(*new TestFileWriterNodeUuidValidity());
		AddTest(*new TestFileWriterNodeBaseType());
		AddTest(*new TestFileWriterNodeStaticUuidConsistency());
		AddTest(*new TestFileWriterNodePaletteCategory());
		AddTest(*new TestFileWriterNodeColorConsistency());
		AddTest(*new TestFileWriterNodeRapidClones());
		AddTest(*new TestFileWriterNodeHeapAllocation());
	}
};

Test* GetFileWriterNodeExtendedTest()
{
	static FileWriterNodeExtendedTest test;
	return &test;
}
