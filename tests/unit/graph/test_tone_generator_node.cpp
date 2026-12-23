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
#include <Engine/Graph/ToneGeneratorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ToneGeneratorNode construction
class TestToneGeneratorNodeConstruction : public TestCase
{
public:
	TestToneGeneratorNodeConstruction() : TestCase("ToneGeneratorNode construction") {}

	bool Run() override
	{
		ToneGeneratorNode* node = new ToneGeneratorNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode GetType
class TestToneGeneratorNodeGetType : public TestCase
{
public:
	TestToneGeneratorNodeGetType() : TestCase("ToneGeneratorNode GetType") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		bool passed = (node.GetType() == ToneGeneratorNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x005A);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode GetReadableType
class TestToneGeneratorNodeGetReadableType : public TestCase
{
public:
	TestToneGeneratorNodeGetReadableType() : TestCase("ToneGeneratorNode GetReadableType") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Tone Generator") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode GetTypeUuid
class TestToneGeneratorNodeGetTypeUuid : public TestCase
{
public:
	TestToneGeneratorNodeGetTypeUuid() : TestCase("ToneGeneratorNode GetTypeUuid") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ToneGeneratorNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode GetRuleName
class TestToneGeneratorNodeGetRuleName : public TestCase
{
public:
	TestToneGeneratorNodeGetRuleName() : TestCase("ToneGeneratorNode GetRuleName") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_ToneGenerator") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode GetColor
class TestToneGeneratorNodeGetColor : public TestCase
{
public:
	TestToneGeneratorNodeGetColor() : TestCase("ToneGeneratorNode GetColor") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode Clone
class TestToneGeneratorNodeClone : public TestCase
{
public:
	TestToneGeneratorNodeClone() : TestCase("ToneGeneratorNode Clone") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ToneGeneratorNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode instrument constants
class TestToneGeneratorNodeInstrumentConstants : public TestCase
{
public:
	TestToneGeneratorNodeInstrumentConstants() : TestCase("ToneGeneratorNode instrument constants") {}

	bool Run() override
	{
		bool passed = (ToneGeneratorNode::INSTRUMENT_SINEWAVE == 0);
		passed = passed && (ToneGeneratorNode::INSTRUMENT_CLARINET == 1);
		passed = passed && (ToneGeneratorNode::INSTRUMENT_FLUTE == 2);
		passed = passed && (ToneGeneratorNode::INSTRUMENT_GUITAR == 3);
		passed = passed && (ToneGeneratorNode::INSTRUMENT_SITAR == 4);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode input port constants
class TestToneGeneratorNodeInputPortConstants : public TestCase
{
public:
	TestToneGeneratorNodeInputPortConstants() : TestCase("ToneGeneratorNode input port constants") {}

	bool Run() override
	{
		bool passed = (ToneGeneratorNode::INPUTPORT_INSTRUMENT == 0);
		passed = passed && (ToneGeneratorNode::INPUTPORT_FREQUENCY == 1);
		passed = passed && (ToneGeneratorNode::INPUTPORT_AMPLITUDE == 2);
		passed = passed && (ToneGeneratorNode::INPUTPORT_DELAY == 3);
		passed = passed && (ToneGeneratorNode::INPUTPORT_ENABLED == 4);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode audio sample rate constant
class TestToneGeneratorNodeAudioConstants : public TestCase
{
public:
	TestToneGeneratorNodeAudioConstants() : TestCase("ToneGeneratorNode audio constants") {}

	bool Run() override
	{
		bool passed = (ToneGeneratorNode::AUDIOSAMPLERATE == 8000);
		passed = passed && (ToneGeneratorNode::AUDIOBUFFERSAMPLES == 4000);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode GetPaletteCategory
class TestToneGeneratorNodeGetPaletteCategory : public TestCase
{
public:
	TestToneGeneratorNodeGetPaletteCategory() : TestCase("ToneGeneratorNode GetPaletteCategory") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ToneGeneratorNodeTest : public Test
{
public:
	ToneGeneratorNodeTest() : Test("Graph::ToneGeneratorNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestToneGeneratorNodeConstruction());
		AddTest(*new TestToneGeneratorNodeGetType());
		AddTest(*new TestToneGeneratorNodeGetReadableType());
		AddTest(*new TestToneGeneratorNodeGetTypeUuid());
		AddTest(*new TestToneGeneratorNodeGetRuleName());
		AddTest(*new TestToneGeneratorNodeGetColor());
		AddTest(*new TestToneGeneratorNodeClone());
		AddTest(*new TestToneGeneratorNodeInstrumentConstants());
		AddTest(*new TestToneGeneratorNodeInputPortConstants());
		AddTest(*new TestToneGeneratorNodeAudioConstants());
		AddTest(*new TestToneGeneratorNodeGetPaletteCategory());
	}
};

Test* GetToneGeneratorNodeTest()
{
	static ToneGeneratorNodeTest test;
	return &test;
}
