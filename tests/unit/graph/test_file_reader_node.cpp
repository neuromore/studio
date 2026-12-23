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

// Test FileReaderNode construction
class TestFileReaderNodeConstruction : public TestCase
{
public:
	TestFileReaderNodeConstruction() : TestCase("FileReaderNode construction") {}

	bool Run() override
	{
		FileReaderNode* node = new FileReaderNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode GetType
class TestFileReaderNodeGetType : public TestCase
{
public:
	TestFileReaderNodeGetType() : TestCase("FileReaderNode GetType") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		bool passed = (node.GetType() == FileReaderNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0038);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode GetReadableType
class TestFileReaderNodeGetReadableType : public TestCase
{
public:
	TestFileReaderNodeGetReadableType() : TestCase("FileReaderNode GetReadableType") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "File Reader") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode GetTypeUuid
class TestFileReaderNodeGetTypeUuid : public TestCase
{
public:
	TestFileReaderNodeGetTypeUuid() : TestCase("FileReaderNode GetTypeUuid") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, FileReaderNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode GetRuleName
class TestFileReaderNodeGetRuleName : public TestCase
{
public:
	TestFileReaderNodeGetRuleName() : TestCase("FileReaderNode GetRuleName") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_FileReader") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode GetColor
class TestFileReaderNodeGetColor : public TestCase
{
public:
	TestFileReaderNodeGetColor() : TestCase("FileReaderNode GetColor") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode Clone
class TestFileReaderNodeClone : public TestCase
{
public:
	TestFileReaderNodeClone() : TestCase("FileReaderNode Clone") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == FileReaderNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode attribute constants
class TestFileReaderNodeAttributeConstants : public TestCase
{
public:
	TestFileReaderNodeAttributeConstants() : TestCase("FileReaderNode attribute constants") {}

	bool Run() override
	{
		// Attributes are offset from NUM_INPUTNODEATTRIBUTES
		bool passed = (FileReaderNode::ATTRIB_FORMAT > FileReaderNode::ATTRIB_URL);
		passed = passed && (FileReaderNode::ATTRIB_SAMPLERATE > FileReaderNode::ATTRIB_FORMAT);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode port constants
class TestFileReaderNodePortConstants : public TestCase
{
public:
	TestFileReaderNodePortConstants() : TestCase("FileReaderNode port constants") {}

	bool Run() override
	{
		bool passed = (FileReaderNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FileReaderNode GetPaletteCategory
class TestFileReaderNodeGetPaletteCategory : public TestCase
{
public:
	TestFileReaderNodeGetPaletteCategory() : TestCase("FileReaderNode GetPaletteCategory") {}

	bool Run() override
	{
		FileReaderNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FileReaderNodeTest : public Test
{
public:
	FileReaderNodeTest() : Test("Graph::FileReaderNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestFileReaderNodeConstruction());
		AddTest(*new TestFileReaderNodeGetType());
		AddTest(*new TestFileReaderNodeGetReadableType());
		AddTest(*new TestFileReaderNodeGetTypeUuid());
		AddTest(*new TestFileReaderNodeGetRuleName());
		AddTest(*new TestFileReaderNodeGetColor());
		AddTest(*new TestFileReaderNodeClone());
		AddTest(*new TestFileReaderNodeAttributeConstants());
		AddTest(*new TestFileReaderNodePortConstants());
		AddTest(*new TestFileReaderNodeGetPaletteCategory());
	}
};

Test* GetFileReaderNodeTest()
{
	static FileReaderNodeTest test;
	return &test;
}
