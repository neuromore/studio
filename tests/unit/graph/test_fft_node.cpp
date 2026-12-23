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
#include <Engine/Graph/FFTNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test FFTNode construction
class TestFFTNodeConstruction : public TestCase
{
public:
	TestFFTNodeConstruction() : TestCase("FFTNode construction") {}

	bool Run() override
	{
		FFTNode* node = new FFTNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode GetType
class TestFFTNodeGetType : public TestCase
{
public:
	TestFFTNodeGetType() : TestCase("FFTNode GetType") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		bool passed = (node.GetType() == FFTNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0016);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode GetReadableType
class TestFFTNodeGetReadableType : public TestCase
{
public:
	TestFFTNodeGetReadableType() : TestCase("FFTNode GetReadableType") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "FFT") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode GetTypeUuid
class TestFFTNodeGetTypeUuid : public TestCase
{
public:
	TestFFTNodeGetTypeUuid() : TestCase("FFTNode GetTypeUuid") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, FFTNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode GetRuleName
class TestFFTNodeGetRuleName : public TestCase
{
public:
	TestFFTNodeGetRuleName() : TestCase("FFTNode GetRuleName") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_FFT") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode GetColor
class TestFFTNodeGetColor : public TestCase
{
public:
	TestFFTNodeGetColor() : TestCase("FFTNode GetColor") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode Clone
class TestFFTNodeClone : public TestCase
{
public:
	TestFFTNodeClone() : TestCase("FFTNode Clone") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == FFTNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode port constants
class TestFFTNodePortConstants : public TestCase
{
public:
	TestFFTNodePortConstants() : TestCase("FFTNode port constants") {}

	bool Run() override
	{
		bool passed = (FFTNode::INPUTPORT_CHANNEL == 0);
		passed = passed && (FFTNode::OUTPUTPORT_SPECTRUM == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode attribute constants
class TestFFTNodeAttributeConstants : public TestCase
{
public:
	TestFFTNodeAttributeConstants() : TestCase("FFTNode attribute constants") {}

	bool Run() override
	{
		bool passed = (FFTNode::ATTRIB_FFTORDER == 0);
		passed = passed && (FFTNode::ATTRIB_WINDOWFUNCTION == 1);
		passed = passed && (FFTNode::ATTRIB_SHIFTSAMPLES == 2);
		passed = passed && (FFTNode::ATTRIB_ZEROPADDING == 3);

		mPassed = passed;
		return passed;
	}
};

// Test FFTNode GetPaletteCategory
class TestFFTNodeGetPaletteCategory : public TestCase
{
public:
	TestFFTNodeGetPaletteCategory() : TestCase("FFTNode GetPaletteCategory") {}

	bool Run() override
	{
		FFTNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FFTNodeTest : public Test
{
public:
	FFTNodeTest() : Test("Graph::FFTNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestFFTNodeConstruction());
		AddTest(*new TestFFTNodeGetType());
		AddTest(*new TestFFTNodeGetReadableType());
		AddTest(*new TestFFTNodeGetTypeUuid());
		AddTest(*new TestFFTNodeGetRuleName());
		AddTest(*new TestFFTNodeGetColor());
		AddTest(*new TestFFTNodeClone());
		AddTest(*new TestFFTNodePortConstants());
		AddTest(*new TestFFTNodeAttributeConstants());
		AddTest(*new TestFFTNodeGetPaletteCategory());
	}
};

Test* GetFFTNodeTest()
{
	static FFTNodeTest test;
	return &test;
}
