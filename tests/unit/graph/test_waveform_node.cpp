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
#include <Engine/Graph/WaveformNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test WaveformNode construction
class TestWaveformNodeConstruction : public TestCase
{
public:
	TestWaveformNodeConstruction() : TestCase("WaveformNode construction") {}

	bool Run() override
	{
		WaveformNode* node = new WaveformNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode GetType
class TestWaveformNodeGetType : public TestCase
{
public:
	TestWaveformNodeGetType() : TestCase("WaveformNode GetType") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		bool passed = (node.GetType() == WaveformNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0051);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode GetReadableType
class TestWaveformNodeGetReadableType : public TestCase
{
public:
	TestWaveformNodeGetReadableType() : TestCase("WaveformNode GetReadableType") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Custom Waveform") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode GetTypeUuid
class TestWaveformNodeGetTypeUuid : public TestCase
{
public:
	TestWaveformNodeGetTypeUuid() : TestCase("WaveformNode GetTypeUuid") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, WaveformNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode GetRuleName
class TestWaveformNodeGetRuleName : public TestCase
{
public:
	TestWaveformNodeGetRuleName() : TestCase("WaveformNode GetRuleName") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_CustomWaveform") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode GetColor
class TestWaveformNodeGetColor : public TestCase
{
public:
	TestWaveformNodeGetColor() : TestCase("WaveformNode GetColor") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode Clone
class TestWaveformNodeClone : public TestCase
{
public:
	TestWaveformNodeClone() : TestCase("WaveformNode Clone") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == WaveformNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode port constants
class TestWaveformNodePortConstants : public TestCase
{
public:
	TestWaveformNodePortConstants() : TestCase("WaveformNode port constants") {}

	bool Run() override
	{
		bool passed = (WaveformNode::INPUTPORT_ACTIVATE == 0);
		passed = passed && (WaveformNode::OUTPUTPORT_SIGNAL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode attribute constants
class TestWaveformNodeAttributeConstants : public TestCase
{
public:
	TestWaveformNodeAttributeConstants() : TestCase("WaveformNode attribute constants") {}

	bool Run() override
	{
		bool passed = (WaveformNode::ATTRIB_SAMPLERATE == 0);
		passed = passed && (WaveformNode::ATTRIB_WAVEFORM == 1);
		passed = passed && (WaveformNode::ATTRIB_WAVEFORM_TYPE == 2);
		passed = passed && (WaveformNode::ATTRIB_PLAYMODE == 3);
		passed = passed && (WaveformNode::ATTRIB_CONTINOUSOUTPUT == 4);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode GetPaletteCategory
class TestWaveformNodeGetPaletteCategory : public TestCase
{
public:
	TestWaveformNodeGetPaletteCategory() : TestCase("WaveformNode GetPaletteCategory") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class WaveformNodeTest : public Test
{
public:
	WaveformNodeTest() : Test("Graph::WaveformNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestWaveformNodeConstruction());
		AddTest(*new TestWaveformNodeGetType());
		AddTest(*new TestWaveformNodeGetReadableType());
		AddTest(*new TestWaveformNodeGetTypeUuid());
		AddTest(*new TestWaveformNodeGetRuleName());
		AddTest(*new TestWaveformNodeGetColor());
		AddTest(*new TestWaveformNodeClone());
		AddTest(*new TestWaveformNodePortConstants());
		AddTest(*new TestWaveformNodeAttributeConstants());
		AddTest(*new TestWaveformNodeGetPaletteCategory());
	}
};

Test* GetWaveformNodeTest()
{
	static WaveformNodeTest test;
	return &test;
}
