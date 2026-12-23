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
#include <Engine/Graph/OscillatorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test OscillatorNode multiple constructions
class TestOscillatorNodeMultipleConstruction : public TestCase
{
public:
	TestOscillatorNodeMultipleConstruction() : TestCase("OscillatorNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			OscillatorNode* node = new OscillatorNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != OscillatorNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode TYPE_ID consistency
class TestOscillatorNodeTypeIdConsistency : public TestCase
{
public:
	TestOscillatorNodeTypeIdConsistency() : TestCase("OscillatorNode TYPE_ID consistency") {}

	bool Run() override
	{
		OscillatorNode node1(nullptr);
		OscillatorNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == OscillatorNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode all input ports
class TestOscillatorNodeAllInputPorts : public TestCase
{
public:
	TestOscillatorNodeAllInputPorts() : TestCase("OscillatorNode all input ports") {}

	bool Run() override
	{
		bool passed = (OscillatorNode::INPUTPORT_AMPLITUDE == 0);
		passed = passed && (OscillatorNode::INPUTPORT_FREQUENCY == 1);
		passed = passed && (OscillatorNode::INPUTPORT_PHASE == 2);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode output port
class TestOscillatorNodeOutputPort : public TestCase
{
public:
	TestOscillatorNodeOutputPort() : TestCase("OscillatorNode output port") {}

	bool Run() override
	{
		bool passed = (OscillatorNode::OUTPUTPORT_SIGNAL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode all attribute constants
class TestOscillatorNodeAllAttributeConstants : public TestCase
{
public:
	TestOscillatorNodeAllAttributeConstants() : TestCase("OscillatorNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (OscillatorNode::ATTRIB_SAMPLERATE == 0);
		passed = passed && (OscillatorNode::ATTRIB_WAVEFORM == 1);
		passed = passed && (OscillatorNode::ATTRIB_DEFAULT_AMPLITUDE == 2);
		passed = passed && (OscillatorNode::ATTRIB_DEFAULT_FREQUENCY == 3);
		passed = passed && (OscillatorNode::ATTRIB_DEFAULT_PHASE == 4);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode clone type preservation
class TestOscillatorNodeCloneTypePreservation : public TestCase
{
public:
	TestOscillatorNodeCloneTypePreservation() : TestCase("OscillatorNode clone type preservation") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != OscillatorNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode color components
class TestOscillatorNodeColorComponents : public TestCase
{
public:
	TestOscillatorNodeColorComponents() : TestCase("OscillatorNode color components") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode readable type content
class TestOscillatorNodeReadableTypeContent : public TestCase
{
public:
	TestOscillatorNodeReadableTypeContent() : TestCase("OscillatorNode readable type content") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Oscillator") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode rule name format
class TestOscillatorNodeRuleNameFormat : public TestCase
{
public:
	TestOscillatorNodeRuleNameFormat() : TestCase("OscillatorNode rule name format") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode UUID validity
class TestOscillatorNodeUuidValidity : public TestCase
{
public:
	TestOscillatorNodeUuidValidity() : TestCase("OscillatorNode UUID validity") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode base type
class TestOscillatorNodeBaseType : public TestCase
{
public:
	TestOscillatorNodeBaseType() : TestCase("OscillatorNode base type") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode static UUID consistency
class TestOscillatorNodeStaticUuidConsistency : public TestCase
{
public:
	TestOscillatorNodeStaticUuidConsistency() : TestCase("OscillatorNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = OscillatorNode::Uuid();
		const char* uuid2 = OscillatorNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode rapid clones
class TestOscillatorNodeRapidClones : public TestCase
{
public:
	TestOscillatorNodeRapidClones() : TestCase("OscillatorNode rapid clones") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);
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

// Test OscillatorNode palette category
class TestOscillatorNodePaletteCategory : public TestCase
{
public:
	TestOscillatorNodePaletteCategory() : TestCase("OscillatorNode palette category") {}

	bool Run() override
	{
		OscillatorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test OscillatorNode color consistency
class TestOscillatorNodeColorConsistency : public TestCase
{
public:
	TestOscillatorNodeColorConsistency() : TestCase("OscillatorNode color consistency") {}

	bool Run() override
	{
		OscillatorNode node1(nullptr);
		OscillatorNode node2(nullptr);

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
class OscillatorNodeExtendedTest : public Test
{
public:
	OscillatorNodeExtendedTest() : Test("Graph::OscillatorNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestOscillatorNodeMultipleConstruction());
		AddTest(*new TestOscillatorNodeTypeIdConsistency());
		AddTest(*new TestOscillatorNodeAllInputPorts());
		AddTest(*new TestOscillatorNodeOutputPort());
		AddTest(*new TestOscillatorNodeAllAttributeConstants());
		AddTest(*new TestOscillatorNodeCloneTypePreservation());
		AddTest(*new TestOscillatorNodeColorComponents());
		AddTest(*new TestOscillatorNodeReadableTypeContent());
		AddTest(*new TestOscillatorNodeRuleNameFormat());
		AddTest(*new TestOscillatorNodeUuidValidity());
		AddTest(*new TestOscillatorNodeBaseType());
		AddTest(*new TestOscillatorNodeStaticUuidConsistency());
		AddTest(*new TestOscillatorNodeRapidClones());
		AddTest(*new TestOscillatorNodePaletteCategory());
		AddTest(*new TestOscillatorNodeColorConsistency());
	}
};

Test* GetOscillatorNodeExtendedTest()
{
	static OscillatorNodeExtendedTest test;
	return &test;
}
