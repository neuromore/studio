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

// Test FileWriterNode construction
class TestFileWriterNodeConstruction : public TestCase
{
public:
	TestFileWriterNodeConstruction() : TestCase("FileWriterNode construction") {}

	bool Run() override
	{
		FileWriterNode* node = new FileWriterNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode GetType
class TestFileWriterNodeGetType : public TestCase
{
public:
	TestFileWriterNodeGetType() : TestCase("FileWriterNode GetType") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		bool passed = (node.GetType() == FileWriterNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0041);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode GetReadableType
class TestFileWriterNodeGetReadableType : public TestCase
{
public:
	TestFileWriterNodeGetReadableType() : TestCase("FileWriterNode GetReadableType") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "File Writer") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode GetTypeUuid
class TestFileWriterNodeGetTypeUuid : public TestCase
{
public:
	TestFileWriterNodeGetTypeUuid() : TestCase("FileWriterNode GetTypeUuid") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, FileWriterNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode GetRuleName
class TestFileWriterNodeGetRuleName : public TestCase
{
public:
	TestFileWriterNodeGetRuleName() : TestCase("FileWriterNode GetRuleName") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_FileWriter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode GetColor
class TestFileWriterNodeGetColor : public TestCase
{
public:
	TestFileWriterNodeGetColor() : TestCase("FileWriterNode GetColor") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode Clone
class TestFileWriterNodeClone : public TestCase
{
public:
	TestFileWriterNodeClone() : TestCase("FileWriterNode Clone") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == FileWriterNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode attribute constants
class TestFileWriterNodeAttributeConstants : public TestCase
{
public:
	TestFileWriterNodeAttributeConstants() : TestCase("FileWriterNode attribute constants") {}

	bool Run() override
	{
		bool passed = (FileWriterNode::ATTRIB_FILE == 0);
		passed = passed && (FileWriterNode::ATTRIB_FORMAT == 1);
		passed = passed && (FileWriterNode::ATTRIB_WRITEMODE == 2);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode port constants
class TestFileWriterNodePortConstants : public TestCase
{
public:
	TestFileWriterNodePortConstants() : TestCase("FileWriterNode port constants") {}

	bool Run() override
	{
		bool passed = (FileWriterNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileWriterNode GetPaletteCategory
class TestFileWriterNodeGetPaletteCategory : public TestCase
{
public:
	TestFileWriterNodeGetPaletteCategory() : TestCase("FileWriterNode GetPaletteCategory") {}

	bool Run() override
	{
		FileWriterNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FileWriterNodeTest : public Test
{
public:
	FileWriterNodeTest() : Test("Graph::FileWriterNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestFileWriterNodeConstruction());
		AddTest(*new TestFileWriterNodeGetType());
		AddTest(*new TestFileWriterNodeGetReadableType());
		AddTest(*new TestFileWriterNodeGetTypeUuid());
		AddTest(*new TestFileWriterNodeGetRuleName());
		AddTest(*new TestFileWriterNodeGetColor());
		AddTest(*new TestFileWriterNodeClone());
		AddTest(*new TestFileWriterNodeAttributeConstants());
		AddTest(*new TestFileWriterNodePortConstants());
		AddTest(*new TestFileWriterNodeGetPaletteCategory());
	}
};

Test* GetFileWriterNodeTest()
{
	static FileWriterNodeTest test;
	return &test;
}
