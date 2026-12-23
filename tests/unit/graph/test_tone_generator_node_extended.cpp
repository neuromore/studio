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

// Test ToneGeneratorNode multiple constructions
class TestToneGeneratorNodeMultipleConstruction : public TestCase
{
public:
	TestToneGeneratorNodeMultipleConstruction() : TestCase("ToneGeneratorNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			ToneGeneratorNode* node = new ToneGeneratorNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != ToneGeneratorNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode TYPE_ID consistency
class TestToneGeneratorNodeTypeIdConsistency : public TestCase
{
public:
	TestToneGeneratorNodeTypeIdConsistency() : TestCase("ToneGeneratorNode TYPE_ID consistency") {}

	bool Run() override
	{
		ToneGeneratorNode node1(nullptr);
		ToneGeneratorNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == ToneGeneratorNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode all instrument constants
class TestToneGeneratorNodeAllInstrumentConstants : public TestCase
{
public:
	TestToneGeneratorNodeAllInstrumentConstants() : TestCase("ToneGeneratorNode all instrument constants") {}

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

// Test ToneGeneratorNode all input port constants
class TestToneGeneratorNodeAllInputPortConstants : public TestCase
{
public:
	TestToneGeneratorNodeAllInputPortConstants() : TestCase("ToneGeneratorNode all input port constants") {}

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

// Test ToneGeneratorNode audio constants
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

// Test ToneGeneratorNode clone type preservation
class TestToneGeneratorNodeCloneTypePreservation : public TestCase
{
public:
	TestToneGeneratorNodeCloneTypePreservation() : TestCase("ToneGeneratorNode clone type preservation") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != ToneGeneratorNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode color components
class TestToneGeneratorNodeColorComponents : public TestCase
{
public:
	TestToneGeneratorNodeColorComponents() : TestCase("ToneGeneratorNode color components") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode readable type content
class TestToneGeneratorNodeReadableTypeContent : public TestCase
{
public:
	TestToneGeneratorNodeReadableTypeContent() : TestCase("ToneGeneratorNode readable type content") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Tone Generator") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode rule name format
class TestToneGeneratorNodeRuleNameFormat : public TestCase
{
public:
	TestToneGeneratorNodeRuleNameFormat() : TestCase("ToneGeneratorNode rule name format") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode UUID validity
class TestToneGeneratorNodeUuidValidity : public TestCase
{
public:
	TestToneGeneratorNodeUuidValidity() : TestCase("ToneGeneratorNode UUID validity") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode base type
class TestToneGeneratorNodeBaseType : public TestCase
{
public:
	TestToneGeneratorNodeBaseType() : TestCase("ToneGeneratorNode base type") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode static UUID consistency
class TestToneGeneratorNodeStaticUuidConsistency : public TestCase
{
public:
	TestToneGeneratorNodeStaticUuidConsistency() : TestCase("ToneGeneratorNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = ToneGeneratorNode::Uuid();
		const char* uuid2 = ToneGeneratorNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode palette category
class TestToneGeneratorNodePaletteCategory : public TestCase
{
public:
	TestToneGeneratorNodePaletteCategory() : TestCase("ToneGeneratorNode palette category") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode color consistency
class TestToneGeneratorNodeColorConsistency : public TestCase
{
public:
	TestToneGeneratorNodeColorConsistency() : TestCase("ToneGeneratorNode color consistency") {}

	bool Run() override
	{
		ToneGeneratorNode node1(nullptr);
		ToneGeneratorNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ToneGeneratorNode rapid clones
class TestToneGeneratorNodeRapidClones : public TestCase
{
public:
	TestToneGeneratorNodeRapidClones() : TestCase("ToneGeneratorNode rapid clones") {}

	bool Run() override
	{
		ToneGeneratorNode node(nullptr);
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

// Main test class
class ToneGeneratorNodeExtendedTest : public Test
{
public:
	ToneGeneratorNodeExtendedTest() : Test("Graph::ToneGeneratorNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestToneGeneratorNodeMultipleConstruction());
		AddTest(*new TestToneGeneratorNodeTypeIdConsistency());
		AddTest(*new TestToneGeneratorNodeAllInstrumentConstants());
		AddTest(*new TestToneGeneratorNodeAllInputPortConstants());
		AddTest(*new TestToneGeneratorNodeAudioConstants());
		AddTest(*new TestToneGeneratorNodeCloneTypePreservation());
		AddTest(*new TestToneGeneratorNodeColorComponents());
		AddTest(*new TestToneGeneratorNodeReadableTypeContent());
		AddTest(*new TestToneGeneratorNodeRuleNameFormat());
		AddTest(*new TestToneGeneratorNodeUuidValidity());
		AddTest(*new TestToneGeneratorNodeBaseType());
		AddTest(*new TestToneGeneratorNodeStaticUuidConsistency());
		AddTest(*new TestToneGeneratorNodePaletteCategory());
		AddTest(*new TestToneGeneratorNodeColorConsistency());
		AddTest(*new TestToneGeneratorNodeRapidClones());
	}
};

Test* GetToneGeneratorNodeExtendedTest()
{
	static ToneGeneratorNodeExtendedTest test;
	return &test;
}
