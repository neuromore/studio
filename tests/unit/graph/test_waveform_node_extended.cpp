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

// Test WaveformNode multiple constructions
class TestWaveformNodeMultipleConstruction : public TestCase
{
public:
	TestWaveformNodeMultipleConstruction() : TestCase("WaveformNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			WaveformNode* node = new WaveformNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != WaveformNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode TYPE_ID consistency
class TestWaveformNodeTypeIdConsistency : public TestCase
{
public:
	TestWaveformNodeTypeIdConsistency() : TestCase("WaveformNode TYPE_ID consistency") {}

	bool Run() override
	{
		WaveformNode node1(nullptr);
		WaveformNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == WaveformNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode all port constants
class TestWaveformNodeAllPortConstants : public TestCase
{
public:
	TestWaveformNodeAllPortConstants() : TestCase("WaveformNode all port constants") {}

	bool Run() override
	{
		bool passed = (WaveformNode::INPUTPORT_ACTIVATE == 0);
		passed = passed && (WaveformNode::OUTPUTPORT_SIGNAL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode all attribute constants
class TestWaveformNodeAllAttributeConstants : public TestCase
{
public:
	TestWaveformNodeAllAttributeConstants() : TestCase("WaveformNode all attribute constants") {}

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

// Test WaveformNode clone type preservation
class TestWaveformNodeCloneTypePreservation : public TestCase
{
public:
	TestWaveformNodeCloneTypePreservation() : TestCase("WaveformNode clone type preservation") {}

	bool Run() override
	{
		WaveformNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != WaveformNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode color components
class TestWaveformNodeColorComponents : public TestCase
{
public:
	TestWaveformNodeColorComponents() : TestCase("WaveformNode color components") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode readable type content
class TestWaveformNodeReadableTypeContent : public TestCase
{
public:
	TestWaveformNodeReadableTypeContent() : TestCase("WaveformNode readable type content") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Custom Waveform") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode rule name format
class TestWaveformNodeRuleNameFormat : public TestCase
{
public:
	TestWaveformNodeRuleNameFormat() : TestCase("WaveformNode rule name format") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode UUID validity
class TestWaveformNodeUuidValidity : public TestCase
{
public:
	TestWaveformNodeUuidValidity() : TestCase("WaveformNode UUID validity") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode base type
class TestWaveformNodeBaseType : public TestCase
{
public:
	TestWaveformNodeBaseType() : TestCase("WaveformNode base type") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode static UUID consistency
class TestWaveformNodeStaticUuidConsistency : public TestCase
{
public:
	TestWaveformNodeStaticUuidConsistency() : TestCase("WaveformNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = WaveformNode::Uuid();
		const char* uuid2 = WaveformNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode rapid clones
class TestWaveformNodeRapidClones : public TestCase
{
public:
	TestWaveformNodeRapidClones() : TestCase("WaveformNode rapid clones") {}

	bool Run() override
	{
		WaveformNode node(nullptr);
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

// Test WaveformNode palette category
class TestWaveformNodePaletteCategory : public TestCase
{
public:
	TestWaveformNodePaletteCategory() : TestCase("WaveformNode palette category") {}

	bool Run() override
	{
		WaveformNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode color consistency
class TestWaveformNodeColorConsistency : public TestCase
{
public:
	TestWaveformNodeColorConsistency() : TestCase("WaveformNode color consistency") {}

	bool Run() override
	{
		WaveformNode node1(nullptr);
		WaveformNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test WaveformNode heap allocation
class TestWaveformNodeHeapAllocation : public TestCase
{
public:
	TestWaveformNodeHeapAllocation() : TestCase("WaveformNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			WaveformNode* node = new WaveformNode(nullptr);
			if (node->GetType() != WaveformNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class WaveformNodeExtendedTest : public Test
{
public:
	WaveformNodeExtendedTest() : Test("Graph::WaveformNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestWaveformNodeMultipleConstruction());
		AddTest(*new TestWaveformNodeTypeIdConsistency());
		AddTest(*new TestWaveformNodeAllPortConstants());
		AddTest(*new TestWaveformNodeAllAttributeConstants());
		AddTest(*new TestWaveformNodeCloneTypePreservation());
		AddTest(*new TestWaveformNodeColorComponents());
		AddTest(*new TestWaveformNodeReadableTypeContent());
		AddTest(*new TestWaveformNodeRuleNameFormat());
		AddTest(*new TestWaveformNodeUuidValidity());
		AddTest(*new TestWaveformNodeBaseType());
		AddTest(*new TestWaveformNodeStaticUuidConsistency());
		AddTest(*new TestWaveformNodeRapidClones());
		AddTest(*new TestWaveformNodePaletteCategory());
		AddTest(*new TestWaveformNodeColorConsistency());
		AddTest(*new TestWaveformNodeHeapAllocation());
	}
};

Test* GetWaveformNodeExtendedTest()
{
	static WaveformNodeExtendedTest test;
	return &test;
}
